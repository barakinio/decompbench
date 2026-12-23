# Decompilation benchmark

How close does decompiler output come to the original C, and how much do AI models
improve it? Each function is swapped back into its own project, rebuilt, and run against
the project's tests. Every binary under test is open-source code compiled here.

## Whole-program reconstruction

The [whole-program benchmark](whole-program/README.md) asks models to reconstruct ten complete Windows programs from IDA and Ghidra output. [Read the writeup](whole-program/ARTICLE.md) or [run the frozen prompts](whole-program/README.md#try-one-prompt) without installing either decompiler.

## Windows (main benchmark)

PE DLLs built from source with MSVC 19.44.35230 and clang-cl 23.1.7 (Windows SDK
10.0.26100), in five configs: `msvc-Od`, `msvc-O1`, `msvc-O2`, `clangcl-Od`,
`clangcl-O2`. The answer key comes from the PDB (addresses) and clang's AST (exact source
ranges). The decompilers only ever see the stripped DLL.

Projects: zlib (commit a28e8d5), Lua 5.5.1 (7579fc9), libxml2 2.15.4 (9649899).
Decompilers: Ghidra 12.2 headless (default analysis, PDB analyzers off) and angr 10.0.8.

### Controls and decompiler results (tests pass)

"Names" is the second column of plan section 2.8: address names (`FUN_…`, `sub_…`) are
renamed to the answer key's names inside the harness before the swap. Normalising the
original changes nothing in any config.

| Project | Config | Functions | Original passes | Reached by tests | Ghidra raw | Ghidra names | angr raw | angr names |
|---|---|---|---|---|---|---|---|---|
| zlib | msvc-Od | 164 | 164 | 114 | 15 | 58 | 22 | 87 |
| zlib | msvc-O1 | 149 | 149 | 105 | 5 | 40 | 7 | 23 |
| zlib | msvc-O2 | 147 | 147 | 103 | 15 | 41 | 22 | 40 |
| zlib | clangcl-Od | 164 | 164 | 114 | 2 | 6 | 2 | 6 |
| zlib | clangcl-O2 | 132 | 132 | 89 | 1 | 1 | 1 | 1 |
| Lua | msvc-Od | 1129 | 1129 | 1085 | 14 | 338 | 27 | 550 |
| Lua | msvc-O1 | 832 | 832 | 799 | 20 | 272 | 12 | 74 |
| Lua | msvc-O2 | 774 | 774 | 742 | 18 | 191 | 11 | 62 |
| Lua | clangcl-Od | 1129 | 1129 | 1085 | 0 | 18 | 0 | 22 |
| Lua | clangcl-O2 | 667 | 667 | 638 | 0 | 1 | 0 | 0 |
| libxml2 | msvc-Od | 2771 | 2771 | 2514 | 177 | 626 | 245 | 964 |
| libxml2 | msvc-O1 | 2515 | 2515 | 2274 | 160 | 495 | 162 | 378 |
| libxml2 | msvc-O2 | 2345 | 2345 | 2148 | 151 | 418 | 169 | 338 |
| libxml2 | clangcl-Od | 2771 | 2771 | 2514 | 13 | 41 | 14 | 49 |
| libxml2 | clangcl-O2 | 2208 | 2208 | 2048 | 12 | 18 | 13 | 18 |

"Reached by tests": the original with `__debugbreak()` at entry makes the tests fail.
libxml2's `DllMain` traps in the loader and is counted as reached.

Reading the table:
- MSVC accepts calls to undeclared functions, so raw output often compiles and then fails
  at link time on `FUN_…` names; renaming fixes that. clang-cl rejects such code at
  compile time, so little gets that far.
- Renaming can also lower compiles: under its real name a candidate is checked against
  the project's prototype ("conflicting types").
- angr finds no function at 1–3% of -O1/-O2 addresses; the Ghidra export creates one
  there, the angr export reports a failure.

### Model rewrite pilot (msvc-O2 and clangcl-O2, 100 functions per project)

