## [5.9.0] - 2026-12-24

### Major Release — Synchronized with GujaratiLang v5.9.0 (Raft State Replication, Live Vulkan Caps, Wayland/Camera Probes & Method Inline Cache)

- **Raft Quorum & State Replication**: Added highlighting and hover docs for `vm_cluster_elect`, `vm_cluster_replicate`, and `vm_cluster_log_state`.
- **Vulkan Compute Caps, GELU & Reductions**: Added `gpu_vulkan_caps`, `gpu_reduce_sum`, and `gpu_dot`.
- **Wayland/AT-SPI & Camera Probes**: Added `win_wayland_caps` and `hw_camera_probe`, plus DAP conditional breakpoints (`hitCount`).

## [5.8.0] - 2026-12-24

### Major Release — Synchronized with GujaratiLang v5.8.0 (Hybrid RAG, Multi-Turn AI Agents, GPU Attention & Native HPixel Runtime)

- **Modern Sovereign AI Pipeline**: Added highlighting, hover docs, and definitions for `rag_chunk_document`, `rag_hybrid_index`, `rag_hybrid_search`, `ai_structured_json`, `ai_agent_create`, `ai_agent_step`, and `ai_chat_serve` (`/v1/chat/completions` + SSE).
- **GPU AI Tensors**: Added `ai_tensor_matmul`, `ai_softmax`, `ai_layer_norm`, and `ai_attention_step`.
- **Native HPixel Support**: Added `hpixel_parse_meta`, `hpixel_emit_rpc_client`, and `hpixel_serve` (SPA + persistent RPC + `/api/ai/stream` SSE).

## [5.7.0] - 2026-12-24

### Major Release — Synchronized with GujaratiLang v5.7.0 (Distributed Actors, SPIR-V Compute Shaders, Cross-OS RPA & Veg-VM Profiler)

- **Distributed Veg-VM Actor Clustering**: Added syntax highlighting, hover docs, and snippets for `vm_cluster_start`, `vm_cluster_join`, `vm_cluster_nodes`, `vm_actor_remote_spawn`, `vm_actor_remote_send`, and `vm_cluster_stop`.
- **Vulkan SPIR-V Shader Compiler & Compute Pipeline**: Added highlighting, hover docs, and snippets for `gpu_shader_compile_spirv`, `gpu_shader_validate`, `gpu_pipeline_create`, and `gpu_dispatch_kernel`.
- **Cross-OS RPA & Camera Stream**: Added `hw_rpa_capabilities` and `hw_camera_stream_step`.
- **Veg-VM Profiler & DAP Hot-Reload**: Added `vm_profile_start`, `vm_profile_report`, and automatic `reload` notification on `.gj` file save during an active `gujarati` F5 debug session.

## [5.6.0] - 2026-12-23

### Major Release — Synchronized with GujaratiLang v5.6.0 (Supervision/Channels, Live F5 Vidya-DAP, GPU Compute & UIA/Unix Hardware Parity)

- **VS Code Live F5 Debugger (`DebugAdapterDescriptorFactory`)**: Registered `gujarati` debugger launching `gujarati vidya:dap --stdio` directly from VS Code **F5**, plus `dap_handle_packet` / `dap_server_listen_once` highlighting & hover docs.
- **Veg-VM Supervision & Channels**: Added highlighting, completions, and snippets for `vm_chan_create`, `vm_chan_send`, `vm_chan_recv`, `vm_chan_stats`, `vm_supervisor_create`, `vm_supervisor_add_child`, and `vm_supervisor_run`.
- **Native GPU Compute Shader Runtime**: Added highlighting, completions, and snippets for `gpu_compute_info`, `gpu_buffer_create`/`write`/`read`, `gpu_vector_add`, `gpu_matmul`, and `gpu_fft_batch`.
- **UI Automation, Camera Snapshot & Hotkeys**: Added `win_uia_find`, `win_uia_click`, `win_uia_get_text`, `hw_camera_snapshot`, and `win_hotkey_poll`.

## [5.5.0] - 2026-12-22

### Major Release — Synchronized with GujaratiLang v5.5.0 (Veg-VM Actor Pool, Vidya-DAP, Android/WASM Packaging & Full Windows Hardware/OS Automation)

- **Veg-VM Parallel Actor Pool**: Added highlighting, completions, signature help, and snippets for `vm_actor_spawn`, `vm_actor_send`, `vm_actor_run_pool`, and `vm_actor_state` (with trilingual `veg_actor_*` and `વેગ_એક્ટર_*` aliases).
- **Vidya-DAP Live WebSocket Debugger**: Added highlighting, completions, signature help, and snippets for `dap_session_start`, `dap_step`, and `dap_evaluate` (`vidya_dap_*` / `વિદ્યા_ડેપ_*`).
- **Android NDK + Veg-WASM ES6 Packaging**: Added highlighting, completions, signature help, and snippets for `android_package_project` (`android_project_bandho` / `એન્ડ્રોઇડ_પ્રોજેક્ટ_બાંધો`) and `wasm_package_app` (`veg_wasm_app_package` / `વેગ_વોસમ_એપ_પેકેજ`).
- **Windows Input RPA, Universal Win32 FFI & Physical Hardware (`win32_hw.c`)**: Added full highlighting, hover docs, and snippets for mouse/keyboard/window/clipboard RPA (`win_mouse_*`, `win_key_*`, `win_type_text`, `win_window_*`, `win_clipboard_*`), 8-arg typed Win32 FFI & Registry/Services/Power/SAPI (`ffi_win32_call`, `ffi_buf_*`, `win_reg_*`, `win_process_*`, `win_tts_speak`), and hardware I/O (`hw_scan_all`, `hw_serial_*`, `hw_usb_list`, `hw_hid_*`, `hw_gamepad_*`, `hw_gpu_list`, `hw_monitors`, `hw_audio_devices`, `hw_disks_list`, `hw_printers_list`, `hw_bluetooth_scan`, `hw_camera_list`).

## [5.4.0] - 2026-12-22

### Major Release — Synchronized with GujaratiLang v5.4.0 (Satya-GGUF v4, S.A.R.T.H.I. v2 & HPApiClient v2)

- **Satya-GGUF v4**: Added highlighting, completions, signature help, and snippets for `gguf_write_model`, `gguf_load_model`, `gguf_kv_infer`, and `llm_serve_sse_step` (with real GGUF KV/vocab extraction & KV-cache attention).
- **S.A.R.T.H.I. v2 Voice & Vision**: Added highlighting, completions, signature help, and snippets for `sarthi_mic_capture`, `sarthi_vision_analyze`, and `sarthi_agent_loop`.
- **HPApiClient v2**: Added highlighting, completions, signature help, and snippets for `api_generate_tests`, `api_live_suite`, and `api_sync_encrypt`.

## [5.3.0] - 2026-12-22

### Major Release — Synchronized with GujaratiLang v5.3.0 (Veg-VM v5, Vidya-IDE v2 & Upgraded `--aot` Native Stdlib)

- **Vidya-IDE v2 (`extension.js` + `Vidya-LSP`)**: Added live autocomplete (`CompletionItemProvider`), parameter signature help (`SignatureHelpProvider`), go-to-definition (`DefinitionProvider`), document symbols, hover docs, and real-time brace/paren/bracket/string diagnostics.
- **Veg-VM v5 Full Coverage**: Syntax highlighting and snippets for `vm_run`, `vm_status` (`veg_vm_chalao`/`veg_vm_sthiti`), bytecode lists, dicts, classes, and closures.
- **Upgraded `--aot` Native Compiler**: Syntax highlighting and snippets for `aot_transpile_c` and `aot_compile_native` (`aot_c_rupantar`/`aot_sankalan`).

## [5.2.0] - 2026-12-11

### Major Release — Synchronized with GujaratiLang v5.2.0 (Khel-Net, Veg-WASM & Modular C99 Core)

- **Tarang-WS v2 Syntax & Snippets**: Added syntax highlighting and hover documentation for RFC 6455 WebSocket functions (`ws_accept_key`, `ws_frame_encode`, `ws_frame_decode`, `ws_serve`, `ws_accept`, `ws_connect`, `ws_send`, `ws_recv`, `ws_close` and trilingual `tarang_ws2_*` / `તરંગ_ડબલ્યુએસ૨_*` aliases).
- **Underbash 3D Online Co-op & Studio**: Added highlighting, hover docs, and snippets for `ub_serve_multi`, `ub_server_stop`, `ub_backend_dispatch`, and `ub_studio_export`.
- **Veg-WASM `.gj` -> `.wasm` Game Compiler**: Added highlighting and snippets for `wasm_compile_game` / `wasm_game_bundle` (`veg_wasm_khel_*` / `વેગ_વોસમ_ખેલ_*`).
- **Khel-AI & Khel-3D Quads**: Added highlighting and snippets for `pathfind_astar` (`khel_ai_path_shodh` / `ખેલ_એઆઈ_પથ_શોધ`), `khel3d_add_quad`, `khel3d_set_texture`, and `game_platform_info`.

