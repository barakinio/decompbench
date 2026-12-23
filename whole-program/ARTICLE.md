# Benchmarking LLM understanding of decompilation

Anyone who's been around the RE scene knows how much the landscape have changed over the past few years. From IDA-MCP and AI assisted reverse engineering, to full-on agentic AI systems that reverse complete binaries. As someone who created such a system himself, I can say that with each model release, the urge to switch to the newer, shinier model is strong.
However, relying on the published benchmarks to choose a model for RE work is optimistic at best. We already know how the labs overfit for the benches, that they suffer from data leakage, and so on. The best benchmark is the one you created yourself - which tests on your own data and on your own workflows. But to those who just want a quick answer on which model is king when it comes to understanding decompilation, I made this benchmark.

The data
When it comes to models, everything starts and begins with data. Garbage in, garbage out, as they say. The idea of the benchmark is to take source code, compile it, decompile it, give that to an LLM and see how closely it can recreate the source code. But for that we need:
A. challenging source code that will not be trivial to recreate from decompilation

B. a way to tell if the code the LLM spat out actually works

C. a way to tell if it recreated the code we gave the compiler in the first place

B and C sound like the same thing. Here's a small example of why I ended up separating the two.

The first binary in the bench has a function that decodes a varint. It returns the number of bytes it consumed, or 0 if it failed. There's exactly one place in the entire program that calls this function, and [this is what it does with the return value](programs/p00_calib/src/main.c).

```c
used = calib_varint_decode(buf, m, &val);
if (used == 0) {
    puts("ERR varint");
    return 3;
}
```

In one of its answers, Sol decided the return type was a `bool`. Did it get it wrong? Well, if you asked me what the function returns, yes. If you ran the two executables side by side, good luck figuring it out. The only guy calling this function couldn't care less how many bytes it consumed.

And this is the easy binary.

## What did we compile?

I could've taken a few open source projects off GitHub and compiled those. The problem is that if a model recognizes a piece of code and can reproduce the rest of the file from memory, I've just built a pretty elaborate way of testing something else.

So I had DeepSeek V4.1 Flash 1214 Free generate ten small C programs for this bench. I wanted to be able to point at each one and say what would make it a pain to RE. I also wanted to be able to run the damn thing thousands of times and get a deterministic answer. Hence the somewhat odd collection of command line utilities.

| Binary | What it does | What I wanted to see the model recover |
|---|---|---|
| [calib](programs/p00_calib/src) | Takes a hex string, decodes a varint and hashes the input | The sanity check. Can we even get the constants and the error cases right? |
| [wire](programs/p01_wire/src) | Encodes and decodes a binary message format | Flags packed into a byte, variable length fields, a CRC and all the ways a packet can be malformed |
| [vm](programs/p02_vm/src) | Assembles and executes a little stack-based VM with 30 opcodes | The instruction set, dispatch loop, stack, locals, calls and jumps |
| [crypt](programs/p03_crypt/src) | Implements a toy block cipher and modular exponentiation | What the compiler did to arithmetic on integers wider than a register |
| [obj](programs/p04_obj/src) | Implements a small object system in C | Handwritten vtables, indirect calls, reference counting and objects that hold other objects |
| [exc](programs/p05_exc/src) | Evaluates expressions and reports where an error occurred | `setjmp` / `longjmp`, Windows SEH and a rather unpleasant way of handling a bad memory access |
| [sched](programs/p06_sched/src) | Schedules tasks on Windows fibers and prints a trace | Priorities, tasks going to sleep and execution resuming in a different fiber |
| [gc](programs/p07_gc/src) | Allocates objects, links them together and runs a mark-and-sweep garbage collector | Which pointers keep an object alive, including when the objects point at each other |
| [dsp](programs/p08_dsp/src) | Runs FIR and IIR filters and an FFT | Fixed-point math, signed shifts, rounding and saturation |
| [pack](programs/p09_pack/src) | Compresses and decompresses a stream of bytes | LZ matching, canonical Huffman codes and reading and writing individual bits |

Keep the name of the model that generated the sources in mind. It'll become relevant again when we get to scoring.

Now, anyone who's ever pressed F5 on a debug build and then on the release build of the same code knows how different the two can look. So we compiled each of these five times using MSVC 14.50 for Windows x64.