One seeded sample (seed 1) of Ghidra output per project and config, in two conditions:
**named** (real function names) and **blind** (neutral `func_NNN` ids, shuffled; calls
to other exported functions still carry real names, so blind is only partly blind).
Overlap with the original (6-gram share, longest shared token run) is the memorisation
check; Ghidra's own output scores a median longest run of 4 tokens.

Opus 5.5 as Claude Code subagents (25 functions each, compile-and-link check, at most 3
per function), tests pass / median structure similarity / median 6-gram overlap:

| Project, config | Ghidra | Named | Blind |
|---|---|---|---|
| zlib msvc-O2 | 12 / 0.29 | 98 / 0.967 / 0.92 | 100 / 0.960 / 0.92 |
| zlib clangcl-O2 | 0 / 0.30 | 100 / 0.982 / 0.94 | 99 / 0.970 / 0.92 |
| Lua msvc-O2 | 2 / 0.33 | 99 / 1.0 / 1.0 | 98 / 1.0 / 1.0 |
| Lua clangcl-O2 | 0 / 0.28 | 99 / 1.0 / 1.0 | 99 / 0.99 / 0.99 |
| libxml2 msvc-O2 | 11 / 0.33 | 100 / 0.981 / 0.91 | 100 / 0.943 / 0.78 |
| libxml2 clangcl-O2 | 0 / 0.29 | 100 / 0.970 / 0.89 | 94 / 0.919 / 0.81 |

GPT-6.2 Instant in ChatGPT (Temporary Chat, searches off, one reply per prompt, no
compiler feedback), msvc-O2 only:

| Project | Named | Blind |
|---|---|---|
| zlib | 87 / 0.857 / 0.68 | 76 / 0.824 / 0.63 |
| Lua | 87 / 0.869 / 0.78 | 73 / 0.747 / 0.56 |
| libxml2 | 68 / 0.741 / 0.39 | 41 / 0.671 / 0.23 |

The two runs differ in more than the model (an agent with a compile check against
single chat replies), so they are not a head-to-head comparison. Cost per run (tokens,
seconds) is in `results/win/<project>/<config>/cost-<label>.json`; chat token counts are
estimates (characters / 4). Opus rewrites reproduce much of the public source verbatim,
with or without names.

### Reproduce (per project and config)

```
python windows/fetch.py <project>
python windows/build.py <project> <config>
python windows/funcmap_pdb.py <project> <config>
python windows/strip_pe.py <project> <config>
python windows/swap_eval_win.py <project> <config> original --jobs 8
python windows/swap_eval_win.py <project> <config> trap --jobs 8
python windows/decompile_ghidra.py <project> <config>
.venv\Scripts\python windows\decompile_angr_win.py <project> <config> --jobs 4
python windows/swap_eval_win.py <project> <config> ghidra work/win/<project>/<config>/dec-ghidra.json
.venv\Scripts\python windows\normalise_names.py <project> <config> ghidra work/win/<project>/<config>/dec-ghidra.json
python windows/swap_eval_win.py <project> <config> ghidra-norm work/win/<project>/<config>/cand-ghidra-norm.json
```

Model runs: `windows/model_task.py make` writes agent task folders or chat prompts,
`model_task.py collect` gathers the code and cost, `windows/audit_agent.py` reads an
agent transcript for tokens, time and any access outside its folder. The plan and its
decisions are in `docs/WINDOWS_PLAN.md`.

## Linux pilot on zlib (reference implementation)

This is a harness check, not a result to publish. It shows the pipeline works end to end
before porting it to Windows (MSVC, PDB, IDA, Ghidra). angr stands in for the decompiler
here, because Ghidra's release and MSVC aren't available in this workspace.

Run on 2026-12-06 · zlib commit a28e8d5 · clang 18.1.3 · angr 10.0.8 · x86-64 Linux

### Pipeline