## [5.1.0] - 2026-12-11

### Major Release — Synchronized with GujaratiLang v5.1.0 (Khel-Jivant Game Engine & Underbash-Setu)
Adds trilingual syntax highlighting and starter snippets across all **7 phases** (1,446 tests):

- **Khel-Window (Phase 1)**: `game_window_open` (Win32 `user32`/`gdi32` + headless fallback), `game_window_present`, `game_poll_events`, `game_window_close`, `input_key_down`, `input_key_pressed`, `input_inject_key`, `input_mouse_state`, `time_delta`, `time_sleep_ms`.
- **Khel-2D (Phase 2)**: `canvas_clear`, `sprite_create` (pixel-art grid & hex), `sprite_load_bmp`, `canvas_blit`, `tilemap_create`, `tilemap_draw`, `camera_create`, `camera_shake`, `camera_follow`, `particle_emit`, `particle_step`, plus 5x7 bitmap font rendering in `canvas_draw_text`.
- **Gati v2 & Niyantran v2 (Phase 3)**: Real stateful 2D/3D physics (`physics_world`, `physics_body` with `"platform"` bump-from-below decks, `physics_step`, `physics_collide`) and stateful ECS (`ecs_create`, `ecs_spawn`, `ecs_get`, `ecs_set`, `ecs_find`, `ecs_destroy`).
- **Dhwani-SFX & Khel-Web (Phase 4)**: Chiptune/PCM SFX (`sfx_play`, `sfx_mix_wav`) and playable HTML5 `<canvas>` + WebAudio game bundler (`game_bundle_html`, CLI `game:bundle`).
- **Khel-3D & Chalachitra Bridge (Phase 5)**: Perspective Z-buffered software rasterizer (`khel3d_add_mesh`, `khel3d_render_canvas`) and Blender sprite-sheet generator (`blender_export_spritesheet`).
- **Starter Kits 36–40 (Phase 6)**: `--kit=game-2d`, `--kit=game-rpg`, `--kit=game-3d`, `--kit=game-multi`, `--kit=underbash`.
- **Underbash-Setu (Phase 7)**: Dedicated tools for **Underbash 3D** (`https://underbash.hp-square.com/`): `ub_arena_create`, `ub_export_levels_js`, `ub_daily_seed`, `ub_replay_verify`, `ub_serve_once`, `ub_coop_sync`, and CLI `underbash:serve`.

## [5.0.0] - 2026-12-06

### Major Release — Synchronized with GujaratiLang v5.0.0 (Vajra-HTTPS & Sovereign Ecosystem)
This 100-point flagship release adds full trilingual syntax highlighting and starter snippets across all **6 phases** (1,402 tests):

- **Vajra-HTTPS (Phase 1 — Post-Quantum & Zero-Trust Encrypted HTTP)**: `pq_https_handshake`, `pq_https_seal`, `pq_https_open`, `pq_https_verify`, `pq_audit_url` (with live pure-C99 TLS 1.3 `X25519MLKEM768` ClientHello probe), `pq_https_serve_once`, and CLI `pq:audit` / `pq:proxy`.
- **`gjx` & Kosh v2 (Phase 2)**: `gjx_exec`, `kosh_run_script`, `kosh_add_dependency`, `kosh_cache_list`, `gjx` / `gujarati x` zero-install runner & `.gjx_cache/`, plus `gujarati run <script>`.
- **Formatter, Test Runner & Bhasha-Live Web (Phase 3)**: `gj_format_code` (`gujarati fmt`), `gj_test_run` (`gujarati test`), `assert`, and `web_bundle_html` (`gujarati web:bundle`).
- **Veg-VM v3 Functions & Disassembler (Phase 4)**: `VEG_OP_CALL`/`VEG_OP_RET` user functions, `vm_disasm` (`gujarati vm:disasm`), and direct `.gjbc` execution (`gujarati app.gjbc`).
- **Chalachitra v2 Pro Blender 3D Studio (Phase 5)**: `blender_add_text3d`, `blender_camera_orbit`, `blender_set_engine`, `blender_audio_sync`, and host `blender.exe` auto-detection.
- **Satya-GGUF v3 & Starter Kits 32–35 (Phase 6)**: `gguf_generate_tokens` and `--kit=pq-api`, `--kit=gjx-cli`, `--kit=blender-logo`, `--kit=web-bundle`.

## [4.9.0] - 2026-12-06

### Major Release — Synchronized with GujaratiLang v4.9.0 (Jivant-Net, Veg-VM v2, Satya-Core & Chalachitra 3D)
This 65-point mega-milestone brings live TCP/CI networking, bytecode control-flow & persistence, GGUF metadata/dequant, WAV/screen capture, and zero-UI Blender animation scripting (1,292 tests):

- **Jivant-Net (Phase 1)**: `api_run_collection`, `http_live_serve_once`, live `--listen`/`--once` TCP sockets for `api:bridge`, `api:mock`, `sarthi:hud`, `llm:serve`, and outbound TCP probing inside `api_request_exec`.
- **Veg-VM v2 (Phase 2)**: `while`/`if`/`else` jump compilation (`OP_JMP`, `OP_JMP_IF_FALSE`), `vm_save_bc`, `vm_load_bc`, and `--vm <file.gj>`.
- **Satya-GGUF v2 (Phase 3)**: `gguf_read_metadata` and `Q4_0`/`Q8_0` dequantized forward execution.
- **Jivant-Audio & Screen (Phase 4)**: `audio_play_pcm` (RIFF/WAVE `.wav` + Windows PCM playback) and `vision_capture_screen` (BMP24 capture).
- **Chalachitra Code-to-Blender 3D Studio (Phase 6)**: `blender_scene_create`, `blender_add_object`, `blender_animate_keyframe`, `blender_animate_preset`, `blender_camera_track`, `blender_prompt_to_scene`, `blender_export_script` + CLI `blender:check` & `blender:render`.
- **Starter Kits 29–31**: `--kit=api-ci`, `--kit=sarthi-voice`, `--kit=blender` (`--kit=chalachitra`).

## [4.8.0] - 2026-12-05

### Major Release — Synchronized with GujaratiLang v4.8.0 (Veg, Jivant-Sarthi, Satya-GGUF & Vega-Doot)
This 65-point mega-milestone adds live diagnostics/document symbols via `extension.js` and updates syntax/snippets across all **6 phases** (1,220 tests):

- **Veg-VM**: `vm_compile`, `vm_exec`, `vm_benchmark` (+ trilingual aliases).
- **Jivant-Sarthi**: `sys_live_telemetry`, `audio_live_tone`, `sarthi_hud_serve_step`.
- **Satya-GGUF**: `gguf_parse_binary`, `gguf_write_synthetic`, `gguf_run_forward`.
- **Vidya-IDE**: `lsp_extract_symbols` + zero-dependency `extension.js` host.
- **Vega-Doot (HPApiClient)**: `api_pool_create`, `api_request_exec`, `api_load_bench`, `api_import_curl`, `api_import_openapi`, `api_import_postman`, `api_codegen`, `api_ws_probe`, `api_sse_tap`, `api_graphql_introspect`, `api_mock_route`, `api_response_analyze`, `api_response_diff`.
- **Starter Kits 26–28**: `--kit=sarthi-hud`, `--kit=vm-bench`, `--kit=hpapi` (`--kit=apiclient`).

## [4.7.0] - 2026-12-05

### Major Release — Synchronized with GujaratiLang v4.7.0 (Kosh, Doot, Vidya & S.A.R.T.H.I.)
This 50-point milestone synchronizes the VS Code extension directly with GujaratiLang **v4.7.0**, expanding syntax highlighting and snippets across all **6 phases**:

- **Phase 1 — Vidya-LSP & Disk Scaffolding**:
  - `lsp_parse_diagnostics`, `lsp_hover_symbol`, `lsp_complete_prefix`, `project_scaffold_write`, `project_manifest_read` (+ trilingual aliases).