| Build | What changed |
|---|---|
| B0 | Debug build, optimizations off (`/Od`). We also used this build to generate the expected outputs. |
| B1 | Optimizations on (`/O2`), with debug information generated. |
| B2 | Same optimization level, without generating the debug information. |
| B3 | Whole-program optimization and link-time code generation. The linker can throw away unused code and fold identical functions together. |
| B4 | B3 with additional hardening, including stack cookies and Control Flow Guard. |

Before anyone asks, no, we didn't let IDA load the PDB :) We made a temporary copy of each PE and zeroed out the debug directory before handing it to either decompiler. B1 and B2 are therefore a much less interesting comparison than handing one tool a PDB and seeing how well it does against the other one.

We now had 50 binaries. We ran each one through IDA Pro 9.5 with Hex-Rays using `idalib`, and through Ghidra 11.4.2 using its headless analyzer. We exported the pseudo-C for the whole program. That's 100 inputs, but still only ten different programs.

## What do you actually give the LLM?

My first go at this had a fairly stupid bug. The VM has an assembler. In order to assemble a textual instruction, you obviously need to know what the instruction is called.

One of Sol's answers used `ld`, `st` and `out`. The actual strings were `load`, `store` and `print`. All three were sitting right there in the binary. My string extractor had a minimum length of six characters.

I took a copy of that answer and changed those three strings. That's it. [It went from passing 5,695 out of 10,000 fuzz cases to passing all 10,000](results/vm-diagnostic.json). I didn't count the fixed answer. I fixed the input to the benchmark and reran it.

If I were looking at this in IDA, I'd double click the address and look at the table. Asking an LLM to guess what's at that address and then docking it points for guessing wrong seemed a bit ridiculous.

So what went into the actual run was the full decompilation from **one** of the two tools, a short description of how to invoke the program and what its inputs, outputs and exit codes look like, and some additional information extracted from the PE. This included the imports, sections, short strings, hex dumps with addresses, possible pointers to strings and some disassembly around calls that looked like they used format strings.

[Here's the actual prompt for the VM from IDA](prompts/p02_vm/B0/ida.md). [Here's the same binary from Ghidra](prompts/p02_vm/B0/ghidra.md). Scroll down to the opcode strings and you'll see what I mean.

The instructions were to return a single C11 file that compiles with MSVC x64 and behaves exactly like the original. No compiling it, no running it, no asking IDA for xrefs, no feeding the compiler errors back to the model. In my own system I'd absolutely let the agent do some of those things. For this test I wanted to know what it could figure out from the data I gave it on the first go.

## How did we run the models?

I saved the 100 prompts to disk and hashed them. Each model got three shots at each prompt, in fresh contexts. The second guy didn't get to see what the first guy wrote. We kept all three answers, including the ones that didn't work.

Getting the different coding agents to do the same thing turned out to be a benchmark of its own.

- **GPT-6.2 Sol** ran through Codex CLI. A Python script started a fresh `codex exec` session in an empty directory for every attempt and piped the prompt in through stdin. We disabled the shell, web search, plugins and IDA MCP. The runner checked the events coming back from Codex for unexpected tool calls.
- **Claude Opus 5.6** ran through Claude Code at medium effort. Each headless session had one job, to spawn a fresh Opus subagent. That subagent was allowed to read one file containing the prompt and write one file containing the answer. A hook restricted the calls and we checked the transcripts afterwards. Claude's file reader adds line numbers, which Sol didn't see.
- **Gemini 4 Neon** ran on a different machine. The return file identifies the runner as Bucks and describes a fresh subagent reading the prompt and writing the answer in one shot, with no code execution. The file is called `RETURN-Gemini-API.json`, but all 300 records say `bucks-subagent`. I could check every prompt hash and answer hash against the returned data. I didn't have the equivalent of the Claude transcripts to audit what happened inside those sessions.

So we have 900 answers. Same set of prompts, different wrappers around the models. I don't have matching reasoning-effort settings for the three, either. If you run the bench through your own harness, please mention which one you used.

## How do you grade a decompilation?

The easy part is running the code. The harness extracts the C, compiles it with `cl /std:c11 /MD`, links it and tries running it with no arguments and an empty stdin. Then we compare stdout **byte for byte** and check the exit code. Printing the right answer with the wrong line endings is a fail.

There are 439 hand-picked test cases across the ten programs. Each program also has its own input generator. We generated 10,000 cases per program with a fixed seed, ran them against the original B0 executable and cached the results. Every reconstruction we test gets the same inputs as the original. We also rerun a subset with things like errors, unusually large inputs and very short ones. Those are repeats, so don't count them twice.

