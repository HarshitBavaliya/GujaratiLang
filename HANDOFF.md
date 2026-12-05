# GujaratiLang project handoff

Use this file to resume work on GujaratiLang in a later session or with another
coding assistant. It summarizes the project state as of **2026-12-05 (v4.8.0 built & verified locally)**.
Recheck `git status`, `CMakeLists.txt`, and Marketplace status before acting
because versions and workflow status can change.

## Project

- **Repository:** <https://github.com/HarshitBavaliya/GujaratiLang>
- **Default branch:** `main`
- **Local workspace:** `D:\gujaratilang`
- **Core architecture:** Single-compilation-unit pure ANSI C99 interpreter, AOT compiler, WebAssembly emitter, and multi-domain runtime in [src/main.c](file:///D:/gujaratilang/src/main.c) (~42.9k lines, zero external C dependencies).
- **Trilingual parity:** Programs (`.gj`) support **Native Gujarati Unicode** (`આવો`, `છાપો`, `જો`, `કાર્ય`), **Romanized Gujarati** (`aavo`, `chhapo`, `jo`, `kary`), and **English** (`start`, `print`, `if`, `function`) keywords interchangeably.

---

## Current state (v4.8.0 built locally; latest published tag v4.7.0)

- **Local workspace version:** `4.8.0` (*Veg, Jivant-Sarthi, Satya-GGUF & Vega-Doot*) in [CMakeLists.txt](file:///D:/gujaratilang/CMakeLists.txt#L5) and [src/main.c](file:///D:/gujaratilang/src/main.c), passing **1,220 / 1,220 CTest cases (100% pass rate)**.
- **Latest published release:** `v4.7.0` (*Kosh, Doot, Vidya & S.A.R.T.H.I.*), commit `dfcb9e7`, tag `v4.7.0`, with [Cross-platform release](file:///D:/gujaratilang/.github/workflows/release.yml) run `47519149681` completed (`success`).
- **VS Code extension:** Updated to `v4.8.0` with zero-dependency [editors/vscode/extension.js](file:///D:/gujaratilang/editors/vscode/extension.js), [editors/vscode/package.json](file:///D:/gujaratilang/editors/vscode/package.json#L5), [syntaxes/gujarati.tmLanguage.json](file:///D:/gujaratilang/editors/vscode/syntaxes/gujarati.tmLanguage.json), [snippets/gujarati.code-snippets](file:///D:/gujaratilang/editors/vscode/snippets/gujarati.code-snippets), [README.md](file:///D:/gujaratilang/editors/vscode/README.md), and [CHANGELOG.md](file:///D:/gujaratilang/editors/vscode/CHANGELOG.md).
- **Automated tests:** **1,220 CTest cases** (`1,208` feature/unit suites in [tests/run_test.cmake](file:///D:/gujaratilang/tests/run_test.cmake) + `12` production examples in [examples/](file:///D:/gujaratilang/examples)).
- **Website:** Updated [website/index.html](file:///D:/gujaratilang/website/index.html), [website/history.html](file:///D:/gujaratilang/website/history.html), and [website/docs.html](file:///D:/gujaratilang/website/docs.html) for `v4.8.0` (remember `/website/` is gitignored and hosted locally/separately).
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

## Completed in v4.7.0 (Archived Plan Summary)

- **Phase 1 (`Vidya-LSP`):** `lsp_parse_diagnostics`, `lsp_hover_symbol`, `lsp_complete_prefix`, `project_scaffold_write`, `project_manifest_read`, `gujarati vidya:lsp`, real disk scaffolding in `run_cli_new_starter_kit`.
- **Phase 2 (`Kosh-Prabandhak`):** `pkg_manifest_parse`, `pkg_semver_satisfies`, `pkg_lockfile_generate`, `pkg_checksum_verify`, `pkg_resolve_graph`, `pkg:init`/`pkg:add`/`pkg:install`/`pkg:verify`, `gujarati_modules/` import resolution.
- **Phase 3 (`Sukshma-Talim`):** `lora_adapter_create`, `lora_forward_merge`, `lora_train_step`, `kv_cache_quantize_q8`, `transformer_grammar_mask`, `llm_eval_perplexity`, `llm:finetune`, `llm:eval`.
- **Phase 4 (`Doot-Setu`):** `llm_sse_stream_chunk`, `agent_tool_bind`, `agent_tool_dispatch`, `agent_memory_compact`, `vector_store_save`, `vector_store_load`, `llm:serve`.
- **Phase 5 (`Kits & Tests`):** `--kit=mcp-agent`, `--kit=pkg-lib`, `--kit=sarthi`/`--kit=jarvis`, 50 `v470_*` CTest suites (1,150 total), VS Code `4.7.0`, and [docs/SARTHI_JARVIS.md](file:///D:/gujaratilang/docs/SARTHI_JARVIS.md).
- **Phase 6 (`S.A.R.T.H.I.`):** 14 trilingual built-ins (`sarthi_goal_plan` through `sarthi_device_command`) + `sarthi:boot` / `sarthi:status` for zero-external-AI personal OS intelligence.

---

## Planned next release: v4.8.0

**Proposed Theme:** *Veg, Jivant-Sarthi, Satya-GGUF & Vega-Doot* — Bytecode VM Engine, Live OS/Audio/HUD S.A.R.T.H.I. Runtime, Real Binary GGUF Inference, Live VS Code LSP Host & HPApiClient Acceleration Engine  
**Target Specification:** 65-Point Mega-Milestone (Phases 1–5: 50 pts + Phase 6: 15 pts) | **Target Test Count:** 1,220+ Automated Tests (100% Pass Rate)

### Phase 1: Veg-VM (વેગ-વીએમ) Bytecode Compiler & Virtual Machine (12 Points)
- **Why:** Replace AST tree-walking bottlenecks on compute-heavy loops (neural nets, LoRA, S.A.R.T.H.I. reasoning) with a pure C99 stack/register bytecode VM while keeping 100% language parity.
- **Deliverables:**
  1. Bytecode emitter & constant pool (`OP_CONST`, `OP_LOAD`, `OP_STORE`, `OP_ADD`, `OP_CALL`, `OP_JMP`, `OP_JMP_IF_FALSE`, `OP_RET`).
  2. CLI `--vm` / `gujarati compile:bc <file.gj> [out.gjbc]` and `vm_compile` / `vm_exec` built-ins.

### Phase 2: Jivant-Sarthi (જીવંત-સારથી) Live Audio, Real Host Telemetry & Web HUD Server (14 Points)
- **Why:** Upgrade `S.A.R.T.H.I.` from snapshot helpers to a continuously running, live J.A.R.V.I.S. daemon with real OS metrics, audio I/O, and browser/terminal HUD.
- **Deliverables:**
  1. **Live Host Telemetry:** Real CPU/RAM/disk/battery readers (`GetSystemTimes`/`GlobalMemoryStatusEx` on Windows, `/proc/stat`/`/proc/meminfo` on Linux, `sysctl` on macOS) via `sys_live_telemetry()`.
  2. **Live Audio/Voice I/O:** Pure OS-native PCM audio playback/capture hooks (`winmm` on Windows, `ALSA`/WAV pipe on Linux/macOS) for offline wake-word & speech playback.
  3. **Live HTTP + SSE HUD Server:** Real non-blocking Winsock/POSIX socket loop in `gujarati sarthi:hud [port]` and `gujarati llm:serve [model.gguf] [port]` serving an interactive J.A.R.V.I.S. web HUD + `/v1/chat/completions` SSE stream.

### Phase 3: Satya-GGUF (સત્ય-જીજીયુએફ) Real Binary GGUF v3 Execution Engine (12 Points)
- **Why:** Upgrade `GGUF-Kosh` and `Smriti-Sutra` to parse real `.gguf` binary tensor tables on disk (`mmap`/`CreateFileMapping` + `fread` fallback) and run real multi-layer quantized inference (`Q4_0`/`Q8_0`/`F32` GEMV -> RMSNorm -> RoPE -> GQA -> SwiGLU -> logits).
- **Deliverables:**
  1. Real GGUF v3 binary header, KV metadata, and tensor offset table parser in pure C99.
  2. End-to-end forward pass runner (`gguf_run_forward`) tested against synthetic binary `.gguf` fixtures in CTest.

### Phase 4: Vidya-IDE Live VS Code LSP Client & `gujarati test` Runner (6 Points)
- **Why:** Connect VS Code directly to `gujarati vidya:lsp --stdio` and provide a built-in `.gj` test runner for user projects.
- **Deliverables:**
  1. Expand `run_cli_vidya_lsp` with `textDocument/didChange`, `textDocument/definition`, `textDocument/documentSymbol`, and real `v47_lsp_parse_diagnostics_helper` diagnostics push.
  2. Zero-dependency VS Code LSP client wiring in [editors/vscode/](file:///D:/gujaratilang/editors/vscode) + `gujarati test [dir]` CLI runner.

### Phase 5: Starter Kits 26–28, 1,220+ Tests Milestone & Release Packaging (6 Points)
- **Deliverables:**
  1. Starter Kit 26 (`--kit=sarthi-hud` live J.A.R.V.I.S. Voice + Web HUD), Starter Kit 27 (`--kit=vm-bench`), and Starter Kit 28 (`--kit=hpapi` / `--kit=apiclient` HPApiClient companion bridge & benchmark suite).
  2. 70+ new `v480_*` CTest tests reaching **1,220+ Automated Tests (100% Pass Rate)**, docs, VS Code `4.8.0`, and `v4.8.0` release tag.

### Phase 6: Vega-Doot (વેગ-દૂત) — HPApiClient (`hpapiclient.hp-square.com`) Acceleration & Protocol Engine (15 Points)
- **Why:** Make [HPApiClient](https://hpapiclient.hp-square.com) dramatically faster, CORS-free for local/private APIs, more feature-rich across protocols, and capable of offline AI response analysis with zero cloud dependencies.
- **Deliverables:**
  1. **CORS-Free High-Speed Local Companion Bridge & Connection Pool (`gujarati api:bridge [port]`):**
     - Multithreaded pure C99 Winsock/POSIX keep-alive HTTP/HTTPS-relay bridge (`api_pool_create`, `api_request_exec`) enabling `hpapiclient.hp-square.com` to hit `localhost`, private LAN endpoints, and custom headers/certs at native C speed without browser CORS/preflight overhead.
  2. **Parallel Load & Latency Benchmarking (`gujarati api:bench <spec.json>`):**
     - Concurrent worker-pool load generator (`api_load_bench`) with monotonic microsecond timing (`timer_monotonic_micros`) returning exact `p50`/`p95`/`p99` latency percentiles, RPS throughput, and status-code histograms.
  3. **Instant cURL / OpenAPI 3.0 / Postman Parser & Code-Generator:**
     - Zero-latency pure C99 parsers & exporters (`api_import_curl`, `api_import_openapi`, `api_import_postman`, `api_codegen`) converting specs directly into executable GujaratiLang, fetch, or cURL scripts.
  4. **Protocol Probes & Instant OpenAPI Mock Server (`gujarati api:mock <openapi.json> [port]`):**
     - `api_ws_probe` (WebSocket frame RTT & echo probe), `api_sse_tap` (SSE event stream validator), `api_graphql_introspect`, and `api_mock_serve` to spin up live mock endpoints locally from any OpenAPI/Postman collection.
  5. **Zero-External-AI Response Analyzer & Env Diff (`api_response_analyze`, `api_response_diff`):**
     - Uses local `Smriti-Sutra` + `Kavach`/`Suraksha` + `Praman` to infer JSON schemas, flag leaked secrets/PII in headers/bodies, detect latency anomalies, auto-generate contract assertions, and structurally diff `staging` vs `prod` responses.
  6. **Starter Kit 28 (`--kit=hpapi` / `--kit=apiclient`):**
     - Scaffolds a ready-to-run `HPApiClient` companion bridge, OpenAPI mock server, environment diff checks, and parallel load-benchmark suite.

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
The current `v4.8.0` test suite has **1,220 test cases** (`1,208` unit/feature + `12` example tests).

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