- **Phase 2 — Kosh-Prabandhak Package Manager**:
  - `pkg_manifest_parse`, `pkg_semver_satisfies`, `pkg_lockfile_generate`, `pkg_checksum_verify`, `pkg_resolve_graph` (+ `gujarati_modules/` resolution).
- **Phase 3 — Sukshma-Talim On-Device LoRA & Q8 KV-Cache**:
  - `lora_adapter_create`, `lora_forward_merge`, `lora_train_step`, `kv_cache_quantize_q8`, `transformer_grammar_mask`, `llm_eval_perplexity`.
- **Phase 4 — Doot-Setu Tool-Calling Agents & SSE Streaming Server**:
  - `llm_sse_stream_chunk`, `agent_tool_bind`, `agent_tool_dispatch`, `agent_memory_compact`, `vector_store_save`, `vector_store_load`.
- **Phase 6 — S.A.R.T.H.I. Sovereign J.A.R.V.I.S.-Class Personal Intelligence**:
  - `sarthi_goal_plan`, `sarthi_reflect_verify`, `sarthi_reason_hybrid`, `sarthi_memory_remember`, `sarthi_memory_recall`, `sarthi_habit_learn`, `sarthi_os_dispatch`, `sarthi_proactive_watch`, `sarthi_policy_guard`, `sarthi_hud_emit`, `sarthi_voice_listen`, `sarthi_vision_context`, `sarthi_speak_local`, `sarthi_device_command`.
- **Starter Kits 23–25**:
  - `--kit=mcp-agent`, `--kit=pkg-lib`, and `--kit=sarthi` / `--kit=jarvis`.

## [4.6.0] - 2026-11-16

### Major Release — Synchronized with GujaratiLang v4.6.0 (Bhasha & Smriti)
This major release synchronizes the VS Code extension directly with GujaratiLang core runtime **v4.6.0**, expanding syntax recognition to **2,500+ built-in functions** and adding intelligent autocomplete snippets across modern sovereign AI domains:

- **Smriti-Sutra Local LLM Transformer Engine (v4.6.0)**:
  - Autoregressive decoder layer: `transformer_layer_create`, `transformer_rms_norm`, `transformer_rope_embed`, `transformer_qkv_attention`, `transformer_kv_cache_append`, `transformer_swiglu_forward`, `transformer_sample_logits`.
  - Native Gujarati syntax aliases (`smriti_layer_bnavo`, `ટ્રાન્સફોર્મર_સ્તર_શરૂ`, `smriti_rms_norm`, `ટ્રાન્સફોર્મર_આરએમએસ_નોર્મ`, etc.).
- **GGUF-Kosh Binary Quantization & Tensor Inference (v4.6.0)**:
  - Direct zero-copy loading: `gguf_open`, `gguf_tensor_info`, `quant_q4_0_decode`, `quant_q8_0_decode`, `quant_gemv_q4`, `quant_gemv_q8`.
- **Bhasha-Bodh Native BPE Tokenizer & Chat Templates (v4.6.0)**:
  - Subword segmentation & conversation formatting: `bpe_tokenizer_create`, `bpe_token_to_id`, `bpe_id_to_token`, `bpe_encode`, `bpe_decode`, `bpe_special_tokens`, `chat_template_format`.
- **Smriti-Jaal Pure C99 Vector Database & Offline RAG (v4.6.0)**:
  - Semantic embeddings and retrieval: `vector_index_create`, `vector_insert`, `vector_cosine_similarity`, `vector_knn_search`, `vector_hnsw_index`, `rag_synthesize_prompt`.
- **Starter Kits**:
  - Starter Kit 21 (`--kit=chat-ai`): Sovereign Local Chat AI Studio.
  - Starter Kit 22 (`--kit=rag-search`): Offline Semantic Knowledge RAG Engine.

## [4.5.0] - 2026-11-05

### Major Release — Synchronized with GujaratiLang v4.5.0 (50-Point Milestone)
This major release synchronizes the VS Code extension version directly with GujaratiLang core runtime **v4.5.0**, expanding syntax recognition to **2,475+ built-in functions** and adding **267 intelligent autocomplete snippets** across all modern computational domains:

- **Beej-Ganit CAS (v4.5.0)**:
  - Symbolic Polynomials & Calculus: `cas_expr_parse`, `cas_simplify`, `cas_diff`, `cas_integrate_poly`, `cas_eval`, `cas_taylor_series`, `cas_poly_roots_approx`.
  - Trilingual snippets for algebraic derivative, indefinite integral, and root approximation.
- **Gyaan-Jaal Knowledge Graphs (v4.5.0)**:
  - RDF Semantic Facts: `graph_triple_store_create`, `graph_triple_insert`, `graph_pattern_match`, `graph_reachability_bfs`, `graph_transitive_closure`, `graph_export_turtle`.
  - Trilingual snippets for knowledge store construction and graph path traversal.
- **Anuman-Nyay Theorem Prover (v4.5.0)**:
  - First-Order Logic & SAT: `prover_clause_create`, `prover_unify_terms`, `prover_resolve_clauses`, `prover_dpll_sat`, `prover_to_cnf`, `prover_entailment_check`, `prover_horn_forward_chain`.
  - Trilingual snippets for CNF clause resolution and DPLL satisfiability.
- **Kosh-Gati Columnar Arrow Memory (v4.5.0)**:
  - Apache Arrow SIMD IPC: `arrow_schema_create`, `arrow_column_create`, `arrow_record_batch_create`, `arrow_compress_rle`, `arrow_dictionary_encode`, `arrow_ipc_stream_serialize`.
  - Trilingual snippets for RecordBatch construction and zero-copy IPC streams.
- **Shilp-Setu Multi-Platform Templates (v4.5.0)**:
  - Fullstack Web: `web_server_scaffold`, `web_router_create`, `web_api_endpoint`, `web_static_serve`, `web_ws_upgrade`, `web_template_render`.
  - Native Desktop GUI: `desktop_window_scaffold`, `desktop_menu_create`, `desktop_canvas_init`, `desktop_widget_tree`, `desktop_dispatch_async`, `desktop_dialog_file`.
  - Android NDK Mobile: `android_app_scaffold`, `android_input_poll`, `android_asset_read`, `android_storage_dir`, `android_manifest_generate`.

## [4.4.0] - 2026-11-05

### Historic Major Release — Synchronized with GujaratiLang v4.4.0 Milestone (1,000+ Automated Tests)
This historic release synchronizes the VS Code extension version directly with GujaratiLang core runtime **v4.4.0**, expanding syntax recognition to **2,403 built-in functions** and adding **260 intelligent autocomplete snippets** across all modern computational media domains:

- **Chitra & Dhvani (v4.4.0)**:
  - Tarang DSP: `dsp_fft_radix2`, `dsp_ifft_radix2`, `dsp_power_spectrum`, `dsp_filter_butterworth`, `dsp_biquad_apply`, `dsp_dwt_haar_step`, `dsp_convolution_1d`.
  - Chitra Computer Vision: `vision_gaussian_blur`, `vision_sobel_gradients`, `vision_canny_edge`, `vision_hough_lines`, `vision_harris_corners`, `vision_fast_keypoints`.
  - Dhwani Sound Synthesis: `synth_oscillator_generate`, `synth_adsr_envelope`, `synth_fm_modulate`, `synth_chord_compose`, `synth_convolution_reverb`, `synth_wav_write`, `synth_wav_read`.
  - Bhasha-Dhvani Speech Processing: `speech_preemphasis`, `speech_hamming_window`, `speech_mel_filterbank`, `speech_mfcc_extract`, `speech_dtw_distance`, `speech_zero_crossing_rate`.
  - Trilingual snippets for Cooley-Tukey FFT, Canny edge detection, FM sound synthesis, and 13-dim MFCC speech recognition.

## [4.3.0] - 2026-11-05

### Major Release — Synchronized with GujaratiLang v4.3.0 Milestone
This monumental release synchronizes the VS Code extension version directly with GujaratiLang core runtime **v4.3.0**, expanding syntax recognition to **2,325 built-in functions** and adding **256 intelligent autocomplete snippets** across all modern computational domains:

