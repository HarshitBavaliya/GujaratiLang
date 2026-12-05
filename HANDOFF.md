# GujaratiLang project handoff

Use this file to resume work on GujaratiLang in a later session or with another
coding assistant. It summarizes the project state as of **2026-12-05 (v4.7.0 local milestone)**.
Recheck `git status`, `CMakeLists.txt`, and Marketplace status before acting
because versions and workflow status can change.

## Project

- **Repository:** <https://github.com/HarshitBavaliya/GujaratiLang>
- **Default branch:** `main`
- **Local workspace:** `D:\gujaratilang`
- **Core architecture:** Single-compilation-unit pure ANSI C99 interpreter, AOT compiler, WebAssembly emitter, and multi-domain runtime in [src/main.c](file:///D:/gujaratilang/src/main.c) (~42.9k lines, zero external C dependencies).
- **Trilingual parity:** Programs (`.gj`) support **Native Gujarati Unicode** (`આવો`, `છાપો`, `જો`, `કાર્ય`), **Romanized Gujarati** (`aavo`, `chhapo`, `jo`, `kary`), and **English** (`start`, `print`, `if`, `function`) keywords interchangeably.

---

## Current state (v4.7.0 implemented locally; latest published tag v4.6.0)

- **Local workspace version:** `4.7.0` (*Kosh, Doot, Vidya & S.A.R.T.H.I.*) in [CMakeLists.txt](file:///D:/gujaratilang/CMakeLists.txt#L5) and [src/main.c](file:///D:/gujaratilang/src/main.c), passing **1,150 / 1,150 CTest cases (100% pass rate)**.
- **Latest published GitHub tag:** `v4.6.0` (*Bhasha & Smriti*). Tag `v4.7.0` when ready to trigger [.github/workflows/release.yml](file:///D:/gujaratilang/.github/workflows/release.yml).
- **VS Code extension:** Updated to `v4.7.0` in [editors/vscode/package.json](file:///D:/gujaratilang/editors/vscode/package.json#L5), [syntaxes/gujarati.tmLanguage.json](file:///D:/gujaratilang/editors/vscode/syntaxes/gujarati.tmLanguage.json), [snippets/gujarati.code-snippets](file:///D:/gujaratilang/editors/vscode/snippets/gujarati.code-snippets), and [CHANGELOG.md](file:///D:/gujaratilang/editors/vscode/CHANGELOG.md).
- **Automated tests:** **1,150 CTest cases** (`1,138` feature/unit suites in [tests/run_test.cmake](file:///D:/gujaratilang/tests/run_test.cmake) + `12` production examples in [examples/](file:///D:/gujaratilang/examples)), run across Ubuntu, Windows, macOS Intel, and macOS ARM64 via [.github/workflows/ci.yml](file:///D:/gujaratilang/.github/workflows/ci.yml) and [.github/workflows/release.yml](file:///D:/gujaratilang/.github/workflows/release.yml).
  ```powershell
  code --install-extension HarshitBavaliya.gujarati
  ```
- **Website & docs:** Official portal & playground at <https://gujaratilang.hp-square.com/>; developer docs in [docs/](file:///D:/gujaratilang/docs) (`GETTING_STARTED.md`, `LANGUAGE_REFERENCE.md`, `ARCHITECTURE.md`, `DEVELOPER_GUIDE.md`, `LOCAL_LLM_RAG.md`, `SARTHI_JARVIS.md`, `TEMPLATES_WEB.md`, `TEMPLATES_DESKTOP.md`, `TEMPLATES_ANDROID.md`, `tutorial.md`).

---

## What GujaratiLang v4.6.0 currently offers

### 1. Core Language, Compiler & FFI
- **Runtime & Syntax:** Trilingual lexer/parser/AST evaluator, dynamic tagged-union `Value` types (`number`, `string`, `list`, `dict`, `function`, `class`/instances, `null`), interactive REPL (`--repl`), module imports, error recovery, and UTF-8 string primitives.
- **Native & Portable Compilation:**
  - AOT native compiler (`gujarati --aot input.gj -o output.exe`) and standalone packagers (`build:exe`, `build:apk`).
  - Pure C99 WebAssembly binary compiler & disassembler (`wasm:compile`, `wasm_module_create`, `wasm_emit_binary`, `wasm_validate`).
  - Self-hosting AST reflection & evaluation (`ast:dump`, `ast_parse`, `ast_walk`, `ast_transform`, `ast_eval`).
  - C Foreign Function Interface (`ffi_open`, `ffi_bind`, `ffi_call`, `ffi_close`, `ffi:inspect`).

### 2. Local LLM, Quantization & Offline Vector RAG (`v4.6.0` — *Bhasha & Smriti*)
- **Smriti-Sutra (Transformer Decoder):** `transformer_layer_create`, `transformer_rms_norm`, `transformer_rope_embed`, `transformer_qkv_attention`, `transformer_kv_cache_append`, `transformer_swiglu_forward`, `transformer_sample_logits`; CLI `gujarati llm:infer` / `llm:bench`.
- **GGUF-Kosh (Binary Quantization):** `gguf_open`, `gguf_tensor_info`, `quant_q4_0_decode`, `quant_q8_0_decode`, `quant_gemv_q4`, `quant_gemv_q8`; CLI `gujarati gguf:inspect`.
- **Bhasha-Bodh (BPE & Templates):** `bpe_tokenizer_create`, `bpe_token_to_id`, `bpe_id_to_token`, `bpe_encode`, `bpe_decode`, `bpe_special_tokens`, `chat_template_format`; CLI `gujarati tokenizer:encode`.
- **Smriti-Jaal (Vector DB & RAG):** `vector_index_create`, `vector_insert`, `vector_cosine_similarity`, `vector_knn_search`, `vector_hnsw_index`, `rag_synthesize_prompt`; CLI `gujarati rag:query`.

### 3. Symbolic AI, Knowledge Graphs, Formal Methods & Arrow IPC (`v3.7.0`, `v4.5.0`)
- **Beej-Ganit (CAS):** Symbolic differentiation, integration, simplification, Taylor expansion, companion-matrix roots (`cas:solve`).
- **Gyaan-Jaal (RDF/SPARQL):** SPO triple store, graph pattern matching, BFS traversal, transitive closure, Turtle export (`graph:query`).
- **Anuman-Nyay (Theorem Prover):** CNF normalizer, Robinson unification, DPLL SAT solver, Horn-clause chaining (`prover:prove`).
- **Kosh-Gati (Columnar & Arrow IPC):** 64-byte SIMD-aligned Arrow RecordBatch, RLE & dictionary encoding, IPC stream serialization (`ipc:arrow`, `query:run`, `mapreduce:job`, `ts:aggregate`, `etl:pipeline`).
- **Formal Verification & Safety:** Borrow checker (`check:borrow`), SMT solver (`verify:formal`), design-by-contract (`contract:check`), data race detector (`check:race`).

### 4. Scientific Computing, DSP, Vision, Audio & Quantum (`v4.1.0`–`v4.4.0`)
- **Chitra & Dhvani:** Radix-2 FFT, FIR/IIR filtering (`dsp:fft`), Canny/Harris CV (`vision:detect`), FM synthesis & RIFF/WAVE PCM (`audio:synth`, `audio:play`), MFCC & DTW speech recognition (`speech:mfcc`).
- **Earth & Planetary Sciences:** Weather Arakawa-C NWP (`weather:forecast`), tidal harmonics & Ekman oceanography (`ocean:tide`), seismic multilateration & FDTD (`seismic:locate`), climate/hydrology (`climate:model`).
- **Quantum, Energy, CFD, Space & RTOS:** Quantum circuit statevector simulator (`quantum:simulate`), SIMD primitives (`simd:bench`), Newton-Raphson power flow (`grid:flow`), Lattice Boltzmann CFD (`cfd:simulate`), autodiff tensors (`nn:train`), SGP4/CCSDS CubeSat (`orbit:track`), EDF hard real-time scheduler (`rtos:profile`), Paillier HE & ZK range proofs (`zk:prove`).

### 5. Full-Stack Web, Mobile, Desktop, Enterprise & Decentralized Systems (`v2.1.0`–`v4.0.0`)
- **Web, API & Testing:** `Garvi` HTTP microframework (`garvi:watch`), `Mandhan` SQLite migrations (`migrate`, `db:seed`), `Tarang` WebSockets/SSE (`tarang:serve`), `Setu` GraphQL (`setu:schema`), `Kasauti` headless browser & visual/mock testing (`kasauti`), `Winsock` async HTTP (`http:serve`), Redis-style KV cache & Pub/Sub.
- **Desktop, 3D & Android:** `Shilp` vector canvas/SVG/PNG & desktop windowing (`template:desktop`), `Khel-3D`/`Gati`/`Niyantran` 3D mesh, physics, and ECS (`game:run`), Android NDK/Kotlin/Compose bridges in [android/](file:///D:/gujaratilang/android) (`template:android`).
- **Enterprise & Security:** Double-entry `Khata` accounting (`erp:balance`), Indian GST (`gst:calc`), order-book matching (`orderbook:trade`), pure C99 PDF generator (`pdf:generate`), NIST ML-KEM/ML-DSA post-quantum crypto (`pqc:keypair`), RBAC/OAuth2/Vault (`vault:seal`), `Rakshak` scanner & process tools.
- **Decentralized & Robotics:** DTN RFC 5050 (`dtn:route`), LoRa/BLE mesh (`mesh:simulate`), IPFS UnixFS (`ipfs:hash`), W3C DID/VC (`did:resolve`), BFT Agent Swarms (`swarm:status`), ROS2 DDS/LiDAR SLAM/PID/MAVLink (`ros2:node`, `slam:map`, `drone:telemetry`).

### 6. Starter Kits (`gujarati new <name> --kit=<kit>`)
All **23 starter templates** currently available in `src/main.c` (`breeze` default + 22 domain kits):
- **AI & Knowledge:** `chat-ai`, `rag-search`, `sahayak`, `cas`, `knowledge`, `brahmand`, `agent`
- **Web, Mobile, Desktop & Commerce:** `breeze`, `api`, `desktop`, `mobile`, `commerce`, `kasauti`, `jetstream`, `rakshak`
- **Science, Audio, Vision & Robotics:** `audio`, `synth`, `vision`, `weather`, `seismic`, `quantum`, `energy`, `cubesat`

---

## Planned next release: v4.7.0

**Proposed Theme:** *Kosh, Doot, Vidya & S.A.R.T.H.I.* — Developer Experience (LSP & Package Manager), On-Device LoRA Fine-Tuning, Tool-Calling Agents, Streaming LLM Serving & Sovereign J.A.R.V.I.S.-Class Personal Intelligence  
**Target Specification:** 50-Point Grand Milestone (Phases 1–4: 30 pts + Phase 6: 20 pts) | **Target Test Count:** 1,150+ Automated Tests (100% Pass Rate)

### Phase 1: Vidya-LSP (Language Server) & Real Disk Scaffolding (8 Points)
- **Why:** Currently `gujarati new <name> --kit=<kit>` prints scaffold summaries to stdout rather than writing files, and editor tooling relies solely on static TextMate grammars/snippets.
- **Deliverables:**
  1. **LSP Server (`gujarati lsp`):** Pure C99 JSON-RPC 2.0 stdio server providing live syntax/semantic diagnostics, hover documentation across all 3 keyword styles, symbol completion, and go-to-definition.
  2. **VS Code LSP Client Integration:** Wire [editors/vscode/](file:///D:/gujaratilang/editors/vscode) to launch `gujarati lsp` when available, with graceful fallback to static highlighting.
  3. **Real Disk Scaffolding:** Upgrade `run_cli_new_starter_kit` in [src/main.c](file:///D:/gujaratilang/src/main.c#L18188) to create directories and write runnable `.gj` / `.json` starter files on disk (retaining `--dry-run` for preview mode).
  4. **Built-ins:** `lsp_parse_diagnostics`, `lsp_hover_symbol`, `lsp_complete_prefix`, `project_scaffold_write`, `project_manifest_read` (with trilingual aliases).

### Phase 2: Kosh-Prabandhak (Pure C99 Package Manager) (7 Points)
- **Why:** Projects need reproducible dependency manifests (`gujarati.json` / `gujarati.lock`), version resolution, and checksum verification for reusable `.gj` libraries.
- **Deliverables:**
  1. **CLI Commands:** `gujarati pkg:init`, `gujarati pkg:add <name> [version]`, `gujarati pkg:install`, `gujarati pkg:verify`.
  2. **Built-ins:** `pkg_manifest_parse`, `pkg_semver_satisfies`, `pkg_lockfile_generate`, `pkg_checksum_verify`, `pkg_resolve_graph`.
  3. **Module Resolution:** Integrate `gujarati_modules/` lookup into the interpreter's module loader.

### Phase 3: Sukshma-Talim (On-Device LoRA Fine-Tuning & Quantized KV-Cache) (8 Points)
- **Why:** Extends `v4.6.0`'s `Smriti-Sutra` and `GGUF-Kosh` from read-only inference to memory-efficient adaptation, constrained decoding, and benchmarking.
- **Deliverables:**
  1. **LoRA Adapters:** `lora_adapter_create(rank, alpha)`, `lora_forward_merge`, `lora_train_step` (building on `Brahmand` autodiff).
  2. **Memory & Decoding:** `kv_cache_quantize_q8` (8-bit quantized KV-cache compression), `transformer_grammar_mask` (JSON-schema constrained token masking), and `llm_eval_perplexity`.
  3. **CLI Commands:** `gujarati llm:finetune <dataset.jsonl>` and `gujarati llm:eval <model.gguf>`.

### Phase 4: Doot-Setu (Tool-Calling Agents & SSE Streaming Server) (7 Points)
- **Why:** Connects `Smriti-Sutra` + `Smriti-Jaal` to live HTTP/SSE clients, deterministic tool execution, and persistent disk-backed vector indexes.
- **Deliverables:**
  1. **Streaming HTTP/SSE LLM Server:** `gujarati llm:serve [model.gguf] [port]` serving `/v1/chat/completions` with chunked SSE token streaming (`llm_sse_stream_chunk`).
  2. **Structured Tool Calling:** `agent_tool_bind`, `agent_tool_dispatch`, `agent_memory_compact` with JSON argument validation.
  3. **Persistent Vector Store:** `vector_store_save(idx, path)` and `vector_store_load(path)` so `Smriti-Jaal` HNSW indexes persist across runs.

### Phase 5: Starter Kits 23–25, Tests & Release Packaging
- **New Starter Kits:**
  - Kit 23 (`--kit=mcp-agent`): Local Tool-Calling AI Agent with persistent vector memory.
  - Kit 24 (`--kit=pkg-lib`): Reusable Trilingual GujaratiLang Package & Test Library.
  - Kit 25 (`--kit=sarthi` / `--kit=jarvis`): Full S.A.R.T.H.I. Sovereign Personal Assistant (see Phase 6).
- **Verification & Release Checklist:**
  1. Add `v470_*` regression tests in [tests/run_test.cmake](file:///D:/gujaratilang/tests/run_test.cmake) and [CMakeLists.txt](file:///D:/gujaratilang/CMakeLists.txt) (target **1,150+ tests, 100% pass rate**).
  2. Update `project(gujaratilang VERSION 4.7.0 ...)` in [CMakeLists.txt](file:///D:/gujaratilang/CMakeLists.txt#L5) and CLI version banner in [src/main.c](file:///D:/gujaratilang/src/main.c).
  3. Update [editors/vscode/](file:///D:/gujaratilang/editors/vscode) grammar, snippets, `package.json` (`4.7.0`), and package `.vsix`.
  4. Update [README.md](file:///D:/gujaratilang/README.md), [release/RELEASE_NOTES.md](file:///D:/gujaratilang/release/RELEASE_NOTES.md), and `docs/`, then tag `v4.7.0` to trigger [.github/workflows/release.yml](file:///D:/gujaratilang/.github/workflows/release.yml).

### Phase 6: S.A.R.T.H.I. (સારથી) — Sovereign J.A.R.V.I.S.-Class Autonomous Personal Intelligence (20 Points)
**Name:** **S.A.R.T.H.I.** (*Sovereign Autonomous Reasoning, Telemetry & Holistic Intelligence*) — named after the classical Gujarati/Sanskrit word for an intelligent guide and charioteer (*સારથી*).
- **Core Principle (Zero External AI):** 100% offline, self-intelligent runtime in pure ANSI C99. Never calls OpenAI, Anthropic, Google, or any cloud AI API. Intelligence emerges by fusing GujaratiLang's local `Smriti-Sutra` neural decoder + `Anuman-Nyay` symbolic planner/SAT prover + `Gyaan-Jaal` personal knowledge graph + `Smriti-Jaal` HNSW vector memory + deterministic OS/hardware control.
- **Deliverables:**
  1. **Hybrid Neuro-Symbolic Cognitive Engine (Self-Reasoning & Planning):**
     - Autonomous goal decomposition into executable task DAGs, self-verification of outputs, and automatic retry/re-planning on failure (`sarthi_goal_plan`, `sarthi_reflect_verify`, `sarthi_reason_hybrid`).
     - Combines local GGUF inference with symbolic constraint checking (`Anuman-Nyay`) so plans are logically sound and hallucination-resistant.
  2. **Multi-Tier Sovereign Personal Memory (Encrypted & Persistent):**
     - Episodic memory (past conversations/events in `Smriti-Jaal`), semantic memory (user facts, preferences, and project relationships in `Gyaan-Jaal` RDF triples), and procedural memory (learned multi-step routines/macros) — encrypted at rest via `Suraksha`/`Kavach`.
     - Built-ins: `sarthi_memory_remember`, `sarthi_memory_recall`, `sarthi_habit_learn`.
  3. **Proactive OS, Telemetry & Workshop Automation:**
     - Real-time background daemon using `Samaya` timers and `Rakshak` system/directory watchers to proactively detect anomalies (high CPU/memory, build failures, file changes, network events) and trigger autonomous or approval-gated actions.
     - Contract-enforced safety guardrails (`Praman` + `Suraksha` RBAC) before destructive OS/shell/file operations.
     - Built-ins: `sarthi_os_dispatch`, `sarthi_proactive_watch`, `sarthi_policy_guard`, `sarthi_hud_emit`.
  4. **Offline Multimodal Voice, Vision & Smart-Environment Bridge:**
     - Hands-free local wake-word & voice command pipeline via `Bhasha-Dhvani` (MFCC/DTW) and local audio response via `Dhwani`, plus screen/camera OCR context via `Chitra` and IoT/device mesh orchestration via `Bhuvan`/`Yantram`.
     - Built-ins: `sarthi_voice_listen`, `sarthi_vision_context`, `sarthi_speak_local`, `sarthi_device_command`.
  5. **CLI & Starter Kit 25 (`--kit=sarthi` / `--kit=jarvis`):**
     - CLI: `gujarati sarthi:boot [profile.json]` (launches the sovereign personal assistant daemon & interactive terminal/WebSocket HUD) and `gujarati sarthi:status`.
     - Starter Kit 25 (`gujarati new my_jarvis --kit=sarthi` or `--kit=jarvis`): Scaffolds a runnable J.A.R.V.I.S.-style personal OS assistant with cognitive planner, encrypted long-term memory, proactive system monitor, offline voice/vision hooks, and local HUD dashboard.
     - Regression tests: `v470_sarthi_*` CTest suites covering neuro-symbolic planning, encrypted memory recall, proactive watcher triggers, and policy guardrails.

---

## Build and test

Requirements: CMake 3.16+, a C99 compiler, and Git. On Windows, use Visual
Studio Build Tools with the Desktop development with C++ workload (or Ninja/MSVC).

```powershell
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release
ctest --test-dir build --build-config Release --output-on-failure
.\build\gujarati.exe .\examples\string_utils.gj
```

On Linux/macOS, run the built interpreter as `./build/gujarati ./examples/string_utils.gj`.
The current `v4.7.0` test suite has **1,150 test cases** (`1,138` unit/feature + `12` example tests).

---

## Important workspace notes

- Inspect `git status` before editing or committing.
- Do not stage or commit unrelated local files. The worktree has user-local
  untracked/ignored files under `.vscode/` and `HarshitBavaliya.gujarati`; leave them untouched.
- `/website/` is ignored by `.gitignore` and has local-only website edits.
  Do not publish those changes as part of an unrelated task.
- Never commit or share Marketplace credentials. Publishing requires
  authorization in the user's environment; do not ask them to paste a token
  into chat.
- Extension publication requires incrementing `editors/vscode/package.json`
  `version` for each Marketplace release.
- Preserve existing Gujarati and romanized spellings, including `kary` for
  functions and `ma` as the romanized for-loop separator.
- Keep `README.md`, `docs/`, `examples/`, `tests/`, and `release/RELEASE_NOTES.md` consistent when changing language behavior.
