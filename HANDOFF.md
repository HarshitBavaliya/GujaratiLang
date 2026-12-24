# GujaratiLang project handoff

Use this file to resume work on GujaratiLang in a later session or with another
coding assistant. It summarizes the project state as of **2026-12-24 (v6.0.0 built & verified locally)**.
Recheck `git status`, `CMakeLists.txt`, and Marketplace status before acting
because versions and workflow status can change.

## Project

- **Repository:** <https://github.com/HarshitBavaliya/GujaratiLang>
- **Default branch:** `main`
- **Local workspace:** `D:\gujaratilang`
- **Core architecture:** Modular zero-dependency pure ANSI C99 interpreter, AOT compiler, WebAssembly emitter, and multi-domain runtime split across [src/gj_internal.h](file:///D:/gujaratilang/src/gj_internal.h) and compilation units ([src/lexer.c](file:///D:/gujaratilang/src/lexer.c), [src/parser.c](file:///D:/gujaratilang/src/parser.c), [src/vm.c](file:///D:/gujaratilang/src/vm.c), [src/game.c](file:///D:/gujaratilang/src/game.c), [src/net.c](file:///D:/gujaratilang/src/net.c), [src/ai.c](file:///D:/gujaratilang/src/ai.c), [src/underbash.c](file:///D:/gujaratilang/src/underbash.c), [src/win32_hw.c](file:///D:/gujaratilang/src/win32_hw.c), [src/gpu.c](file:///D:/gujaratilang/src/gpu.c), [src/builtins_legacy.c](file:///D:/gujaratilang/src/builtins_legacy.c), [src/main.c](file:///D:/gujaratilang/src/main.c)).
- **Trilingual parity:** Programs (`.gj`) support **Native Gujarati Unicode** (`આવો`, `છાપો`, `જો`, `કાર્ય`), **Romanized Gujarati** (`aavo`, `chhapo`, `jo`, `kary`), and **English** (`start`, `print`, `if`, `function`) keywords interchangeably.

---

## Current state (v6.0.0 built & verified locally)

- **Build version:** `6.0.0` across 11 modular C99 files, with **1,622 CTest cases** (`1,610` unit/feature + `12` example tests).
- **VS Code extension:** Updated to `v6.0.0` with Sovereign AI v2, HPixel Studio, Vulkan DAG, Raft TCP, AOT OOP & Veg-VM v6 docs/snippets/debuggers ([editors/vscode/package.json](file:///D:/gujaratilang/editors/vscode/package.json#L5), `extension.js`, `snippets/gujarati.code-snippets`).
- **Website & docs:** Updated [docs/GETTING_STARTED.md](file:///D:/gujaratilang/docs/GETTING_STARTED.md), [README.md](file:///D:/gujaratilang/README.md), [release/RELEASE_NOTES.md](file:///D:/gujaratilang/release/RELEASE_NOTES.md), and the `website/` portal (`index.html`, `docs.html`, `history.html`, `sitemap.xml`).

---

## Completed in v6.0.0 (50-Point, 10-Phase Release)

**Theme:** *Sovereign AI v2, Reactive HPixel Studio, Vulkan Compute DAG, Raft TCP/Snapshots, AOT OOP/Closures & Veg-VM v6*  
**Test Suite Size:** 1,622 Automated Tests (`35` new `v600_*` suites)

- **Phases 1 & 2 (`src/ai.c`):** `gguf_mmap_open`, `gguf_q4_dot`, `gguf_q8_dot`, `ai_kv_cache_compact`, `ai_beam_sample`, `ai_speculative_step`, `ai_memory_graph_add`/`query`, `ai_guardrail_scan`, `rag_hybrid_rerank`, `/v1/models` + `/v1/embeddings` in `ai:serve`.
- **Phase 3 (`src/net.c` + `D:\hpixel`):** `hpixel_studio_init`, `hpixel_watch_check`, `hpixel_ws_broadcast` (`/ws/hpixel` RFC 6455), CLI `hpixel:dev`, plus `subscribeStore()` + chunked `streamChat()` in `D:\hpixel\src\gj-bridge.ts`.
- **Phase 4 (`src/gpu.c`):** `gpu_vk_pipeline_build`, `gpu_command_graph_create`/`add`/`exec`, `rms_norm`, `silu`, `softmax_pass`, CLI `gpu:bench --dag`.
- **Phases 5, 6, 7 & 9 (`src/vm.c`, `src/ai.c`, `editors/vscode/`):** `vm_cluster_raft_append_tcp`, `vm_cluster_snapshot_save`/`load`, `vm_cluster_heartbeat`, CLI `vm:cluster --raft --once`, C99 `--aot` class/closure lowering, `Veg-VM v6`, `vm_trace_record`, `vm_memory_stats`, `ic_hit_rate`, Speedscope JSON, DAP `setDataBreakpoints`/`setExceptionBreakpoints`, VS Code `6.0.0`.
- **Phases 8 & 10 (`src/win32_hw.c`, `src/builtins_legacy.c`):** `win_wayland_portal_probe`, `hw_camera_frame_decode`, `win_quartz_event_test`, `hw_usb_hid_report_parse`, CLI `hw:scan --deep`, Starter Kits 66–68, and `35` `v600_*` CTest suites.

---

## Completed in v5.9.0

**Theme:** *Raft Quorum Replication, Live Vulkan Caps & Reductions, Wayland/Camera Probes & Method Inline Cache*  
**Test Suite Size:** 1,587 Automated Tests (`10` new `v590_*` suites)

- **Raft Quorum & State Replication (`src/vm.c`):** `vm_cluster_elect`, `vm_cluster_replicate`, `vm_cluster_log_state`.
- **Live Vulkan Compute Caps & Reductions (`src/gpu.c`):** `gpu_vulkan_caps`, `gpu_reduce_sum`, `gpu_dot`, and `gelu`/`dot` SPIR-V shader kernels.
- **Wayland/AT-SPI, Quartz & Camera Driver Probe (`src/win32_hw.c`):** `win_wayland_caps` and `hw_camera_probe`.
- **Method-Dispatch Inline Cache & Conditional DAP Breakpoints (`src/vm.c`, `src/ai.c`):** `VEG_OP_METHOD_CALL` 8-slot IC (`method_ic_hits`) and DAP `condition`/`hitCount`.
- **Starter Kits 63–65 & Tests:** `--kit=raft-cluster`, `--kit=vulkan-live`, `--kit=wayland-rpa`, VS Code `5.9.0`, and `10` `v590_*` CTest suites (**1,587 / 1,587 passing**).

---

## Completed in v5.8.0

**Theme:** *Sovereign Hybrid RAG, Tool Agents, GPU Attention & Native HPixel Fullstack Runtime*  
**Test Suite Size:** 1,577 Automated Tests (`14` new `v580_*` suites)

- **Hybrid RAG, Structured JSON & Multi-Turn Agents (`src/ai.c`):** `rag_chunk_document`, `rag_hybrid_index`/`search`, `ai_structured_json`, `ai_agent_create`/`step`, and live `/v1/chat/completions` HTTP+SSE server (`ai_chat_serve`, CLI `ai:serve`).
- **GPU AI Tensors (`src/gpu.c`):** `ai_tensor_matmul`, `ai_softmax`, `ai_layer_norm`, and `ai_attention_step`.
- **Native HPixel Support (`src/net.c`):** `hpixel_parse_meta`, `hpixel_emit_rpc_client`, and dedicated SPA + persistent JSON RPC + `/api/ai/stream` SSE server (`hpixel_serve`, CLI `hpixel:serve`).
- **Starter Kits 60–62 & Tests:** `--kit=ai-rag-agent`, `--kit=ai-gpu-serve`, `--kit=hpixel-ai`, VS Code `5.8.0`, and `14` `v580_*` CTest suites (**1,577 / 1,577 passing**).

---

## Completed in v5.7.0

**Theme:** *Distributed Actors, SPIR-V Compute Shaders, Cross-OS Desktop RPA & `Veg-VM` Profiler*  
**Test Suite Size:** 1,563 Automated Tests (`15` new `v570_*` suites)

- **Distributed `Veg-VM` Actor Clustering (`src/vm.c`):** `vm_cluster_start`/`join`/`nodes`/`stop`, `vm_actor_remote_spawn`/`send` over framed TCP with node-down failover, and CLI `vm:cluster`.
- **Vulkan SPIR-V Shader Compiler (`src/gpu.c`):** C99 SPIR-V 1.0 binary emitter & validator (`gpu_shader_compile_spirv`, `gpu_shader_validate`, `gpu_pipeline_create`, `gpu_dispatch_kernel`, CLI `gpu:bench --spirv`).
- **Cross-OS RPA & Camera Stream (`src/win32_hw.c`):** Dynamic `dlopen` X11/XTest (`libX11.so.6`, `libXtst.so.6`) & macOS Quartz (`CGWarpMouseCursorPosition`) parity behind `win_mouse_move`/`click`, `hw_rpa_capabilities`, and `hw_camera_stream_step`.
- **`Veg-VM` Inline Cache, Profiler & DAP Watch/Hot-Reload (`src/vm.c`, `src/ai.c`, `editors/vscode/`):** 8-slot `VEG_OP_PROP_GET` inline cache, `vm_profile_start`/`report` (`vm:profile`), and DAP `setVariable` + `reload` on `.gj` save.
- **Starter Kits 57–59 & Tests:** `--kit=actor-cluster`, `--kit=gpu-spirv`, `--kit=cross-rpa`, VS Code `5.7.0`, and `15` `v570_*` CTest suites (**1,563 / 1,563 passing**).

---

## Completed in v5.6.0

**Theme:** *Veg-VM Actor Supervision & Channels, Live F5 Vidya-DAP Server, Native GPU Compute Runtime & UIA/Unix Hardware Parity*  
**Test Suite Size:** 1,548 Automated Tests (`14` new `v560_*` suites)

- **`Veg-VM` Supervision & Bounded Channels (`src/vm.c`):** `vm_chan_create`/`send`/`recv`/`stats` (`drop_newest`/`drop_oldest`/`block`/`error`), `vm_supervisor_create`/`add_child`/`run` (`one_for_one`/`all_for_one`), and CLI `vm:supervise`.
- **Live F5 `Vidya-DAP` Server (`src/ai.c` & `editors/vscode/`):** `dap_handle_packet`, `dap_server_listen_once`, `gujarati vidya:dap --listen|--stdio`, and VS Code `DebugAdapterDescriptorFactory` + `contributes.debuggers`.
- **Native GPU Compute Runtime (`src/gpu.c`):** Dynamic Vulkan / DirectX 12 Compute / Metal probing + aligned SIMD fallback (`gpu_compute_info`, `gpu_buffer_*`, `gpu_vector_add`, `gpu_matmul`, `gpu_fft_batch`, CLI `gpu:info`, `gpu:bench`).
- **UIA Controls, Camera Snapshot, Hotkeys & POSIX Parity (`src/win32_hw.c`):** `win_uia_find`/`click`/`get_text`, `hw_camera_snapshot`, `win_hotkey_poll`, plus POSIX `termios` `/dev/tty*` & `statvfs` parity.
- **Starter Kits 54–56 & Tests:** `--kit=actor-sup`, `--kit=gpu-compute`, `--kit=win-uia`, VS Code `5.6.0`, and `14` `v560_*` CTest suites (**1,548 / 1,548 passing**).

---

## Completed in v5.5.0

**Theme:** *Veg-VM Parallel Actor Pool, Vidya-DAP Live WebSocket Debugger, Android/WASM ES6 Packaging & Full Windows Hardware/OS Automation*  
**Test Suite Size:** 1,534 Automated Tests (`25` new `v550_*` suites)

- **`Veg-VM` Parallel Actor Pool (`src/vm.c`):** `vm_actor_spawn`, `vm_actor_send`, `vm_actor_run_pool`, `vm_actor_state`, and CLI `vm:actors` using OS worker threads (`CreateThread`/`pthread_create`) with thread-isolated VM instances and mailbox `__msg__` injection.
- **`Vidya-DAP` WebSocket DevTools Debugger (`src/ai.c`):** `dap_session_start`, `dap_step`, `dap_evaluate`, and CLI `vidya:dap` with breakpoints, RFC 6455 handshake keys, expression evaluation, and WebSocket `stopped` event frames.
- **Android NDK + `Veg-WASM` ES6 Packaging (`src/builtins_legacy.c`, `src/vm.c`):** `android_package_project` / CLI `android:package` (7-file Gradle KTS + CMake + `gujarati_jni.c` + `MainActivity.kt`) and `wasm_package_app` / CLI `wasm:package` (4-file `app.wasm` + ES6 `loader.mjs` + `index.html` + `package.json`).
- **Windows Input RPA, Universal Win32 FFI & Direct Physical Hardware (`src/win32_hw.c`):** Mouse/keyboard `SendInput` + clipboard + `EnumWindows` automation (`win_mouse_*`, `win_key_*`, `win_type_text`, `win_window_*`, `win_clipboard_*`, `win_idle_ms`), 8-arg typed Win32 C-ABI FFI + buffers (`ffi_win32_call`, `ffi_buf_*`), Registry/processes/services/power/COM SAPI TTS (`win_reg_*`, `win_process_*`, `win_service_status`, `win_shell_exec`, `win_power_action`, `win_tts_speak`), and Serial/COM + USB/HID + XInput Gamepad + DXGI GPU + Monitors + WinMM Audio + Disks + Printers + Bluetooth + Cameras (`hw_scan_all`, `hw_serial_*`, `hw_usb_list`, `hw_hid_*`, `hw_gamepad_*`, `hw_gpu_list`, `hw_monitors`, `hw_audio_devices`, `hw_disks_list`, `hw_printers_list`, `hw_print_raw`, `hw_bluetooth_scan`, `hw_camera_list`, CLI `hw:scan`, `win:rpa`).
- **Starter Kits 48–53 & Tests:** `--kit=actor-pool`, `--kit=vidya-dap`, `--kit=mobile-wasm`, `--kit=win-rpa`, `--kit=hw-serial`, `--kit=win-ffi`, VS Code `5.5.0`, and `25` `v550_*` CTest suites (**1,534 / 1,534 passing**).

---

## Completed in v5.4.0

**Theme:** *Satya-GGUF v4, S.A.R.T.H.I. v2 & HPApiClient v2*  
**Test Suite Size:** 1,509 Automated Tests (`16` new `v540_*` suites)

- **`Satya-GGUF v4` (`src/ai.c`):** `gguf_write_model`, `gguf_load_model` (GGUF v2/v3 metadata, `tokenizer.ggml.tokens` BPE vocab, `F32`/`F16`/`Q8_0`/`Q4_0` tensor loading), `gguf_kv_infer` (KV-cache causal attention), and `llm_serve_sse_step` / CLI `llm:sse`.
- **`S.A.R.T.H.I. v2` Voice + Vision (`src/ai.c`):** `sarthi_mic_capture` (Win32 `winmm.dll` / headless PCM + RMS/ZCR VAD + WAV output), `sarthi_vision_analyze` (Win32 GDI desktop capture + edge/UI region detection), and `sarthi_agent_loop` / CLI `sarthi:agent`.
- **`HPApiClient v2` (`src/net.c`):** `api_generate_tests` (OpenAPI 3.x CI collection builder), `api_live_suite` (WebSocket / gRPC / GraphQL suite runner + CLI `api:test`), and `api_sync_encrypt` (`Vajra-HTTPS` `X25519+ML-KEM-768` encrypted workspace sync + CLI `api:sync`).
- **Starter Kits 45–47 & Tests:** `--kit=gguf-chat`, `--kit=sarthi-agent`, `--kit=hpapi-v2`, VS Code `5.4.0`, and `16` `v540_*` CTest suites (**1,509 / 1,509 passing**).

---

## Completed in v5.3.0

**Theme:** *Veg-VM v5 Full Coverage, Vidya-IDE v2 & Upgraded `--aot` Native Stdlib Compiler*  
**Test Suite Size:** 1,493 Automated Tests (`14` new `v530_*` suites)

- **`Veg-VM v5` Full Coverage & Default Fast Path:** Bytecode compilation & execution for lists, dicts, classes/constructors/methods, `for` loops, and lexical closures (`VEG_OP_NULL`..`VEG_OP_CALL_N` in [src/gj_internal.h](file:///D:/gujaratilang/src/gj_internal.h) & [src/vm.c](file:///D:/gujaratilang/src/vm.c)), `.gjbc` v5 persistence & disassembly, `vm_run`/`vm_status`, and default VM fast path (`--vm` / `--no-vm`).
- **`Vidya-IDE v2` (`Vidya-LSP`):** Upgraded `gujarati vidya:lsp --stdio` (`Content-Length` JSON-RPC 2.0 / LSP 3.17 framing, open-document tracking, real syntax diagnostics, completion, signature help, go-to-definition, document symbols), `lsp_signature_help` / `lsp_goto_definition`, and [editors/vscode/extension.js](file:///D:/gujaratilang/editors/vscode/extension.js).
- **Upgraded `--aot` Native Stdlib Compiler:** `gujarati --aot <file.gj> -o <out.exe> [--emit-c out.c]` plus `aot_transpile_c` / `aot_compile_native` emitting standalone C99 code & executables embedding `canvas`, `physics`, `http`, and `pq_https` stdlibs.
- **Starter Kits 43–44, `README.md` Overhaul & Tests:** `--kit=vm-oop`, `--kit=aot-native`, Markdown control-byte cleanup, and `14` `v530_*` CTest suites (**1,493 / 1,493 passing**).

---

## Completed in v5.2.0

**Theme:** *Khel-Net, Veg-WASM & Modular C99 Core* — Modular 9-File C99 Architecture, Real RFC 6455 WebSockets (`Tarang-WS v2`), Underbash 3D Online Co-op & Persistent Backend, `.gj` -> `.wasm` Game Compiler, `Veg-VM v4` Native Built-in Dispatch, X11/macOS Window & Audio Parity, Textured `Khel-3D` Quads & `Khel-AI` A* Pathfinding  
**Scope:** 7-Phase Release | **Test Suite Size:** 1,479 Automated Tests (`33` new `v520_*` suites)

- **Phase 1 — Modular C99 Refactor:** Split monolithic `src/main.c` into [src/gj_internal.h](file:///D:/gujaratilang/src/gj_internal.h) + 9 clean compilation units (`src/lexer.c`, `src/parser.c`, `src/vm.c`, `src/game.c`, `src/net.c`, `src/ai.c`, `src/underbash.c`, `src/builtins_legacy.c`, `src/main.c`) wired in [CMakeLists.txt](file:///D:/gujaratilang/CMakeLists.txt).
- **Phase 2 — `Tarang-WS v2` (Real RFC 6455 WebSockets):** SHA-1 + `258EAFA5-E914-47DA-95CA-C5AB0DC85B11` + Base64 handshake, masked/unmasked RFC 6455 frames, loopback server/client (`ws_accept_key`, `ws_frame_encode`, `ws_frame_decode`, `ws_serve`, `ws_accept`, `ws_connect`, `ws_send`, `ws_recv`, `ws_close` with `tarang_ws2_*` / `તરંગ_ડબલ્યુએસ૨_*`).
- **Phase 3 — Underbash 3D Online Co-op & Persistent Backend:** Multi-route HTTP + `/ws/coop` WebSocket server (`ub_serve_multi`, `ub_server_stop`, `ub_backend_dispatch`, CLI `gujarati underbash:serve`) with optional JSON disk persistence (`/api/health`, `/api/auth/register`, `/api/auth/login`, `/api/progress/save`, `/api/progress/load`, `/api/leaderboard`, `/levels.json`, `/ws/coop` `P1 Aria` / `P2 Kael` sync) plus interactive studio exporter (`ub_studio_export`, `gujarati underbash:studio`).
- **Phase 4 — `Veg-WASM` (`.gj` -> `.wasm` Game Compiler):** Emits standalone WebAssembly 1.0 binaries (`\0asm` v1) importing canvas/input/SFX hooks and bundles playable HTML5 `<canvas>` + WebAudio runners (`wasm_compile_game`, `wasm_game_bundle`, CLI `gujarati wasm:game`).
- **Phase 5 — `Veg-VM v4` Native Built-in Dispatch (`OP_CALL_BUILTIN`):** Direct VM bytecode opcode dispatch for hot game/math/physics/canvas built-ins (`abs`, `sqrt`, `sin`, `cos`, `min`, `max`, `clamp`, `floor`, `ceil`, `pow`, `time_delta`, `input_key_down`, `aabb_overlap`, `canvas_clear`, `canvas_fill_rect`, `print_num`) with `builtins_dispatched` counter & disassembler support.
- **Phase 6 — Linux X11 / macOS Window & Audio Parity + `Khel-AI` + Textured Quads:** Dynamic `dlopen("libX11.so.6")` window backend & non-blocking `aplay`/`afplay` SFX parity (`game_platform_info`), pure-C99 A* grid pathfinding (`pathfind_astar` / `khel_ai_path_shodh` / `ખેલ_એઆઈ_પથ_શોધ`), and perspective-correct UV textured quads (`khel3d_add_quad`, `khel3d_set_texture`).
- **Phase 7 — Starter Kits 41–42, Docs, VS Code & Tests:** `--kit=ws-coop`, `--kit=wasm-game`, `33` `v520_*` CTest suites (**1,479 total**), updated docs, VS Code `5.2.0`, and `RELEASE_NOTES.md`.

---

## Completed in v5.1.0

**Theme:** *Khel-Jivant & Underbash-Setu* — Playable 2D/3D Game Engine, Real `Gati v2` Physics & `Niyantran v2` ECS, `Dhwani-SFX`, `Khel-Web` HTML5 Game Bundler, `Khel-3D` Software Rasterizer & Dedicated Underbash 3D Runtime Bridge  
**Scope:** 7-Phase Game Development Release | **Test Suite Size:** 1,446 Automated Tests (`44` new `v510_*` suites)

- **Phase 1 — `Khel-Window` (Real Window, Input & 60 FPS Loop):** Win32 `CreateWindowExA` + `StretchDIBits` RGBA frame presentation (`GjCanvas`) + headless CI fallback via `game_window_open`, `game_window_present`, `game_poll_events`, `game_window_close`, `input_key_down`, `input_key_pressed`, `input_inject_key`, `input_mouse_state`, `time_delta`, `time_sleep_ms`.
- **Phase 2 — `Khel-2D` (Sprites, Tilemaps, Camera, Text & Particles):** `canvas_clear`, `sprite_create` (pixel-art grids & hex), `sprite_load_bmp`, alpha-blended `canvas_blit` (`flip_x`, `flip_y`, `scale`, `camera`), `tilemap_create`/`tilemap_draw`, `camera_create`/`camera_follow`/`camera_shake`, `particle_emit`/`particle_step`, and 5x7 bitmap font rendering in `canvas_draw_text`.
- **Phase 3 — `Gati v2` & `Niyantran v2` (Real Stateful Physics & ECS):** Symplectic Euler 2D physics (`physics_world`, `physics_body` with `"dynamic"`, `"static"`, and `"platform"` one-way bump-from-below decks, `physics_step`, `physics_body_get`, `physics_body_set`, `physics_collide`, real `gati_collide_aabb`) and real entity-component tables (`ecs_create`, `ecs_spawn`, `ecs_get`, `ecs_set`, `ecs_find`, `ecs_destroy`).
- **Phase 4 — `Dhwani-SFX` & `Khel-Web` (Game Audio & HTML5 Bundler):** Procedural chiptune/PCM WAV presets & Win32 async playback (`sfx_play`, `sfx_mix_wav`) plus playable HTML5 `<canvas>` + WebAudio + touch D-pad bundler (`game_bundle_html`, CLI `game:bundle` & `web:bundle --game`).
- **Phase 5 — `Khel-3D` Software Rasterizer & `Chalachitra` Sprite-Sheet Bridge:** Perspective Z-buffered flat-shaded/wireframe triangle rasterizer (`khel3d_add_mesh`, `khel3d_render_canvas`) and Blender turntable sprite-sheet script generator (`blender_export_spritesheet`).
- **Phase 6 — Game Starter Kits 36–40, Docs & VS Code:** `--kit=game-2d`, `--kit=game-rpg`, `--kit=game-3d`, `--kit=game-multi`, `--kit=underbash`, [docs/GAME_DEV.md](file:///D:/gujaratilang/docs/GAME_DEV.md), and VS Code `5.1.0` grammar/snippets.
- **Phase 7 — `Underbash-Setu` (Underbash 3D Engine & Live Runtime Bridge for <https://underbash.hp-square.com/>):** `ub_arena_create`, `ub_export_levels_js` (`960x580` `levels.js` exporter), `ub_daily_seed`, `ub_replay_verify` (Vault `[MODIFIED]` tag + anti-cheat ceiling + `Vajra` HMAC-SHA256 signature), `ub_serve_once` & CLI `gujarati underbash:serve`, and `ub_coop_sync` (`P1 Aria` + `P2 Kael` room-code frame sync).

---

## Planned Next Release (`v6.0.0`)

Future `v6.0.0` flagship focus: zero-copy GGUF + HPixel AI workspace SDK, full live Vulkan command buffer submission over SPIR-V pipelines, and `--aot` closure + class native codegen.

---

## Completed in v5.0.0

**Theme:** *Vajra-HTTPS, GJX, Bhasha-Live, Veg-VM v3 & Chalachitra v2* — Post-Quantum End-to-End Encrypted HTTP & Live TLS 1.3 Wire Auditor, `gjx` (`npx`-style Runner), `gjfmt`/`gjtest`/`web:bundle`, Function-Capable `--vm` & `.gjbc`, Audio-Synced 3D Studio & Full `.gguf` Token Generation  
**Scope:** 100-Point Sovereign Flagship Milestone (6 Phases) | **Test Suite Size:** 1,402 Automated Tests (`110` new `v500_*` suites)

- **Phase 1 — `Vajra-HTTPS` (વજ્ર-એચટીટીપીએસ, 22 pts):** Post-quantum end-to-end encrypted HTTP envelopes (`X25519+ML-KEM-768` / `ML-KEM-1024` + `ML-DSA-65` + HMAC-authenticated `SHA256-CTR` AEAD via `pq_https_handshake`, `pq_https_seal`, `pq_https_open`, `pq_https_verify`), live TLS 1.3 + `X25519MLKEM768` wire auditor (`pq_audit_url`, `gujarati pq:audit`), and PQ loopback proxy/middleware (`pq_https_serve_once`, `gujarati pq:proxy`).
- **Phase 2 — `gjx` & `Kosh v2` (જીજેએક્સ અને કોષ ૨, 18 pts):** `gjx` / `gujarati x <pkg|url|script>` instant runner (`gjx_exec`, `.gjx_cache/`), `gujarati.json` `"scripts"`/`"bin"` (`gujarati run`, `kosh_run_script`), cache listing (`kosh_cache_list`), and upgraded `pkg:add`/`kosh_add_dependency` with remote HTTP/HTTPS fetch, manifest dependency updates & `gujarati.lock` SHA-256 verification.
- **Phase 3 — `gjfmt`, `gjtest` & `web:bundle` (ભાષા-લાઇવ, 18 pts):** Built-in trilingual formatter (`gj_format_code`, `gujarati fmt`), native unit test runner (`gj_test_run`, `gujarati test`, `assert`), and single-file interactive HTML5 web bundler (`web_bundle_html`, `gujarati web:bundle <app.gj> -o app.html`).
- **Phase 4 — `Veg-VM v3` (વેગ-વીએમ ૩, 14 pts):** User-defined function compilation & calls (`VEG_OP_CALL`, `VEG_OP_RET`), bytecode disassembler (`vm_disasm`, `gujarati vm:disasm`), and direct `.gjbc` execution (`gujarati app.gjbc`).
- **Phase 5 — `Chalachitra v2` (ચલચિત્ર ૨, 16 pts):** `blender_add_text3d`, `blender_camera_orbit`, `blender_set_engine` (`BLENDER_EEVEE_NEXT` / `CYCLES`), `blender_audio_sync`, and automatic `Blender Foundation\blender.exe` / `/Applications/Blender.app` discovery.
- **Phase 6 — `Satya-GGUF v3`, Starter Kits 32–35 & Release (12 pts):** Multi-token autoregressive `.gguf` generation (`gguf_generate_tokens`), kits (`pq-api`, `gjx-cli`, `blender-logo`, `web-bundle`), 110 `v500_*` CTest suites (**1,402 total**), VS Code `5.0.0` (`.vsix`), docs, and website updates.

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

## Completed in v4.8.0 (Archived Plan Summary)

- **Phase 1 (`Veg-VM`):** Stack bytecode compiler & VM (`vm_compile`, `vm_exec`, `vm_benchmark`), `compile:bc`, `vm:bench`.
- **Phase 2 (`Jivant-Sarthi`):** Real OS host telemetry (`sys_live_telemetry`), 44.1 kHz PCM synthesis (`audio_live_tone`), HTML5 Web HUD (`sarthi_hud_serve_step`), `sarthi:hud`.
- **Phase 3 (`Satya-GGUF`):** Little-endian GGUF v3 writer/parser (`gguf_write_synthetic`, `gguf_parse_binary`), real forward pass (`gguf_run_forward`), `gguf:run`.
- **Phase 4 (`Vidya-IDE`):** `lsp_extract_symbols`, expanded JSON-RPC `vidya:lsp`, zero-dependency VS Code host [editors/vscode/extension.js](file:///D:/gujaratilang/editors/vscode/extension.js).
- **Phase 5 (`Kits, Tests, Docs & Website`):** `--kit=sarthi-hud`, `--kit=vm-bench`, `--kit=hpapi`/`--kit=apiclient`, 70 `v480_*` CTest suites (1,220 total), [docs/VEGA_DOOT_HPAPICLIENT.md](file:///D:/gujaratilang/docs/VEGA_DOOT_HPAPICLIENT.md), VS Code `4.8.0`, and deployed Paper/Editorial + Bento UI + OLED HUD website.
- **Phase 6 (`Vega-Doot` for `HPApiClient`):** 13 trilingual built-ins (`api_pool_create` through `api_response_diff`) + `api:bridge`, `api:bench`, `api:mock`.

---

## Completed in v4.9.0 (Archived Plan Summary)

**Theme:** *Jivant-Net, Veg-VM v2, Satya-Core & Chalachitra* — Live Socket Relays for HPApiClient & S.A.R.T.H.I. HUD, Full Control-Flow Bytecode VM, Real Disk Q4_0/Q8_0 GGUF Inference, Native Audio/Screen I/O & Code-to-Blender 3D Animation Studio  
**Scope:** 65-Point Mega-Milestone (Phases 1–5: 50 pts + Phase 6: 15 pts) | **Verified Test Count:** 1,292 / 1,292 Automated Tests (100% Pass Rate)

- **Phase 1 (`Jivant-Net`):** `api_run_collection`, `http_live_serve_once`, outbound TCP socket execution in `api_request_exec`, and CLI `gujarati api:run <collection.json>`.
- **Phase 2 (`Veg-VM v2`):** `OP_JMP`, `OP_JMP_IF_FALSE`, `OP_CALL`, `OP_RET`, string ops, loops, `.gjbc` binary persistence (`vm_save_bc`, `vm_load_bc`), and `gujarati --vm <file.gj>`.
- **Phase 3 (`Satya-GGUF v2`):** GGUF v3 metadata/tensor inspection (`gguf_read_metadata`) and `Q4_0`/`Q8_0` disk-backed forward layers in `gguf_run_forward`.
- **Phase 4 (`Jivant-Audio & Screen`):** Host PCM audio playback (`audio_play_pcm` via `winmm` / `aplay` / `afplay`) and offline BMP screen capture (`vision_capture_screen`).
- **Phase 5 (`Starter Kits 29–31 & Release`):** `kit:api-ci`, `kit:sarthi-voice`, `kit:blender` (`kit:chalachitra`), 72 `v490_*` CTest suites (**1,292 total**), VS Code `4.9.0`, docs, and website updates.
- **Phase 6 (`Chalachitra` — Code-to-Blender 3D Studio):** 7 trilingual built-ins (`blender_scene_create`/`chalachitra_drashya_banavo`, `blender_add_object`/`chalachitra_vastu_umero`, `blender_animate_keyframe`/`chalachitra_gati_bindu`, `blender_animate_preset`/`chalachitra_gati_nuskho`, `blender_camera_track`/`chalachitra_camera_set`, `blender_prompt_to_scene`/`chalachitra_vakya_drashya`, `blender_export_script`/`chalachitra_script_nikas`), CLI `blender:check` & `blender:render`, and [docs/CHALACHITRA_BLENDER.md](file:///D:/gujaratilang/docs/CHALACHITRA_BLENDER.md).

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
The current `v5.1.0` test suite has **1,446 test cases** (`1,434` unit/feature + `12` example tests).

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