- **Samudra & Hava (v4.3.0)**:
  - Syntax highlighting and autocomplete for `weather_coriolis_param`, `weather_geostrophic_wind`, `weather_hypsometric_thickness`, `weather_arakawa_grid_create`, `weather_advection_2d_step`, `weather_potential_temperature`, `weather_relative_humidity`.
  - Oceanography: `ocean_tide_harmonic`, `ocean_ekman_spiral`, `ocean_seawater_density`, `ocean_thermocline_depth`, `ocean_tsunami_speed`, `ocean_sound_speed`.
  - Seismology: `seismic_p_wave_velocity`, `seismic_s_wave_velocity`, `seismic_travel_time`, `seismic_triangulate_epicenter`, `seismic_moment_magnitude`, `seismic_wavefield_2d_create`, `seismic_fdtd_acoustic_step`.
  - Climate: `climate_penman_monteith`, `climate_planetary_temp`, `climate_scs_runoff`, `climate_carbon_box_model`.
  - Trilingual snippets for weather forecasting, astronomical tides, seismic epicenter triangulation, and FAO-56 evapotranspiration.
- **Parmanu & Shakti (v4.2.0)**:
  - Quantum Circuit Simulation: `quantum_circuit_create`, `quantum_gate_apply`, `quantum_measure`, `quantum_statevector`, `quantum_entropy`.
  - Gati-SIMD Vector Kernels: `simd_vector_create`, `simd_vector_add`, `simd_vector_dot`, `simd_vector_norm`, `simd_parallel_reduce`.
  - Shakti Smart Grid: `grid_power_flow_solve`, `battery_soc_update`, `solar_irradiance_calc`, `grid_carbon_intensity`.
  - Taral CFD Fluid Simulation: `lbm_lattice_create`, `lbm_step_collide_stream`, `lbm_velocity_field`.
- **Brahmand & Antariksh (v4.1.0)**:
  - Pure C99 Autodiff Tensor Engine: `tensor_create`, `tensor_matmul`, `tensor_backward`, `tensor_grad`, `nn_dense`, `nn_forward`, `nn_train_step`.
  - Satellite Telemetry: `orbit_sgp4_propagate`, `ground_station_pass`, `ccsds_packet_encode`, `ccsds_packet_decode`, `quaternion_slerp`.
  - Deterministic RTOS: `sched_task_periodic`, `sched_dispatch_edf`, `sched_deadline_check`, `timer_monotonic_micros`, `ringbuffer_bounded`.
  - Paillier Homomorphic Encryption: `paillier_keygen`, `paillier_encrypt`, `paillier_add_ciphertexts`, `paillier_decrypt`, `zk_range_proof_generate`.
- **Grand Unification (v4.0.0)**:
  - Self-Hosting Meta-Programming: `ast_parse`, `ast_dump`, `ast_node_type`, `ast_walk`, `ast_transform`, `ast_eval`, `ast_validate_syntax`.
  - Pure C99 WebAssembly Binary Compiler: `wasm_module_create`, `wasm_func_add`, `wasm_memory_define`, `wasm_export_symbol`, `wasm_emit_binary`.
  - NIST Post-Quantum Cryptography: `pqc_mlkem_keypair`, `pqc_mlkem_encap`, `pqc_mlkem_decap`, `pqc_mldsa_keypair`, `pqc_mldsa_sign`, `pqc_mldsa_verify`.
  - Autonomous Agent Swarm: `swarm_init`, `swarm_peer_register`, `swarm_proposal_submit`, `swarm_vote_cast`, `swarm_consensus_check`, `swarm_task_auction`.
- **Bhuvan & Setu (v3.9.0)**:
  - Delay-Tolerant Networking (DTN RFC 5050): `dtn_bundle_create`, `dtn_bundle_serialize`, `dtn_store_forward`, `dtn_custody_accept`.
  - Sub-GHz LoRaWAN & BLE Mesh: `mesh_node_init`, `mesh_packet_send`, `mesh_packet_route_forward`, `mesh_routing_table_get`.
  - IPFS Content Addressing: `ipfs_cid_generate`, `ipfs_dag_node_create`, `ipfs_unixfs_chunk`, `ipfs_pin_add`, `ipfs_pin_list`.
  - W3C Decentralized Identity: `did_create`, `did_document_resolve`, `vc_issue`, `vc_sign`, `vc_verify`, `vp_create`.
- **Yantram & Gati (v3.8.0)**:
  - ROS 2 Robotics: `ros2_node_create`, `ros2_publisher_create`, `ros2_subscriber_create`, `ros2_lifecycle_set`, `ros2_cdr_serialize`.
  - 2D LiDAR SLAM: `slam_grid_create`, `slam_occupancy_update`, `slam_astar_pathfind`, `slam_raycast`.
  - Motor Kinematics: `motor_pid_create`, `motor_pid_update`, `motor_trajectory_plan`, `motor_inverse_kinematics`.
  - Drone MAVLink: `drone_mavlink_connect`, `drone_telemetry_decode`, `drone_command_takeoff`, `drone_waypoint_set`.
- **Satya & Shuddhi (v3.7.0)**:
  - Shuddhi Borrow Checker: `borrow_owner_create`, `borrow_ref_immutable`, `borrow_ref_mutable`, `borrow_release`, `borrow_check_leaks`.
  - Satya SMT Theorem Prover: `smt_solver_create`, `smt_assert_formula`, `smt_check_sat`, `smt_get_model`, `smt_verify_bounds`.
  - Praman Design-by-Contract: `praman_requires`, `praman_ensures`, `praman_invariant`, `praman_loop_variant`.
  - Chhed Race Detector: `race_detector_init`, `race_record_access`, `race_check_violations`.
- **Vepar, Nanu & Maha-Sankhya (v3.4-v3.6)**:
  - FinTech & Accounting: `khata_create`, `khata_entry`, `khata_balance_sheet`, `gst_calculate`, `orderbook_create`, `orderbook_limit_order`, `pdf_create`.
  - Arbitrary Precision Arithmetic: `bignum_create`, `bignum_add`, `bignum_multiply`, `bignum_pow_mod`, `fraction_create`, `complex_create`, `matrix_create`.
  - Graphics & Sockets: `canvas_create`, `canvas_draw_rect`, `color_rgb`, `socket_connect`, `socket_send`, `socket_receive`.

## [1.6.0] - 2026-10-31

### Added - GujaratiLang v2.6.0 Kasauti Testing, Native AOT Compiler & Cloud Architecture
- **Kasauti (કસોટી) Fluent Browser Testing Suite (v2.6.0)**:
  - Syntax highlighting and autocomplete for `kasauti_open` / `કસોટી_ખોલો`, `kasauti_visit` / `કસોટી_મુલાકાત`, `kasauti_type` / `કસોટી_લખો`, `kasauti_press` / `કસોટી_દબાવો`, `kasauti_click` / `કસોટી_ક્લિક`, `kasauti_select` / `કસોટી_પસંદ`
  - Assertions: `kasauti_assert_see` / `કસોટી_ખાતરી_જોવા_મળ્યું`, `kasauti_assert_dont_see` / `કસોટી_ખાતરી_નથી_દેખાતું`, `kasauti_assert_path` / `કસોટી_ખાતરી_પાથ`, `kasauti_assert_title` / `કસોટી_ખાતરી_શીર્ષક`, `kasauti_assert_present` / `કસોટી_ખાતરી_હાજર`
  - Utilities: `kasauti_screenshot` / `કસોટી_સ્ક્રીનશોટ`, `kasauti_cookie` / `કસોટી_કૂકી`, `kasauti_close` / `કસોટી_બંધ`
  - Auto-completion snippets for Kasauti browser testing in English and native Gujarati.
- **AOT Native Machine Compiler & C-FFI (v2.5.0 LTS)**:
  - Syntax highlighting for `compiler_target` / `કમ્પાઇલર_લક્ષ્ય`, `compiler_emit` / `કમ્પાઇલર_બનાવો`, `ffi_open` / `લાઇબ્રેરી_ખોલો`, `ffi_bind` / `ફંક્શન_જોડો`, `ffi_call` / `ફંક્શન_ચલાવો`, `ffi_close` / `લાઇબ્રેરી_બંધ`
- **Cloud Microservices & Redis-Style KV Cache (v2.4.0)**:
  - Syntax highlighting and snippets for `cache_set` / `કેશ_લખો`, `cache_get` / `કેશ_મેળવો`, `cache_has` / `કેશ_છે`, `cache_delete` / `કેશ_કાઢી_નાખો`, `cache_incr` / `કેશ_વધારો`, `cache_decr` / `કેશ_ઘટાડો`, `cache_flush` / `કેશ_સાફ_કરો`
  - Distributed Pub/Sub: `pubsub_topic` / `વિષય_બનાવો`, `pubsub_subscribe` / `સંદેશ_સાંભળો`, `pubsub_publish` / `સંદેશ_મોકલો`, `queue_push` / `કતાર_ઉમેરો`, `queue_pop` / `કતાર_કાઢો`

