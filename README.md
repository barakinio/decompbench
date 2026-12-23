# DecompBench v1

How much of a C program can a model recover from a decompiler listing? Give it a frozen prompt, collect one C file and compare the result with the original source. **I rank models by structural similarity and report behavioral tests separately.**

**TL;DR:** Gemini and Opus tie for first, and Sol trails.

Read the write-up: [Can LLMs turn decompiler output back into source code?](https://barakinio.github.io/decompbench/)

![DecompBench scores](figures/scores.svg)

[See an exact prompt](prompts/p00_calib/B0/ida.md) · [Browse the task list](tasks.json) · [Inspect the grades](results/attempts.json) · [Compare programs](figures/programs.svg)

| System | IDA input | Ghidra input | All tests passed |
|---|---:|---:|---:|
| Average wrong program | 41.95% | 41.95% | |
| Everything the decompiler exported | 35.97% | 23.35% | |
| Application-only listing | 40.64% | 34.74% | No standalone builds |
| GPT-6.2 Sol | 67.45% | 67.20% | 298/300 |
| Gemini 4 Neon | 76.35% | 76.49% | 300/300 |
| Claude Opus 5.6 | 76.24% | 76.38% | 298/300 |

The percentages show mean structural similarity. Each model supplied three answers for every combination of 10 programs, 5 builds and 2 decompilers.

Gemini and Opus are tied. The gap is 0.12 points and the program bootstrap interval for Opus minus Gemini is [-3.52, +2.99]. Both lead Sol.

Four answers failed a test. Two are Opus attempts at `p02_vm/B1/ida`. They accept `push +1`, which the original rejects. The compiler folded the `+` and `-` checks into one bitmask, and the answers recovered only the `-`. The other two are Sol attempts at `p05_exc`. They report some error positions wrongly.

## How to read the scores

- **Loop declarations and prototypes barely count.** Without normalization, moving a loop variable into `for (...)` costs a perfect answer 4.1 points on average. With it, 0.7. Leaving out prototypes goes from 0.6 to nothing. [normalize.py](harness/normalize.py) applies the same rewrite to both sides before scoring. Submitted code is still compiled untouched.
- **Scores come with a floor.** Each reference program is scored as an answer for the other nine. The [average wrong program](results/floor.json) gets 41.95%, so zero is not where the scale starts. The report also shows each model above the floor, where 0% is the average wrong program and 100% is the original source.
- **2,481 boundary cases back up the fuzzing.** I planted 400 bugs in the references. The 439 hand-picked cases plus a 600-case fuzz sample per program caught 305. With the [boundary cases](tools/extra_cases.py), 343 are caught. Most survivors cannot change the output.

The boundary outputs were drafted from the reference source on Linux, then confirmed on Windows. MSVC-built references matched all 2,481 boundary cases and the 439 hand-picked ones. `python bench.py confirm --execute-in-vm` repeats that check inside the VM described below.

DeepSeek V4.1 Flash 1214 Free generated the ten reference programs. Shared coding conventions can influence the scores, especially for related models. The [loop-style check](results/loop-style.json) is the experiment that led to the normalization. It used a pre-release scorer, so its totals differ from the table above.

Sol used Codex CLI, Opus used Claude Code subagents, and Gemini used Hermes subagents running `gemini-4-neon`. The Gemini prompt and answer digests checked out. The return did not include solver transcripts.

For 204 Gemini submissions I started a fresh process for every test case. For the remaining 96 I used one Windows AppContainer process per submission, reloading the candidate DLL between cases. This resets the program's globals while sharing process state. I checked five previously graded submissions, including one with known failures. All five matched the saved pass counts and failure samples.

The boundary cases ran on Windows with MSVC 19.50, using one AppContainer process per submission for all three models. All 177 mismatches were reproduced in fresh processes. The [grades](results/attempts.json) identify the execution method used for the hand-picked and fuzz cases in each Gemini submission. The optional behavior command below uses fresh processes.

## Check the results offline

Use Python 3.13 in a fresh virtual environment. Run commands from this directory. The first command uses only the standard library. Installing the pinned parser packages requires a package index or local wheels.

```sh
python report.py
python -m pip install -r requirements.txt
python bench.py verify --baselines
python test_bench.py
```

`report.py` rebuilds the comparisons from numeric grades. Add `--figure` to regenerate both charts. `verify` checks file digests, compares each reference with itself and loads the test corpora. With `--baselines` it also recomputes the 100 filtered listings and the wrong-program floor. These commands never compile or execute submitted C.

The release includes hashes of the historical candidate files and their grades. It omits model answers, conversations and binaries. You can recompute aggregates and regrade the raw baselines. Independently regrading the 900 historical model answers would require those source files.

## Try one prompt

Export a clean folder containing only the selected prompt, its hash, the runner and optional API adapters.

```sh
python bench.py export solver --task p00_calib/B0/ida
```

Give the model the contents of `solver/prompts/p00_calib/B0/ida.md` in a fresh context. Save its entire response as `solver/answers/p00_calib/B0/ida/rep0.md`, creating the directories as needed. A plain `rep0.c` is also accepted. Keep just one of the two files. Then run

```sh
python bench.py score solver/answers --task p00_calib/B0/ida --repeat 1 --model trial --out scores-trial.json
```

You’ll get a structural similarity score, its components and a candidate hash. The JSON field for structural similarity is `L5`. Behavior is recorded as `null` when unreported. The scorer takes the longest C-labelled fence, then the longest other fence, then recognizable raw C. An empty answer or refusal earns zero. A missing or duplicate answer stops scoring. A partial run is labelled as such.

## Run a model across the suite

Use a **new export directory for each model and configuration**. The reference source and expected outputs are public. Keep them out of the solver’s environment. Copy the exported directory to an isolated workspace with no access to this checkout. A working directory alone provides no access control.

```sh
python bench.py export solver-full
```

The runner starts a fresh process for each attempt. It sends the exact prompt as UTF-8 on stdin and saves UTF-8 stdout as the answer. **A default run makes 300 calls.** Check cost and context limits with a single exported task first.

### Use an included API adapter

Inside the one-task export, choose one command below. Replace `MODEL_ID` with your provider's identifier. Only commands using `--send` contact an API. Set the corresponding environment variable in the solver environment. Keep credentials out of the command line and files.

| Adapter | Environment variable |
|---|---|
| Gemini | `GEMINI_API_KEY` |
| Anthropic | `ANTHROPIC_API_KEY` |
| OpenAI-compatible chat completions | `DECOMPBENCH_API_KEY`, optional for a local server |

```sh
python run.py --repeat 1 -- python api.py gemini MODEL_ID --send
python run.py --repeat 1 -- python api.py anthropic MODEL_ID --send
python run.py --repeat 1 -- python api.py openai MODEL_ID --base-url http://localhost:8000/v1 --send
```

The OpenAI-compatible adapter sends the configured key to the specified base URL. Use a trusted endpoint and its own key. To inspect a request offline, pipe the prompt directly into `python api.py gemini MODEL_ID --preview`. Keep preview output out of the answer directory. These adapters request 16,384 output tokens and leave sampling at provider defaults. They are tested against offline fixtures. Model support and output limits can vary. For the full run, use a fresh full export and omit `--repeat 1`.

### Use a custom command

Send logs to stderr. Use a nonzero exit for transport failures. A successful but empty response is an attempt. For example, inside the exported directory, if your adapter is a Python script named `my_model.py`, run

```sh
python run.py -- python my_model.py
```

Your adapter should send one user message containing the full prompt, with no added hints, tools, retrieval, test feedback or prior conversation. Configure the intended model explicitly. The prompt requests a limit of 16,384 output tokens. Record whether your provider enforces it.

### Collect and compare

Repeating the same command resumes at the first missing answer. It checks input hashes and skips files already saved. Keep failed model answers. Retry only transport failures.

Manual collection and other runners work too. Use `answers/<program>/<build>/<decompiler>/rep{0,1,2}.md`. Copy only the answers back to the evaluator, then run

```sh
python bench.py score answers --model my-model --out scores.json
python report.py --add scores.json
```

The comparison requires 300 answers and a unique model label. It reports track means, matched comparisons against Sol, component differences and a program-level bootstrap interval. Keep the entire run together. When sharing scores, include the model ID, date, interface, effort, sampling and output settings, hashes from `tasks.json`, tooling access, interruptions and any deviations. A public corpus can be memorized. Disclose prior access or tuning.

## Optional Windows behavior tests

**The behavior command compiles and executes arbitrary model output. It provides no sandbox.** Only run it inside a disposable Windows x64 VM with the network disabled, no secrets or shared host folders and appropriate resource limits. Prepare Python, dependencies and MSVC before disconnecting. Use a separate VM from the one holding model credentials. Treat the compiler and generated programs as untrusted. For hostile submissions, isolate attempts from one another and protect the grading data.

Set `DECOMPBENCH_VCVARS` to the full path to your MSVC `vcvars64.bat`. In PowerShell inside that VM, use your actual installation path and run

```powershell
$env:DECOMPBENCH_VCVARS = 'C:\path\to\VC\Auxiliary\Build\vcvars64.bat'
python bench.py behavior answers --model my-model --execute-in-vm --out scores-behavior.json
```

Try `--task p00_calib/B0/ida --repeat 1` first with a different output filename. A full run starts more than three million processes. It writes a partial checkpoint after each attempt. The opt-in flag confirms your setup and does not create a VM.

- **L0** compiles one C11 translation unit with MSVC x64 and `/MD`. **L1** links it and checks startup with empty input. Failure leaves subsequent rates unobserved.
- **L2** compares stdout bytes and exit codes on the program’s curated cases. The ten programs have 439 in total.
- **L3** does the same for 10,000 fixed seed-1 inputs per program, using cached outputs from the unoptimized reference build. Cases can repeat. Depending on the program, 6,911 to 9,970 inputs are distinct. All attempts reuse the same corpus.
- **L4** repeats a selected subset of L2 and L3, including errors and large or short cases. It adds no independent coverage.
- **extra** is the boundary suite. It covers limits, every VM opcode, each error path and malformed input.

Each observed level is stored as `[passed, total]`. A perfect submission passes both gates and every checked case. Timeouts and crashes count against it. Tests cannot establish equivalence on unseen inputs. Compiler and execution environments can affect behavior.

## What the score measures

[The implementation](harness/structure.py) runs on [normalized](harness/normalize.py) source and uses Tree-sitter C to compare feature counts. Multiset Dice overlap is twice the number of shared occurrences divided by the combined count. Two empty sets score one. A submission with no parsed functions scores zero. Syntax and types also reuse parts of the [function alignment and type analysis](harness/structural.py).

| Structural similarity component | Weight | Evidence |
|---|---:|---|
| Syntax | 30% | Equal mix of program-wide tree shapes and similarity of aligned functions |
| Control flow | 25% | Branch, loop and other graph edges and their neighborhoods |
| Local data flow | 15% | Lexical definitions and uses within functions |
| Types | 15% | 65% declaration and field shapes, 35% signature and type analysis |
| Constants | 15% | Normalized literals and neighboring initializer values |

The weighted sum is on a 0–1 scale. The report displays percentages. Names receive no direct weight. The scorer compares each answer with one reference implementation, even if the answer would fail to compile. Code style, optimization, dialect and parser errors affect the result.

## Corpus and baselines

The corpus consists of small Windows x64 programs built with MSVC 14.50. B0 uses `/Od`, B1 uses `/O2` with debug information and B2 uses `/O2` without it. B3 enables link-time optimization and folding. B4 adds hardening. Debug information was stripped from the decompilation inputs and PDBs were never loaded.

The prompts include full listings from IDA Pro 9.5 with Hex-Rays or Ghidra 11.4.2, a CLI contract and selected binary context. The [baselines](baselines) use only application functions matched by entry address against private linker maps. Relinking was checked against each original code section. Of 410 mapped application addresses, IDA listings retained 387 and Ghidra retained 370. Missing entries were left missing. No source names were inserted. The raw listings use dialect-specific syntax. None compiled as standalone C.

The benchmark starts at the frozen prompts. Regenerating binaries, decompiler exports or the private linker maps is outside this snapshot. The [results](results) include per-task baseline data, model grades and a diagnostic about loop style. The bootstrap resamples all ten programs with replacement 5,000 times using seed 1. Each sampled program retains its builds, decompilers and attempts.

## License

DecompBench is available under the [MIT License](LICENSE). Use it, change it and share it. The prompts also contain decompiled Microsoft C runtime code that the linker put into the binaries. That code isn't mine to license.
