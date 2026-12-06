# Decompilation benchmark: Linux pilot on zlib

This is a harness check, not a result to publish. It shows the pipeline works end to end
before porting it to Windows (MSVC, PDB, IDA, Ghidra). angr stands in for the decompiler
here, because Ghidra's release and MSVC aren't available in this workspace.

Run on 2026-12-06 · zlib commit a28e8d5 · clang 18.1.3 · angr 10.0.8 · x86-64 Linux

## Pipeline

| Step | Script | What it does |
| --- | --- | --- |
| Build | `scripts/zlib_build.sh` | Builds libz.so and the test drivers at a given -O level |
| Tests | `scripts/zlib_test.sh` | example, infcover, and minigzip round trips on seeded data |
| Answer key | `scripts/funcmap.py`, `scripts/srcfuncs.py` | Debug info gives each function's address; clang's AST gives its exact source range |
| Decompile | `scripts/decompile_angr.py` | Stand-in decompiler on the stripped binary |
| Tiers 1 and 2 | `scripts/swap_eval.py` | Swap one function into the source, rebuild, relink, run the tests |
| Tier 3 | `scripts/structure.py` | Shape similarity of tree-sitter node sequences, plus counts |

## Harness checks (all pass)

| Check | O0 | O2 |
| --- | --- | --- |
| Source functions matched to the binary | 163 of 163 | 120 of 163 (43 inlined away) |
| Original code swapped back in passes the tests | 163 of 163 | 120 of 120 |
| Trap at entry makes the tests fail (= tests reach it) | 114 of 163 | 81 of 120 |
| Structure similarity of the original against itself | 1.000 | 1.000 |

## Stand-in decompiler results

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

## Reproduce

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

## Model rewrite track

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

## Not done yet

- Windows port: MSVC and clang-cl builds, PDB answer key, Ghidra headless export, IDA via MCP.
- Tier 4 (types and names against the debug info) and tier 5 (readability judge).
- The model-rewrite track and memorisation controls.