## [1.5.0] - 2026-10-29

### Added - GujaratiLang v1.5.0 Mega-Release (All 30 Points in 1)
- **Pillar 1: Gujarati Package Manager (`gjpm`) & Modular Imports**
  - CLI `gujarati pkg init`, `gujarati pkg install`, `gujarati pkg list`
  - `pkg_info` / `પેકેજ_માહિતી`, `pkg_load` / `પેકેજ_લોડ`
- **Pillar 2: Native WebAssembly (Wasm) Binary Compiler & DOM Engine**
  - CLI `gujarati --wasm <input.gj> -o <output.wasm>`
  - `wasm_compile` / `વોસમ_કમ્પાઇલ`, `dom_select` / `ડોમ_પસંદ`, `dom_set_html` / `ડોમ_લખાણ`
  - `dom_set_style` / `ડોમ_શૈલી`, `dom_on_event` / `ડોમ_ઘટના`
- **Pillar 3: Wire-Protocol Database Drivers & Transactions**
  - `pg_connect` / `પીજી_જોડો`, `pg_query` / `પીજી_પ્રશ્ન` (PostgreSQL client)
  - `mysql_connect` / `માયએસક્યુએલ_જોડો`, `mysql_query` / `માયએસક્યુએલ_પ્રશ્ન` (MySQL client)
  - `tx_begin` / `વ્યવહાર_શરૂ`, `tx_commit` / `વ્યવહાર_સમાપ્ત`, `tx_rollback` / `વ્યવહાર_રદ`
  - `db_pool_create` / `ડીબી_પૂલ_બનાવો`, `db_pool_acquire` / `ડીબી_પૂલ_મેળવો`
  - `sql_prepare` / `એસક્યુએલ_તૈયાર` (safe parameterized SQL queries)
- **Pillar 4: Native Image Processing & Computer Vision**
  - `image_create` / `ચિત્ર_બનાવો`, `image_write_bmp` / `ચિત્ર_બીએમપી_લખો`
  - `image_read_bmp` / `ચિત્ર_બીએમપી_વાંચો`, `image_resize` / `ચિત્ર_માપ`
  - `image_filter` / `ચિત્ર_ફિલ્ટર` (grayscale, invert, blur)
  - `image_terminal` / `ચિત્ર_ટર્મિનલ` (ANSI 24-bit canvas view)
- **Pillar 5: Async Coroutines & Non-Blocking Event-Driven I/O**
  - `async_task` / `અસંકેત_કાર્ય`, `async_await` / `પ્રતીક્ષા`
  - `async_all` / `અસંકેત_બધા`, `async_sleep` / `અસંકેત_સુવો`
  - `event_emitter` / `ઘટના_ઉત્સર્જક`
- **Pillar 6: Built-in Unit Testing & Benchmark Framework**
  - CLI `gujarati test [dir]` & CLI `gujarati bench <file.gj>`
  - `assert_eq` / `ચકાસણી_સરખું`, `assert_true` / `ચકાસણી_સાચું`
  - `assert_throws` / `ચકાસણી_ભૂલ`, `bench_run` / `બેન્ચ_દોડો`
- **Total Test Suite:** 392 / 392 Automated Tests Passing (100% CTest pass rate).

# Changelog

## 1.4.0

- Major 30-Point Milestone Release with Native GUI, Regular Expressions, Audio Synthesis, AES-128 & TOTP Cryptography, PKZIP Container & Interactive REPL:
  - **Pillar 1: Native Desktop GUI & 2D Canvas Graphics**:
    - `gui_window(title, width, height)` (`વિન્ડો_બનાવો`): Creates native desktop GUI windows with custom title, dimensions, and control hierarchy.
    - `gui_button(win, text, x, y, width, height, [callback])` (`બટન_બનાવો`): Adds interactive button controls with event handler callbacks.
    - `gui_text(win, text, x, y)` (`લખાણ_બનાવો`): Adds static text labels to GUI forms.
    - `gui_canvas_draw(win, shape, coords, color)` (`કેનવાસ_દોરો`): 2D canvas drawing supporting lines, rectangles, and shapes.
    - `gui_event_loop(win, [max_ticks])` (`ઘટના_ચક્ર`): Event loop dispatcher supporting interactive message dispatching and headless test automation.
  - **Pillar 2: Regular Expressions Engine**:
    - `regex_match(pattern, text)` (`રેજેક્સ_સરખાવો`): Matches regex patterns against input strings with full Unicode support.
    - `regex_find(pattern, text)` (`રેજેક્સ_શોધો`): Finds substring matches returning dictionary with matched text, start index, and end index.
    - `regex_replace(pattern, repl, text)` (`રેજેક્સ_બદલો`): Replaces pattern occurrences across text with replacement strings.
    - `regex_split(pattern, text)` (`રેજેક્સ_વિભાજન`): Splits text by regular expression delimiters into lists of strings.
    - `regex_all(pattern, text)` (`રેજેક્સ_બધા`): Extracts all pattern matches into an array of strings.
  - **Pillar 3: Audio Synthesis & Sound Engine**:
    - `sound_beep(frequency, duration_ms)` (`અવાજ_બીપ`): Produces audible tone frequencies via system speaker.
    - `sound_melody(notes_list, [tempo_ms])` (`સુર_વગાડો`): Plays musical note melodies supporting western note frequencies and Indian Classical Swaras (`Sa`, `Re`, `Ga`, `Ma`, `Pa`, `Dha`, `Ni`, `Sa2` / `સા`, `રે`, `ગ`, `મ`, `પ`, `ધ`, `ની`, `સા૨`).
    - `wav_create(filepath, sample_rate, samples_list)` (`ઓડિયો_બનાવો`): Synthesizes valid 16-bit mono PCM RIFF WAVE audio files from sample data.
    - `wav_read(filepath)` (`ઓડિયો_વાંચો`): Inspects WAVE audio file headers returning sample rate, channels, bits per sample, and duration.
    - `sound_play_file(filepath)` (`ઓડિયો_ચલાવો`): Plays audio files asynchronously in the background.
  - **Pillar 4: Advanced Cryptography & 2FA**:
    - `aes_encrypt(text, key)` (`એઈએસ_ગુપ્ત`): AES-128 cryptographic cipher encryption with PKCS7 padding returning hex ciphertext.
    - `aes_decrypt(hex_cipher, key)` (`એઈએસ_પ્રગટ`): AES-128 decryption recovering original plaintext.
    - `totp_generate(base32_secret, [timestamp])` (`ટીઓટીપી_બનાવો`): RFC 6238 compliant 6-digit Time-Based One-Time Password generator (Google Authenticator compatible).
    - `totp_verify(code, base32_secret, [window], [timestamp])` (`ટીઓટીપી_ચકાસો`): Validates 2FA TOTP codes with configurable time window drift.
    - `hmac_sha256(data, key)` (`એચમેક_શા૨૫૬`): Cryptographic HMAC-SHA256 hash returning 64-character lowercase hex digest.
  - **Pillar 5: Data Compression & PKZIP Archives**:
    - `zip_compress(text)` (`દબાવો_ડેટા`): In-memory prefix/run-length data compression.
    - `zip_decompress(compressed_str)` (`ખોલો_ડેટા`): Decompresses data back to original text.
    - `zip_create(zip_path, files_dict)` (`ઝિપ_ફાઇલ_બનાવો`): Standard PKZIP archive creator (`0x04034b50` & `0x02014b50`) with IEEE 802.3 CRC32 verification.
    - `zip_list(zip_path)` (`ઝિપ_ફાઇલ_સૂચિ`): Inspects ZIP central directory returning filename, compressed size, uncompressed size, and CRC32.
    - `zip_extract(zip_path, output_dir)` (`ઝિપ_ફાઇલ_ખોલો`): Extracts archived files directly into destination directory.
  - **Pillar 6: Interactive Terminal REPL, Debugger & Offline Docs**:
    - `gujarati docs [topic]`: Interactive CLI offline documentation browser in Gujarati and English.
    - `gujarati` (or `gujarati --repl`): Stateful interactive terminal REPL with multi-line input and variable persistence.
    - `debug_trace(flag)` (`ડિબગ_તપાસ`): Statement-level step tracing visualizer.
    - `debug_breakpoint([msg])` (`રોકાણ_બિંદુ`): Emits diagnostic breakpoint reports displaying current line and symbol table count.
    - `memory_info()` (`મેમરી_માહિતી`): Returns runtime engine diagnostic metrics (strings, variables, functions, classes, and version).