| Step | Script | What it does |
| --- | --- | --- |
| Build | `scripts/zlib_build.sh` | Builds libz.so and the test drivers at a given -O level |
| Tests | `scripts/zlib_test.sh` | example, infcover, and minigzip round trips on seeded data |
| Answer key | `scripts/funcmap.py`, `scripts/srcfuncs.py` | Debug info gives each function's address; clang's AST gives its exact source range |
| Decompile | `scripts/decompile_angr.py` | Stand-in decompiler on the stripped binary |
| Tiers 1 and 2 | `scripts/swap_eval.py` | Swap one function into the source, rebuild, relink, run the tests |
| Tier 3 | `scripts/structure.py` | Shape similarity of tree-sitter node sequences, plus counts |

### Harness checks (all pass)

| Check | O0 | O2 |
| --- | --- | --- |
| Source functions matched to the binary | 163 of 163 | 120 of 163 (43 inlined away) |
| Original code swapped back in passes the tests | 163 of 163 | 120 of 120 |
| Trap at entry makes the tests fail (= tests reach it) | 114 of 163 | 81 of 120 |
| Structure similarity of the original against itself | 1.000 | 1.000 |

### Stand-in decompiler results

| Tier | O0 | O2 |
| --- | --- | --- |
| 1. Compiles in the project | 6 of 163 | 7 of 120 |
| 1. Compiles and links | 1 of 163 | 1 of 120 |
| 2. Tests still pass | 1 of 163 | 1 of 120 |
| 3. Median structure similarity | 0.384 | 0.262 |
| 3. gotos (source / output) | 25 / 93 | 25 / 309 |
| 3. casts (source / output) | 520 / 1,536 | 447 / 3,107 |
| 3. non-blank lines (source / output) | 7,101 / 13,317 | 6,032 / 17,512 |

Main compile failure: the decompiled signature conflicts with the project's header
(87 of 157 failures at O0). This is the gap the model-rewrite track measures.

### Reproduce

```
bash scripts/zlib_build.sh third_party/zlib work/base-O0 O0
python3 scripts/funcmap.py work/base-O0/libz.so third_party/zlib work/funcmap-O0.json
llvm-strip --strip-all -o work/base-O0/libz.stripped.so work/base-O0/libz.so
python3 scripts/decompile_angr.py work/base-O0/libz.stripped.so work/funcmap-O0.json work/dec-angr-O0.json 90
python3 scripts/swap_eval.py O0 work/funcmap-O0.json original
python3 scripts/swap_eval.py O0 work/funcmap-O0.json trap
python3 scripts/swap_eval.py O0 work/funcmap-O0.json angr work/dec-angr-O0.json
python3 scripts/structure.py O0 work/funcmap-O0.json angr work/dec-angr-O0.json
```

### Model rewrite track

Two ways to run the same models, kept as separate results:

- **API runs** (`scripts/refine.py`): a fixed prompt, one function per call, optional
  compiler feedback. Keys come only from `ANTHROPIC_API_KEY`, `OPENAI_API_KEY` and
  `GEMINI_API_KEY`. Every prompt and reply is logged under `logs/`.
- **Coding-agent runs** (Claude Code, Codex, Gemini CLI): each agent gets an identical
  task folder with the decompiled functions, `TASK.md` and a `./check` command that
  compiles a rewrite inside the project and prints only error lines (no source quoted, no
  file names, no test results).

```
# make one task folder per agent, from the same decompiler output
python3 scripts/make_agent_task.py O2 work/funcmap-O2.json work/dec-angr-O2.json agents/claude-O2
# ... run the agent inside agents/claude-O2 ...
python3 scripts/collect_agent.py agents/claude-O2 work/cand-claude-O2.json
python3 scripts/swap_eval.py O2 work/funcmap-O2.json claude work/cand-claude-O2.json
python3 scripts/structure.py O2 work/funcmap-O2.json claude work/cand-claude-O2.json
```

Agents can still read the source on disk if they ignore the rules, so run them where
`third_party/` isn't readable from the task folder, and keep each agent's transcript.

### Not done yet

- IDA Free via MCP: waiting for permission from Hex-Rays.
- Tier 4 (types and names against the debug info) and tier 5 (readability judge).
- Linux regression check of the shared scripts in WSL (needs clang, lld, llvm there).
- Model runs beyond the 100-function pilot.
