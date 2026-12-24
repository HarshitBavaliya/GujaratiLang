# GujaratiLang Visual Studio Code Extension

Official syntax highlighting, rich autocomplete snippets, live F5 DAP debugging, and language tooling for GujaratiLang source files (`.gj`, `.gjc`) in Visual Studio Code, updated for **GujaratiLang v5.9.0: Raft State Replication, Live Vulkan Caps, Wayland/Camera Probes & Sovereign Hybrid AI + HPixel Runtime**

Highlights Gujarati Unicode keywords, lowercase Romanized Gujarati keywords, and English keywords, comments, strings, numbers, operators, and 3,000+ standard library functions. Includes 271+ starter snippets covering distributed actor clustering, SPIR-V compute shaders, cross-OS Win32/X11/Quartz RPA, OTP supervision trees, GGUF v3 KV-cache inference, and all computational domains.

## Features

- 🌈 **Complete Trilingual Parity**: Highlights all language constructs in native Gujarati (`જો`, `નહિતર`, `છાપો`, `કાર્ય`), Romanized Gujarati (`jo`, `nahi_to`, `chhapo`, `kary`), and English (`if`, `else`, `print`, `fn`).
- ⚡ **3,000+ Standard Library Built-ins**: Full syntax recognition for:
  - **Distributed Actors, SPIR-V Shaders, Cross-OS RPA & VM Profiler (v5.7.0)**: Framed TCP actor clusters with automatic node failover (`vm_cluster_*`, `vm_actor_remote_*`), C99 SPIR-V 1.0 shader compiler & workgroup pipeline (`gpu_shader_compile_spirv`, `gpu_shader_validate`, `gpu_pipeline_create`, `gpu_dispatch_kernel`), Win32/Linux XTest/macOS Quartz RPA capabilities & camera frame streaming (`hw_rpa_capabilities`, `hw_camera_stream_step`), `Veg-VM` inline property cache & flame profiler (`vm_profile_start`, `vm_profile_report`), and DAP `setVariable` + save-to-reload hooks.
  - **Supervision, Live F5 DAP, GPU Compute & UIA (v5.6.0)**: Bounded channels & OTP supervisors (`vm_chan_*`, `vm_supervisor_*`), real VS Code F5 debugger adapter (`dap_handle_packet`, `dap_server_listen_once`, `contributes.debuggers`), Vulkan/DX12/Metal GPU compute (`gpu_compute_info`, `gpu_buffer_*`, `gpu_vector_add`, `gpu_matmul`, `gpu_fft_batch`), UI automation & camera snapshot (`win_uia_*`, `hw_camera_snapshot`, `win_hotkey_poll`), plus POSIX `/dev/tty*`/`statvfs` parity.
  - **Veg-VM Actor Pool, Vidya-DAP, Packaging & Windows Hardware/OS Automation (v5.5.0)**: `Veg-VM v5.5` multi-threaded actors (`vm_actor_spawn`, `vm_actor_send`, `vm_actor_run_pool`, `vm_actor_state`), `Vidya-DAP` WebSocket DevTools debugger (`dap_session_start`, `dap_step`, `dap_evaluate`), `Android NDK + Veg-WASM ES6` packaging (`android_package_project`, `wasm_package_app`), Windows cursor/keyboard/clipboard/window RPA (`win_mouse_move`, `win_mouse_click`, `win_key_combo`, `win_type_text`, `win_window_list`, `win_clipboard_get`/`set`), universal 8-arg C-ABI Win32 FFI + Registry/Services/Power/SAPI (`ffi_win32_call`, `ffi_buf_*`, `win_reg_*`, `win_process_list`, `win_tts_speak`), and physical hardware I/O (`hw_scan_all`, `hw_serial_*`, `hw_usb_list`, `hw_hid_*`, `hw_gamepad_*`, `hw_gpu_list`, `hw_monitors`, `hw_audio_devices`, `hw_disks_list`, `hw_printers_list`, `hw_bluetooth_scan`, `hw_camera_list`).
  - **Satya-GGUF v4, S.A.R.T.H.I. v2 & HPApiClient v2 (v5.4.0)**: `Satya-GGUF v4` (`gguf_write_model`, `gguf_load_model`, `gguf_kv_infer`, `llm_serve_sse_step`), `S.A.R.T.H.I. v2` (`sarthi_mic_capture`, `sarthi_vision_analyze`, `sarthi_agent_loop`), and `HPApiClient v2` (`api_generate_tests`, `api_live_suite`, `api_sync_encrypt`).
  - **Veg-VM v5, Vidya-IDE v2 & `--aot` Native Stdlib (v5.3.0)**: `Veg-VM v5` full bytecode coverage (lists, dicts, classes, closures, `--vm` default fast path, `vm_run`, `vm_status`), `Vidya-IDE v2` live autocomplete, signature help (`lsp_signature_help`), go-to-definition (`lsp_goto_definition`), and real-time diagnostics in `extension.js`, plus upgraded `--aot` C99 stdlib transpiler (`aot_transpile_c`, `aot_compile_native`) for `canvas`, `physics`, `http`, and `pq_https`.
  - **Khel-Net, Veg-WASM & Modular C99 Core (v5.2.0)**: `Tarang-WS v2` RFC 6455 WebSockets (`ws_accept_key`, `ws_frame_encode`, `ws_frame_decode`, `ws_serve`, `ws_accept`, `ws_connect`, `ws_send`, `ws_recv`, `ws_close`), Underbash 3D Online Co-op & Studio (`ub_serve_multi`, `ub_server_stop`, `ub_backend_dispatch`, `ub_studio_export`), `Veg-WASM` `.gj` -> `.wasm` compiler (`wasm_compile_game`, `wasm_game_bundle`), `Veg-VM v4` native `OP_CALL_BUILTIN` dispatch, Linux X11/macOS window & audio parity (`game_platform_info`), textured Khel-3D quads (`khel3d_add_quad`, `khel3d_set_texture`), and `Khel-AI` A* pathfinding (`pathfind_astar`).
  - **Khel-Jivant Game Engine & Underbash-Setu (v5.1.0)**: Real Win32/Headless game window & input loop (`game_window_open`, `game_window_present`, `input_key_down`), Khel-2D sprites/tilemaps/camera/particles (`sprite_create`, `canvas_blit`, `tilemap_create`, `particle_emit`), Gati v2 physics & Niyantran v2 ECS (`physics_world`, `physics_step`, `ecs_create`, `ecs_spawn`), Dhwani-SFX & Khel-Web (`sfx_play`, `sfx_mix_wav`, `game_bundle_html`), Khel-3D software rasterizer (`khel3d_render_canvas`), and Underbash-Setu (`ub_arena_create`, `ub_export_levels_js`, `ub_replay_verify`, `ub_serve_once`, `ub_coop_sync`).
  - **Vajra-HTTPS & Sovereign Ecosystem (v5.0.0)**: Post-Quantum X25519+ML-KEM TLS 1.3 auditor & zero-trust proxy (`pq_https_handshake`, `pq_https_seal`, `pq_https_open`, `pq_https_verify`, `pq_audit_url`, `pq_https_serve_once`), `gjx` & Kosh v2 (`gjx_exec`, `kosh_run_script`, `kosh_add_dependency`, `kosh_cache_list`), developer tooling (`gj_format_code`, `gj_test_run`, `web_bundle_html`), Veg-VM v3 calls & disassembler (`vm_disasm`), Chalachitra v2 3D text/orbit/engine/audio (`blender_add_text3d`, `blender_camera_orbit`, `blender_set_engine`, `blender_audio_sync`), and Satya-GGUF v3 token generation (`gguf_generate_tokens`).
  - **Jivant-Net, Veg-VM v2, Satya-Core & Chalachitra 3D (v4.9.0)**: Live TCP relays & Collection CI runner (`api_run_collection`, `http_live_serve_once`), Veg-VM control flow & `.gjbc` persistence (`vm_save_bc`, `vm_load_bc`), GGUF metadata & Q4_0/Q8_0 inference (`gguf_read_metadata`), WAV audio + BMP24 screen hooks (`audio_play_pcm`, `vision_capture_screen`), and Zero-UI Code-to-Blender 3D animation studio (`blender_prompt_to_scene`, `blender_export_script`).
  - **Veg, Jivant-Sarthi, Satya-GGUF & Vega-Doot (v4.8.0)**: `Veg-VM` bytecode engine, `Jivant-Sarthi` live host telemetry/audio/Web HUD, `Satya-GGUF` binary `.gguf` forward pass, `Vidya-IDE` live extension host (`extension.js`), and `Vega-Doot` acceleration/benchmark/mock engine for `hpapiclient.hp-square.com`.
  - **Kosh, Doot, Vidya & S.A.R.T.H.I. (v4.7.0)**: Vidya-LSP diagnostics/hover/completion, Kosh SemVer & SHA-256 package manager, Sukshma-Talim on-device LoRA & Q8 KV-cache, Doot-Setu SSE streaming & tool-calling agents, and S.A.R.T.H.I. sovereign J.A.R.V.I.S.-class personal OS assistant.
  - **Bhasha & Smriti (v4.6.0)**: Local LLM transformer decoder (RMSNorm, RoPE, causal attention, SwiGLU), GGUF v3 Q4_0/Q8_0 inference, BPE tokenizer, and HNSW vector RAG.
  - **Yantra-Bodh, Gyaan & Rachana (v4.5.0)**: Symbolic computer algebra (CAS), RDF semantic knowledge graphs, first-order theorem prover & DPLL SAT solver, Apache Arrow columnar SIMD memory & IPC streams, and from-scratch Web, Desktop, and Android application templates.
  - **Chitra & Dhvani (v4.4.0)**: Radix-2 Cooley-Tukey FFT, 2D Gaussian blur, Canny edge detection, Harris corners, FM sound synthesis, RIFF/WAVE PCM audio, and 13-coefficient MFCC speech recognition.
  - **Samudra & Hava (v4.3.0)**: Numerical weather prediction, Coriolis frequency, tidal harmonics, seismic geophysics, and Earth climate models.
  - **Parmanu & Shakti (v4.2.0)**: Quantum circuit simulation ($H$, $CNOT$, Bell states), 64-byte aligned SIMD kernels, smart renewable microgrids, and Lattice Boltzmann CFD.
  - **Brahmand & Antariksh (v4.1.0)**: Autodiff tensor engine, SGP4 orbital mechanics, real-time EDF scheduler, and Paillier homomorphic encryption.
  - **Grand Unification (v4.0.0)**: Self-hosting AST inspection, pure C99 WebAssembly compiler, NIST ML-KEM/ML-DSA post-quantum cryptography, and autonomous agent swarms.
  - **Decentralized & Robotics (v3.8-v3.9)**: DTN Delay-Tolerant bundles, LoRaWAN mesh routing, IPFS UnixFS, W3C DID/VC, ROS 2 robotics nodes, SLAM LiDAR navigation, and drone MAVLink telemetry.
  - **Formal Verification & FinTech (v3.6-v3.7)**: Shuddhi borrow checker, Satya SMT solver, Praman Design-by-Contract, double-entry GAAP ledger, Indian GST engine, and OrderBook matching.
  - **Mathematics & Security (v3.0-v3.5)**: Arbitrary precision BigNum arithmetic, 2D game canvas graphics, WinSock TCP/UDP, TLS ACME, Argon2id, and AI LLM prompt/chat integration.
- 💡 **250+ Intelligent Autocomplete Snippets**: Rapid scaffolding for scripts, algorithms, data analysis, neural nets, quantum circuits, and physics simulations.
- 🗂️ **Brace-Aware Folding & Indentation**: Full brace-matching, automatic bracket closing, and comment toggling.

## Install from the Visual Studio Marketplace

Search for **GujaratiLang** in the Extensions view, or install it directly from the
[Visual Studio Marketplace](https://marketplace.visualstudio.com/items?itemName=harshitbavaliya.gujarati):

```powershell
code --install-extension HarshitBavaliya.gujarati
```

## Install a Local Build

To try the extension locally, package it from this directory with:

```powershell
npx @vscode/vsce package --no-git-tag-version
code --install-extension .\gujarati-5.3.0.vsix
```

## Extension Release Workflow

1. Increment `"version"` in [`package.json`](package.json).
2. Add a new release section with changes in [`CHANGELOG.md`](CHANGELOG.md).
3. Package and verify locally:
   ```powershell
   npx @vscode/vsce package --no-git-tag-version
   ```
4. Publish to Visual Studio Marketplace:
   ```powershell
   npx @vscode/vsce publish
   ```