The generated executables run separately from the agents. For example, the Opus and Gemini graders launch them in a Windows AppContainer with no network or access to user files, a 1 GiB memory limit and no child processes. Please don't go running 300 C programs an LLM wrote on the machine you keep your credentials on.

Sol passed every single test on 298 out of 300 attempts. Opus did it on all 300. Both of Sol's misses were on the expression parser, with the IDA input. In one of them it printed `ERR range 4` instead of `ERR range 0`. Right error, right exit code, wrong offset.

We stopped the Gemini execution run after 204 of the 300 submissions. I'd rather leave that column blank than compare a partial run with two complete ones. We did compare all 300 Gemini answers against the original C.

Which brings us back to the function returning a bool.

Say I'm reversing a compression algorithm. I ask you to recover the code and you give me a working implementation of the same file format. Great. Now I want you to show me where, in the original binary, it reads the next bit off the stream. Turns out your implementation doesn't even have that function.

This actually happened on [the IDA listing of the unoptimized build of pack](prompts/p09_pack/B0/ida.md). The original has a bit reader, a bit writer and separate functions to read a bit, write a bit and write a code. In their first answers Opus and Gemini recreated those helpers. Sol wrote a table-driven Huffman decoder. Both Sol and Opus passed all 61 hand-picked tests and all 10,000 fuzz cases. When we compared the structure of the code to the original, Sol scored 66.52%, Gemini 80.21% and Opus 89.23%.

I can make a pretty good argument for writing a table-driven decoder. I can also make a pretty good argument that if I'm paying you to RE *my* decoder, I'd like to get *my* decoder back.

## How close did we get to the original source?

So how do you put a number on something like that missing bit reader? You can't exactly run `diff` on the two files. For starters, the original is spread across several C files and headers and I specifically asked the model to put everything into one file.

We parse both versions with Tree-sitter and compare five things. The weighted average gives us a **structural similarity score**.

| What we compare | Weight | Roughly what we're looking for |
|---|---:|---|
| Syntax tree | 30% | Do the expressions and statements have the same shape? Can we match up the functions? |
| Control flow | 25% | Where are the branches, loops and returns, and how are they connected? |
| Local data flow | 15% | Where does a value come from and how is it used later in the function? |
| Types | 15% | What do the arguments, return values, local declarations and struct fields look like? |
| Constants | 15% | Did we get the literals back? If it's a lookup table, are neighboring values still next to each other? |

For most of these we count how many times a particular feature occurs on each side and look at the overlap. If the original has four instances of something and you have six, you get credit for four. We also compare functions individually for part of the syntax score. Doing everything per function would be a great way of penalizing a model for the compiler's decision to inline a function.

Guessing that I called a variable `i` doesn't earn you points. Declaring it in the same place I did, on the other hand, apparently does. More on that in a minute.

I'm ranking the models by structural similarity. We can measure it even if the code doesn't compile. A score of 75% doesn't mean the model passed 75% of the tests or recovered 75% of the original lines of code. [Here's the scorer](harness/structure_v2.py) if you want to argue with the weights.

## How well do IDA and Ghidra do on their own?

This seemed like a reasonable question to ask before going any further. So I fed the decompilation itself into the same scorer.

I immediately ran into another issue. I was comparing a tiny varint decoder to a listing containing, among other things, a good chunk of the Microsoft C runtime. The LLM was free to throw all of that away.

We relinked the original object files with a linker map, verified that the addresses and bytes in the code section matched the original, and used the map to pick out the functions belonging to our program. We kept the decompiler's output for those functions as is. The models never got the map, the original names or the filtered listing.

| What we scored | IDA | Ghidra |
|---|---:|---:|
| Everything the decompiler exported | 35.84% | 23.32% |
| Just the application functions | 40.45% | 34.62% |
| GPT-6.2 Sol | 65.15% | 64.81% |
| Gemini 4 Neon | 73.18% | 73.20% |
| Claude Opus 5.6 | 75.72% | 75.84% |

IDA beat Ghidra on 49 out of 50 binaries when scoring the application functions directly. After passing the output through Gemini, the difference between the two averages was **0.02 percentage points**. I thought maybe the differences were just cancelling each other out. If you take the absolute difference for each binary and then average those, you get 5.85 points for the raw listings, 1.56 for Sol, 1.52 for Gemini and 1.92 for Opus.