## 1.3.0

- Major 30-Point Milestone Release with WebSockets, Template Engine, DataFrames, Deep Learning MLP, Statistics & Bytecode Compiler:
  - **Pillar 1: Full-Duplex WebSockets & Real-Time Communications**:
    - `websocket_server(port, on_msg, [max_req])` (`વેબસોકેટ_સર્વર`): RFC 6455 compliant WebSocket server with SHA-1 handshake and masking/framing.
    - `websocket_moklo(client_fd, msg)` (`વેબસોકેટ_મોકલો`): Transmit framed UTF-8 messages across active WebSocket client sockets.
    - `websocket_bandh(server_id)` (`વેબસોકેટ_બંધ`): Cleanly terminates WebSocket servers and active connections.
    - `websocket_client(url, on_msg)` (`વેબસોકેટ_ગ્રાહક`): Real-time client connecting to remote WebSocket endpoints.
    - `sha1_hash(text)` (`શા૧_હેશ`): RFC 3174 compliant 160-bit cryptographic SHA-1 digest generator.
  - **Pillar 2: Template Engine, In-Browser Playground & Security**:
    - `render_template(template, data_dict)` (`નમૂનો_રેન્ડર`): Mustache-style templating engine supporting `{{var}}` variable interpolation and `{{#if key}}...{{/if}}` conditionals.
    - `jwt_banao(payload_dict, secret)` (`જેડબલ્યુટી_બનાવો`): Cryptographic JSON Web Token (JWT) generator using HMAC-SHA256 signature verification.
    - `jwt_tapas(token, secret)` (`જેડબલ્યુટી_તપાસ`): Validates and decodes JWT tokens, ensuring tamper resistance.
    - `html_saf(text)` (`એચટીએમએલ_સાફ`): High-performance HTML sanitizer escaping XSS injection characters (`&`, `<`, `>`, `"`, `'`).
  - **Pillar 3: Gujarati DataFrames & Data Wrangling**:
    - `df_kholo(data_or_csv)` (`ડીએફ_ખોલો`): Parses lists of dictionaries or CSV data into tabular Gujarati DataFrame objects.
    - `df_filter(df, col, op, val)` (`ડીએફ_ગાળો`): Filters DataFrame rows using comparison operators (`==`, `!=`, `>`, `<`, `>=`, `<=`).
    - `df_group_by(df, group_col, agg_col, agg_fn)` (`ડીએફ_જૂથ`): Group-by aggregation supporting `sum`, `mean`, `count`, `min`, `max`.
    - `df_describe(df)` (`ડીએફ_વર્ણન`): Computes statistical summaries (count, mean, min, max) for tabular numeric columns.
    - `df_to_csv(df)` (`ડીએફ_સીએસવી`): Serializes DataFrame objects back into structured CSV string format.
  - **Pillar 4: Deep Learning Multi-Layer Perceptron & Advanced Math**:
    - `nn_create(layer_sizes, [lr])` (`એનએન_બનાવો`): Multi-Layer Perceptron neural network architecture initialized with Xavier/Glorot weights.
    - `nn_forward(nn, input_vector)` (`એનએન_આગળ`): Forward propagation calculating activations through hidden and output layers.
    - `nn_train(nn, x_train, y_train, epochs, [lr])` (`એનએન_તાલીમ`): Supervised backpropagation training minimizing Mean Squared Error loss.
    - `math_tanh(x)` (`ટેનએચ`): Hyperbolic tangent activation function.
    - `math_leaky_relu(x, [alpha])` (`લીકી_રેલુ`): Leaky Rectified Linear Unit activation function preventing dying neurons.
  - **Pillar 5: Statistical Analysis & Terminal Visualizations**:
    - `stat_pearson(x, y)` (`આંકડા_સહસંબંધ`): Pearson correlation coefficient between two numeric distributions.
    - `stat_zscore(array)` (`આંકડા_ઝેડ_સ્કોર`): Computes Z-scores (standard scores) for anomaly and outlier detection.
    - `chart_terminal_scatter(x, y, [width], [height])` (`ચાર્ટ_બિંદુ`): Unicode terminal 2D scatter plot generator.
    - `chart_terminal_box(data, [width])` (`ચાર્ટ_બોક્સ`): Five-number summary box-and-whisker plot in Unicode terminal art.
    - `chart_terminal_histogram(data, [bins], [height])` (`ચાર્ટ_આવૃત્તિ_સ્તંભ`): Distribution histogram visualizer directly in the terminal.
  - **Pillar 6: Bytecode Compiler, Virtual Machine & CLI Tooling**:
    - `math_eval(expression_str)` (`ગણિત_ઉકેલો`): Dynamic mathematical expression evaluator with operator precedence, parentheses, and power exponentiation (`^`).
    - `gujarati --compile <file.gj> [-o <out.gjc>]`: Compiles GujaratiLang source code into portable binary `.gjc` bytecode files with `\x7fGJC1` header.
    - `gujarati --disasm <file.gjc>`: Disassembles compiled `.gjc` bytecode files into human-readable Gujarati instruction dumps.
    - Transparent binary execution: Run compiled bytecode `.gjc` files directly via `gujarati <file.gjc>`.

## 1.2.0

- Major 30-Point Milestone Release with Micro Web Server, Embedded SQL Database, Concurrency, Gujarati NLP & Machine Learning Suite:
  - **Pillar 1: Micro HTTP Web Server & REST Framework**:
    - `web_server(port, router_kary, [max_req])` (`વેબ_સર્વર`): Lightweight HTTP server with request routing, header/query parsing, and JSON response formatting.
    - `web_server_bandh(id)` (`વેબ_સર્વર_બંધ`): Clean server shutdown.
    - `web_static_file(path)` (`વેબ_ફાઇલ`): Static asset server with automatic MIME detection (`.html`, `.json`, `.css`, `.js`, etc.).
    - `url_banao(base_url, query_dict)` (`url_બનાવો`): URL query builder with percent-encoding.
  - **Pillar 2: Embedded Relational Database Engine**:
    - `db_kholo(filename)` (`ડેટાબેઝ_ખોલો`): In-memory (`:memory:`) and file-backed table database engine.
    - `db_chalao(db, sql, [params])` (`ડેટાબેઝ_ચલાવો`): Execute `CREATE TABLE`, parameterized `INSERT INTO ... VALUES (?, ?)`, `UPDATE`, and `DELETE FROM`.
    - `db_shodho(db, sql, [params])` (`ડેટાબેઝ_શોધો`): Query tabular records with `WHERE` filtering, returned as native dictionaries.
    - `db_count(db, table)` (`ડેટાબેઝ_ગણતરી`): Fast row counts.
    - `db_bandh(db)` (`ડેટાબેઝ_બંધ`): Flushes dirty tables to disk and cleans up.
  - **Pillar 3: Concurrency, Event Loop Timers & Worker Threads**:
    - `samay_pachhi(ms, kary, [arg])` (`સમય_પછી`): Asynchronous timer delay (`setTimeout`).
    - `samay_antare(ms, kary, count, [arg])` (`સમય_અંતરે`): Interval loop timer (`setInterval`).
    - `async_chalao(kary, [arg])` (`અસિંક_ચલાવો`): True OS background worker thread execution.
    - `async_parinam(handle, [timeout])` (`અસિંક_પરિણામ`): Thread join and return value resolver.
    - `thread_id()` (`થ્રેડ_આઈડી`): Returns active thread ID.
  - **Pillar 4: Gujarati NLP & Machine Learning Suite**:
    - `nlp_gujarati_token(text)` (`એનએલપી_ગુજરાતી_ટોકન`): Gujarati Unicode block tokenizer respecting Indic punctuation (`।`, `॥`, `૰`).
    - `nlp_matra_kadho(text)` (`એનએલપી_માત્રા_કાઢો`): Gujarati vowel sign / matra / diacritic stripper for stem normalization.
    - `nlp_shabda_aavrutti(words)` (`એનએલપી_શબ્દ_આવૃત્તિ`): Bag of Words / word frequency counter.
    - `ml_tfidf(documents)` (`એમએલ_ટીએફઆઈડીએફ`): Term Frequency - Inverse Document Frequency matrix.
    - `ml_naive_bayes_train(features, labels)` (`એમએલ_નાઈવ_બેયસ_તાલીમ`): Multinomial Naive Bayes classifier with Laplace smoothing.
    - `ml_naive_bayes_predict(model, test_doc)` (`એમએલ_નાઈવ_બેયસ_અનુમાન`): Log posterior class classification.
  - **Pillar 5: Linear Algebra & Terminal Data Visualization**:
    - `matrix_transpose(matrix)` (`મેટ્રિક્સ_ટ્રાન્સપોઝ`): 2D matrix transposition.
    - `matrix_determinant(matrix)` (`મેટ્રિક્સ_નિશ્ચાયક`): Determinant computation via Gaussian elimination with partial pivoting.
    - `matrix_identity(size)` (`મેટ્રિક્સ_એકમ`): Identity matrix generation.
    - `chart_terminal_bar(labels, values, [max_w])` (`ચાર્ટ_સ્તંભ`): Beautiful Unicode terminal horizontal bar chart visualizer.
  - **Pillar 6: Developer Tooling, Package Management & FFI**:
    - `gujarati init [project_name]`: CLI command to initialize new project structure with `gujarati.json`, `src/mukhy.gj`, tests, and `.gitignore`.
    - `gujarati test [directory]`: CLI test runner with automated discovery, test assertions, and timing summary.
    - `gujarati --bench <file.gj>`: High-resolution benchmark CLI measuring wall-clock and CPU execution time.
    - `ffi_call(dll_path, function_name, [args])` (`એફએફઆઈ_કૉલ`): Foreign Function Interface dynamically invoking native C shared libraries.