Would I choose an RE tool based on this table? No. For starters, I'm feeding IDA and Ghidra pseudo-C to a C parser. It reported parse errors in 31 of the 50 filtered IDA listings and two of the Ghidra ones. The models also got the extra information from the binary and the command line contract. And if you use IDA or Ghidra for a living, you probably do a little more than export the entire decompilation and close the database.

## So which model is king?

| Mean score | Sol | Gemini | Opus |
|---|---:|---:|---:|
| **Structural similarity** | **64.98%** | **73.19%** | **75.78%** |
| Syntax tree | 61.79% | 73.12% | 71.49% |
| Control flow | 67.32% | 69.00% | 77.18% |
| Local data flow | 50.39% | 55.43% | 68.82% |
| Types | 68.03% | 82.28% | 79.15% |
| Constants | 79.00% | 88.96% | 85.64% |

Opus. Now look at the rest of the table.

Gemini actually won three of the five categories. Opus made up the difference on control flow and local data flow. Averaging the three answers for each prompt, Opus came out ahead on 70 prompts and Gemini on 30. Opus beat Sol on all 100.

![Mean structural similarity by program. Gemini leads on the object system, garbage collector and DSP. Opus leads on the other seven.](figures/programs.svg)

My favorite example is [obj](programs/p04_obj/src/core.c). Gemini beat Opus on every single build of this program, with both decompilers. On average it scored 76.50% vs. 67.27% for Opus and 60.42% for Sol.

Take the first answer from each model on [B0 with IDA](prompts/p04_obj/B0/ida.md). All three figured out that there's a vtable, a reference count and a pointer to the object's state. That's already pretty useful. Now look at how you create an object.

```c
/* Original, signatures only */
obj_device *obj_new_scale(int64_t k)
obj_device *obj_new_offset(int64_t k)
obj_device *obj_new_accum(void)
obj_device *obj_new_mix(obj_device *a, obj_device *b)

/* Gemini */
static Obj *new_scale(int64_t k)
static Obj *new_offset(int64_t k)
static Obj *new_accum(void)
static Obj *new_mix(Obj *a, Obj *b)
```

Opus noticed that three of those objects are basically a value and a different set of function pointers. So it rolled their creation into one function, `value_device_new(const DeviceOps *ops, long long value)`. Sol did something similar. Again, perfectly reasonable code. Gemini's version is almost line for line what was there as far as those signatures are concerned.

## How much of this is just the way you write C?

Remember the loop variable?

```c
for (int i = 0; i < n; ++i) { /* ... */ }
```

vs.

```c
int i;
for (i = 0; i < n; ++i) { /* ... */ }
```

I went looking for the first form in the original programs. Zero. A simple pattern matched it in about 3% of Opus's loops, 72% of Sol's and 81% of Gemini's.

So we took copies of the sources and the answers, moved those declarations outside the loop and [scored the code again](results/loop-style.json).

| | Sol | Gemini | Opus |
|---|---:|---:|---:|
| As submitted | 64.98% | 73.19% | 75.78% |
| Moving the declarations | 66.76% | 75.48% | 75.91% |

**The gap between Opus and Gemini went from 2.60 points to 0.44.** Just by changing where you declare a variable.

Before anyone takes the second row and runs with it, this was a regex on copies of the code. Moving a declaration can change its scope. We only rescored the text. I'm keeping the first row as the official result. What interests me is how much one fairly arbitrary coding convention moved the needle.

And who picked the coding conventions in the original programs? DeepSeek did. That's something I'd want to know before looking at a DeepSeek score on this particular dataset.

There's also the small matter of having ten programs. Compiling the same ten programs five different ways, running two decompilers and asking three times gives you a lot of numbers. You still have ten programs. If I resample whole programs and keep all their builds and attempts together, the approximate 95% interval for the Opus minus Gemini difference runs from -1.09 to +6.16 points. Change the mix of programs and I wouldn't be particularly surprised if the order changed.

So, am I going to switch the model in my RE system based on a 2.60 point difference? I'd start by looking at which of these binaries actually resembles the stuff I'm working on. If most of my day involved recovering object layouts and figuring out indirect calls, I'd be a lot more interested in what happened on `obj` than in who won the varint decoder.

I put the [prompts, reference sources, test cases and scoring harness](README.md) together so you can run this against your own model. You don't need a copy of IDA or Ghidra to do it. [Here are the individual scores](results/attempts.json) if you just want to play around with the numbers.