## 1.1.0

- Major 30-Point Milestone Release with OOP, Machine Learning, Web APIs, and Tooling:
  - Object-Oriented Programming (OOP): `varg` (`વર્ગ`), `rachna` (`રચના`), `navu` (`નવું`), `a_pote` (`આ_પોતે`), `anukaran` (`અનુકરણ`), dot-notation properties (`obj.prop`) and dynamic method invocation (`obj.method()`).
  - Single-Letter Snippet Triggers: Type `v` / `વ` for class `varg`, `r` / `ર` for constructor `rachna`, `n` / `ન` for `navu` instantiation, `k` / `ક` for `kary`, `j` / `જ` for `jo`, etc.
  - Networking & Web APIs: `http_melvo` (`http_મેળવો`), `http_moklo` (`http_મોકલો`), `url_prashno` (`url_પ્રશ્નો`).
  - Linear Algebra & Vector Mathematics: `vector_bindu` (`વેક્ટર_બિંદu`), `vector_maan` (`વેક્ટર_માન`), `cosine_samanata` (`કોસાઇન_સમાનતા`), `antar_euclidean` (`અંતર_યુક્લિડિયન`).
  - Machine Learning Primitives: `ml_rekhiya_sambandh` (`ml_રેખીય_સંબંધ`), `ml_kmeans` (`ml_kmeans`), `ml_sigmoid` (`ml_સિગ્મોઇડ`), `ml_relu` (`ml_relu`), `ml_softmax` (`ml_સોફ્ટમેક્સ`), `ml_mse` (`ml_mse`), `ml_minmax_scaling` (`ml_સ્કેલિંગ`).
  - System, Storage & Config: `sangrah_lakho` (`સંગ્રહ_લખો`), `sangrah_vancho` (`સંગ્રહ_વાંચો`), `ini_vancho` (`ini_વાંચો`), `paryavaran_vistaran` (`પર્યાવરણ_વિસ્તરણ`), `suvo` (`સુવો`), `nikal` (`નિકાલ`), `sthanak_folder` (`સ્થાનક_ફોલ્ડર`), `folder_badlo` (`ફોલ્ડર_બદલો`).
  - Algorithms & Safe Casts: `shodho_dvimukhi` (`શોધો_દ્વિમુખી`), `shodho_sarshu` (`શોધો_સરખું`), `sankhya_rupantar` (`સંખ્યા_રૂપાંતર`), `lakhan_rupantar` (`લખાણ_રૂપાંતર`).
  - Developer CLI Tooling: Support for `--tokens`, `--ast`, and code formatter `--format` / `--fmt` (`-w`).

## 1.0.1

- Major 50-Point Milestone Release with Instant Single-Letter Auto-Completion Snippets:
  - Type a single letter like `k` to instantly get `kary` function boilerplate, `j` for `jo`, `d` for `darek`, `c` for `chhapo`, `a` for `aavo`, etc., expanding full syntax automatically.
  - Full syntax highlighting & snippets for all 50 features of GujaratiLang v1.0.0.

## 1.0.0

- Major 50-Point Milestone Release for GujaratiLang:
  - Instant Single-Letter Auto-Completion Snippets: Type a single letter like `k` to instantly get `kary` function boilerplate, `j` for `jo`, `d` for `darek`, `c` for `chhapo`, `a` for `aavo`, etc., expanding full syntax automatically.
  - Environment variables: `paryavaran` (`પર્યાવરણ`), `paryavaran_lakho` (`પર્યાવરણ_લખો`)
  - Path utilities: `path_jodo` (`પાથ_જોડો`), `path_vistaran` (`પાથ_વિસ્તરણ`), `path_mukhya` (`પાથ_મુખ્ય`), `path_folder` (`પાથ_ફોલ્ડર`)
  - UUID generation: `uuid_banao` (`યુયુઆઈડી_બનાવો`) RFC 4122 v4
  - URL encoding & decoding: `url_kod` (`યુઆરએલ_કોડ`), `url_decode` (`યુઆરએલ_ડીકોડ`)
  - Statistical aggregates: `yadi_sarvalo` (`યાદી_સરવાળો`), `yadi_sareras` (`યાદી_સરેરાશ`), `yadi_madhyastha` (`યાદી_મધ્યસ્થ`)
  - String padding: `lakhan_purn_dabi` (`લેખન_પૂર્ણ_ડાબી`), `lakhan_purn_jamni` (`લેખન_પૂર્ણ_જમણી`)
  - Bitwise operations: `bit_ane` (`બીટ_અને`), `bit_athva` (`બીટ_અથવા`), `bit_xor` (`બીટ_એક્સઓર`), `bit_nahi` (`બીટ_નહિ`), `bit_shifte_dabi` (`બીટ_શિફ્ટ_ડાબી`), `bit_shifte_jamni` (`બીટ_શિફ્ટ_જમણી`)
  - Set operations on lists: `yadi_ananya` (`યાદી_અનન્ય`), `yadi_mel` (`યાદી_મેળ`), `yadi_chhed` (`યાદી_છેદ`), `yadi_tavat` (`યાદી_તફાવત`)
  - Character code utilities: `akshar_kod` (`અક્ષર_કોડ`), `kod_thi_akshar` (`કોડ_થી_અક્ષર`)
  - Exponential & logarithmic math: `log_kudrati` (`લૉગ_કુદરતી`), `log_10` (`લૉગ_૧૦`), `ghat_mul` (`ઘાત_મૂળ`), `e_ghat` (`ઈ_ઘાત`)
  - List manipulation: `yadi_ulte_kram` (`યાદી_ઊલટે_ક્રમ`), `yadi_tukda` (`યાદી_ટુકડા`), `yadi_khichdi` (`યાદી_ખીચડી`)
  - Dictionary utilities: `chavi_chhe` (`ચાવી_છે`), `kosh_jodo` (`કોશ_જોડો`)
  - High-precision microsecond timer: `micro_samay` (`માઇક્રો_સમય`)
  - String repetition & count: `lakhan_aavrutti` (`લેખન_આવૃત્તિ`), `lakhan_ganatari` (`લેખન_ગણતરી`)
  - Multi-delimiter splitting: `lakhan_tukda_yadi` (`લેખન_ટુકડા_યાદી`)
  - File reading by line: `file_line_vancho` (`ફાઇલ_લાઇન_વાંચો`)
  - Hexadecimal decoding: `hex_thi_lakhan` (`હેક્સ_થી_લેખન`)
  - Native CSV parser: `csv_vancho` (`સીએસવી_વાંચો`)
  - Type checking predicates: `sankhya_chhe` (`સંખ્યા_છે`), `lakhan_chhe` (`લેખન_છે`), `yadi_chhe` (`યાદી_છે`), `kosh_chhe` (`કોશ_છે`), `nakamo_chhe` (`નકામો_છે`)
  - JSON serialization & parsing: `json_lakho` (`જેસન_લખો`), `json_vancho` (`જેસન_વાંચો`)
  - Command-line arguments: `daleelo` (`દલીલો`), `arg_yadi` (`દલીલ_યાદી`)
  - Radix integer & string conversions: `dvi_sankhya` (`દ્વિ_સંખ્યા`), `dvi_thi_sankhya` (`દ્વિ_થી_સંખ્યા`), `hex_lakhan` (`હેક્સ_લખાણ`), `hex_thi_sankhya` (`હેક્સ_થી_સંખ્યા`)
  - Directory & folder utilities: `folder_chhe` (`ફોલ્ડર_છે`), `folder_banao` (`ફોલ્ડર_બનાવો`), `folder_suchi` (`ફોલ્ડર_સૂચિ`)
  - System shell command execution: `command_chalao` (`કમાન્ડ_ચલાવો`), `system_kary` (`સિસ્ટમ`)
  - Functional list operations: `naksho_yadi` (`નકશો_યાદી`), `gaalo_yadi` (`ગાળો_યાદી`), `sameto_yadi` (`સમેટો_યાદી`), `shodho_yadi` (`શોધો_યાદી`), `shodho_suchak_yadi` (`શોધો_સૂચક_યાદી`)
  - List flatten & zip: `chapti_yadi` (`ચપટી_યાદી`), `zip_yadi` (`ઝીપ_યાદી`)
  - Wildcard pattern matching & replace: `pattern_shodho` (`પેટર્ન_શોધો`), `lakhan_badlo_darek` (`લખાણ_બદલો_દરેક`)
  - Base64 encoding & decoding: `base64_kod` (`બેઝ૬૪_કોડ`), `base64_decode` (`બેઝ૬૪_ડીકોડ`)
  - String case utilities: `shirshak_lakhan` (`શીર્ષક_લખાણ`), `pratham_moti` (`પ્રથમ_મોટી`)
  - String template formatting: `swaroop` (`સ્વરૂપ`)
  - Levenshtein edit distance: `lakhan_antar` (`લખાણ_અંતર`)
  - SHA-256 cryptographic hashing: `sha256_hash` (`શા૨૫૬_હેશ`)
  - Trigonometry: `sine` (`સાઇન`), `cosine` (`કોસાઇન`), `tangent` (`ટેન્જન્ટ`), `arcsin` (`આર્કસાઇન`), `arccos` (`આર્કકોસ`), `arctan` (`આર્કટેન`)
  - Number theory & angles: `guru_tam` (`ગુરુ_તમ`), `laghu_tam` (`લઘુ_તમ`), `ansha_thi_radian` (`અંશ_થી_રેડિયન`), `radian_thi_ansha` (`રેડિયન_થી_અંશ`)
  - Matrix 2D math: `matrix_sarvalo` (`મેટ્રિક્સ_સરવાળો`), `matrix_gunakar` (`મેટ્રિક્સ_ગુણાકાર`)
  - Syntax extensions: Ternary conditional `? :`, compound assignments `+=`, `-=`, `*=`, `/=`, `%=`, modulo `%`, logical `&&`, `||`, and constant declarations with `achala` (`અચળ`) / `const`
  - System metadata: `bhasha_avrutti` (`ભાષા_આવૃત્તિ`), `platform_nam` (`પ્લેટફોર્મ_નામ`)

## 0.4.0

- Add syntax highlighting and starter snippets for major language additions:
  - Hard File System I/O: `file_vancho` (`ફાઇલ_વાંચો`), `file_lakho` (`ફાઇલ_લખો`), `file_umero` (`ફાઇલ_ઉમેરો`), `file_chhe` (`ફાઇલ_છે`), `file_kadho` / `file_hatao` (`ફાઇલ_કાઢો` / `ફાઇલ_હટાવો`), `file_kad` (`ફાઇલ_કદ`)
  - Dictionaries / Hash Maps: Dictionary literals `{ "key": value }`, `kosh` (`કોશ`), `shabdakosh` (`શબ્દકોશ`), `chavio` (`ચાવીઓ`), `mulyo` (`મૂલ્યો`), `dur_karo` (`દૂર_કરો`), dictionary key subscripting and assignment
  - Loop Control Statements: `atko` / `break` (`અટકો`), `chalu_rakho` / `aagal` / `continue` (`ચાલુ_રાખો` / `આગળ`) in `jya_sudhi` and `darek` loops
  - Native Date & Time Utilities: `samay` (`સમય`), `tarikh` (`તારીખ`), `varsh` (`વર્ષ`), `mahino` (`મહિનો`), `divas` (`દિવસ`), `kalak` (`કલાક`), `minute` (`મિનિટ`), `second` (`સેકન્ડ`), `shant` / `raah_juo` (`શાંત` / `રાહ_જુઓ`)
  - Error Recovery Mechanics: `prayatna` { ... } `pakdo` (err) { ... } (`પ્રયત્ન` ... `પકડો`), and error throwing with `phenko` (`ફેંકો`)


## 0.3.0

- Add syntax highlighting and starter snippets for all new built-ins across mathematics, lists, strings, system, and control:
  - Random numbers & seeding: `yadachhik` (`યાદચ્છિક`), `beej` (`બીજ`)
  - Math constants & utilities: `pi` (`પાઈ`), `e` (`ઈ`), `chihna` (`ચિહ્ન`), `laghuganak` (`લઘુગણક`)
  - Unicode & string functions: `akshar_kod` (`અક્ષર_કોડ`), `kod_thi_akshar` (`કોડ_થી_અક્ષર`), `dabe_kapo` (`ડાબે_કાપો`), `jamne_kapo` (`જમણે_કાપો`), `vibhaajan_pankti` (`વિભાજન_પંક્તિ`), `aksharo` (`અક્ષરો`), `samave_lakhan` (`સમાવે_લખાણ`)
  - List operations: `vistaro` (`વિસ્તારો`), `yadi_bharo` (`યાદી_ભરો`), `sarvalo_yadi` (`સરવાળો_યાદી`), `yadi_nyunatam` (`યાદી_ન્યૂનતમ`), `yadi_mahatam` (`યાદી_મહત્તમ`), `ganatari` (`ગણતરી`)
  - System & flow control: `paryavaran` (`પર્યાવરણ`), `bahar` (`બહાર`), `chakaso` (`ચકાસો`)

## 0.2.0

- Add syntax highlighting and starter snippets for list index search, list insertion, string padding, and value clamping built-ins:
  `sthan` (`સ્થાન`), `muko` (`મૂકો`), `dabe_bharo` (`ડાબે_ભરો`), `jamne_bharo` (`જમણે_ભરો`), and `sima` (`સીમા`).

## 0.1.9

- Add syntax highlighting and starter snippets for math rounding, string repeat, and list slicing built-ins:
  `gol` (`ગોળ`), `niche` (`નીચે`), `upar` (`ઉપર`), `punravartan` (`પુનરાવર્તન`), and `tukdo` (`ટુકડો`).

## 0.1.8

- Add syntax highlighting and starter snippets for string transformation and list membership built-ins:
  `badlo` (`બદલો`), `sharuat_sathe` (`શરૂઆત_સાથે`), `ant_sathe` (`અંત_સાથે`), and `samave_chhe` (`સમાવે_છે`).

## 0.1.7

- Add syntax highlighting and starter snippets for math and list built-ins:
  `saf` (`સાફ`), `ghat` (`ઘાત`), `mul` (`મૂળ`), and `gothvo` (`ગોઠવો`).

## 0.1.6

- Add syntax highlighting and starter snippets for list and string manipulation built-ins:
  `ultavo` (`ઉલટાવો`), `bhag` (`ભાગ`), and `jodo` (`જોડો`).

## 0.1.5

- Add syntax highlighting and starter snippets for list, string, and math built-ins:
  `kadho` (`કાઢો`), `peli_abcd` (`પહેલી_એબીસીડી`), `biji_abcd` (`બીજી_એબીસીડી`),
  `mahatam` (`મહત્તમ`), `nyunatam` (`ન્યૂનતમ`), and `dhan_mulya` (`ધન_મૂલ્ય`).

## 0.1.4

- Add syntax highlighting for sankhya, lakhan, prakar, and native
  Gujarati built-in functions સંખ્યા, લખાણ, પ્રકાર.

## 0.1.3

- Add brace-aware indentation and folding for code blocks.

## 0.1.2

- Add Gujarati and romanized starter snippets for programs, functions,
  conditionals, while loops, and for loops.

## 0.1.1

- Add the GujaratiLang website favicon as the extension icon.

## 0.1.0

- Add GujaratiLang language support for `.gj` files.
- Highlight Gujarati and romanized keywords, built-ins, comments, strings,
  numbers, operators, punctuation, and function calls.
- Configure comments, bracket matching, and automatic quote pairing.
