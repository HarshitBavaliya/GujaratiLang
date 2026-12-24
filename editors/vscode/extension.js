// Zero-dependency VS Code extension host for GujaratiLang (v6.0.0 Vidya-IDE v6 + Live F5 Vidya-DAP)
const vscode = require("vscode");
const { spawn } = require("child_process");

const BUILTIN_DOCS = [
  { name: "gguf_mmap_open", sig: "gguf_mmap_open(path)", doc: "Zero-copy OS mmap / CreateFileMappingA GGUF v2/v3 model loader." },
  { name: "gguf_q4_dot", sig: "gguf_q4_dot(weights, inputs)", doc: "4-bit quantized block dot product kernel with RMSE & scale telemetry." },
  { name: "gguf_q8_dot", sig: "gguf_q8_dot(weights, inputs)", doc: "8-bit quantized block dot product kernel." },
  { name: "ai_kv_cache_compact", sig: "ai_kv_cache_compact(cache_or_keys, keep_ratio_or_max)", doc: "Sliding sink + recent KV-cache compaction preserving prefix tokens." },
  { name: "ai_beam_sample", sig: "ai_beam_sample(logits, beam_width, temp)", doc: "Top-k beam search sampler returning sorted beams, logprobs, and entropy." },
  { name: "ai_speculative_step", sig: "ai_speculative_step(draft_tokens, target_tokens, opts)", doc: "Speculative decoding draft verification step returning acceptance rate and speedup." },
  { name: "ai_memory_graph_add", sig: "ai_memory_graph_add(sub, rel, obj, weight)", doc: "Add a weighted directed triple edge to the Sovereign AI agent memory graph." },
  { name: "ai_memory_graph_query", sig: "ai_memory_graph_query(entity, max_hops)", doc: "Query 1-hop/2-hop knowledge triples from the agent memory graph." },
  { name: "ai_guardrail_scan", sig: "ai_guardrail_scan(text, opts)", doc: "Prompt-injection, secret-leak, and unsafe-command guardrail scanner." },
  { name: "rag_hybrid_rerank", sig: "rag_hybrid_rerank(search_result, query, topk)", doc: "Second-stage Reciprocal Rank Fusion (RRF) + exact match RAG reranker." },
  { name: "hpixel_studio_init", sig: "hpixel_studio_init(dir, app_name)", doc: "Scaffold a reactive HPixel + GujaratiLang v6 fullstack studio workspace." },
  { name: "hpixel_watch_check", sig: "hpixel_watch_check(path, prev_mtime)", doc: "Inspect file modification timestamp for HPixel hot-reload." },
  { name: "hpixel_ws_broadcast", sig: "hpixel_ws_broadcast(store_name, delta)", doc: "Broadcast a reactive HPixel store delta frame over RFC 6455 /ws/hpixel." },
  { name: "gpu_vk_pipeline_build", sig: "gpu_vk_pipeline_build(shader_or_expr, opts)", doc: "Compile SPIR-V compute shader and build a Vulkan pipeline descriptor." },
  { name: "gpu_command_graph_create", sig: "gpu_command_graph_create(name)", doc: "Create a GPU compute DAG for dependency-ordered kernel execution." },
  { name: "gpu_command_graph_add", sig: "gpu_command_graph_add(graph, op, inputs, dep_node)", doc: "Append a kernel node (rms_norm, silu, softmax_pass, gelu) to a GPU DAG." },
  { name: "gpu_command_graph_exec", sig: "gpu_command_graph_exec(graph)", doc: "Execute all topological stages of a GPU compute DAG with automatic barriers." },
  { name: "vm_cluster_raft_append_tcp", sig: "vm_cluster_raft_append_tcp(cluster, key, val)", doc: "Append and commit a Raft log entry via framed APPEND_ENTRIES TCP loopback." },
  { name: "vm_cluster_snapshot_save", sig: "vm_cluster_snapshot_save(cluster, path)", doc: "Persist Raft term, leader, and replicated log snapshot to disk." },
  { name: "vm_cluster_snapshot_load", sig: "vm_cluster_snapshot_load(cluster, path)", doc: "Restore Raft log state from a saved snapshot file." },
  { name: "vm_cluster_heartbeat", sig: "vm_cluster_heartbeat(cluster, failed_node_idx)", doc: "Verify cluster quorum heartbeat and trigger instant leader re-election on failure." },
  { name: "vm_trace_record", sig: "vm_trace_record(label, iters)", doc: "Record Veg-VM v6 trace IR ops, loop specializations, and unified IC hit rate." },
  { name: "vm_memory_stats", sig: "vm_memory_stats()", doc: "Return Veg-VM v6 string/list/dict pool and GC arena memory telemetry." },
  { name: "win_wayland_portal_probe", sig: "win_wayland_portal_probe()", doc: "Probe xdg-desktop-portal, Win32 UIA/DXGI, and macOS Quartz capture capabilities." },
  { name: "hw_camera_frame_decode", sig: "hw_camera_frame_decode(format, width, height)", doc: "Decode YUYV422 camera frames to RGB888 sample pixels." },
  { name: "win_quartz_event_test", sig: "win_quartz_event_test(event_type, opts)", doc: "Non-intrusive cross-OS accessibility & Quartz input readiness test." },
  { name: "hw_usb_hid_report_parse", sig: "hw_usb_hid_report_parse(report_bytes_or_hex)", doc: "Parse USB HID descriptor/report packets into usage page, buttons, and dx/dy axes." },
  { name: "vm_chan_create", sig: "vm_chan_create(capacity, policy)", doc: "Create a thread-safe bounded Veg-VM channel ('drop_newest', 'drop_oldest', 'block', 'error')." },
  { name: "vm_supervisor_create", sig: "vm_supervisor_create(strategy, max_restarts)", doc: "Create an OTP-style Veg-VM actor supervision tree ('one_for_one' or 'all_for_one')." },
  { name: "dap_handle_packet", sig: "dap_handle_packet(session, request_json)", doc: "Process a Debug Adapter Protocol JSON-RPC request in Vidya-DAP." },
  { name: "gpu_compute_info", sig: "gpu_compute_info()", doc: "Probe Vulkan, DX12 Compute, and Metal drivers alongside DXGI adapter info." },
  { name: "gpu_matmul", sig: "gpu_matmul(a, b, m, k, n)", doc: "Execute dense matrix multiplication on GPU compute buffer/list." },
  { name: "win_uia_find", sig: "win_uia_find(window, query, opts)", doc: "Find a Windows child UI control by text or class name without screen coordinates." },
  { name: "hw_camera_snapshot", sig: "hw_camera_snapshot(cam_idx, out_bmp, opts)", doc: "Capture camera preview frame to 24-bit BMP." },
  { name: "vm_actor_spawn", sig: "vm_actor_spawn(name, source, init_msg)", doc: "Spawn a thread-isolated Veg-VM v5.5 actor with an initial mailbox message." },
  { name: "vm_actor_send", sig: "vm_actor_send(actor, msg)", doc: "Push a message into a Veg-VM actor mailbox." },
  { name: "vm_actor_run_pool", sig: "vm_actor_run_pool(actors, threads)", doc: "Execute Veg-VM actors concurrently across OS worker threads." },
  { name: "vm_actor_state", sig: "vm_actor_state(actor)", doc: "Inspect actor completion state, result, executed instructions, and stdout." },
  { name: "wasm_package_app", sig: "wasm_package_app(entry_or_src, out_dir, opts)", doc: "Compile and package a .gj app into app.wasm + ES6 loader.mjs + index.html + package.json." },
  { name: "dap_session_start", sig: "dap_session_start(source_or_path, breakpoints, opts)", doc: "Start a Vidya-DAP debugger session with RFC 6455 WebSocket/DevTools handshake." },
  { name: "dap_step", sig: "dap_step(session, action)", doc: "Step ('next' or 'continue') a Vidya-DAP session and emit a WebSocket stopped event frame." },
  { name: "dap_evaluate", sig: "dap_evaluate(session, expr)", doc: "Evaluate a variable or arithmetic expression in the paused Vidya-DAP frame." },
  { name: "android_package_project", sig: "android_package_project(app_name, entry_or_src, out_dir, opts)", doc: "Generate a 7-file Android Studio Gradle KTS + CMake + JNI NDK project bundle." },
  { name: "win_mouse_move", sig: "win_mouse_move(x, y, opts)", doc: "Move Windows cursor smoothly or instantaneously via SendInput / SetCursorPos." },
  { name: "win_mouse_click", sig: "win_mouse_click(button, clicks, opts)", doc: "Simulate left/right/middle mouse clicks via Win32 SendInput." },
  { name: "win_key_combo", sig: "win_key_combo(keys, opts)", doc: "Press and release a hotkey combination (e.g. ['ctrl', 'c']) via Win32 SendInput." },
  { name: "win_type_text", sig: "win_type_text(text, opts)", doc: "Type arbitrary UTF-8/Unicode text into the active Windows application via KEYEVENTF_UNICODE." },
  { name: "ffi_win32_call", sig: "ffi_win32_call(dll, func, ret_type, arg_types, arg_vals)", doc: "Universal Win32/C-ABI FFI call supporting up to 8 typed arguments (i32/i64/ptr/cstr/wstr)." },
  { name: "hw_serial_open", sig: "hw_serial_open(port, baud, opts)", doc: "Open a Windows COMx UART/Arduino serial port or loopback channel." },
  { name: "hw_scan_all", sig: "hw_scan_all()", doc: "Census GPUs (DXGI), monitors, disks, serial ports, USB, HID, cameras, printers, audio, and Bluetooth." },
  { name: "gguf_write_model", sig: "gguf_write_model(path, opts)", doc: "Write a real GGUF v3 model file with tokenizer.ggml.tokens and F32/Q8_0 tensors." },
  { name: "gguf_load_model", sig: "gguf_load_model(path)", doc: "Satya-GGUF v4 loader extracting Llama/Qwen/Gemma architecture, BPE vocab, and weights." },
  { name: "gguf_kv_infer", sig: "gguf_kv_infer(model, prompt, opts)", doc: "Satya-GGUF v4 autoregressive KV-cache attention decoder returning generated text." },
  { name: "llm_serve_sse_step", sig: "llm_serve_sse_step(model, prompt, port, opts)", doc: "Stream OpenAI-compatible SSE chat completions powered by Satya-GGUF v4." },
  { name: "sarthi_mic_capture", sig: "sarthi_mic_capture(duration_ms, opts)", doc: "S.A.R.T.H.I. v2 PCM microphone capture with RMS/ZCR Voice Activity Detection (VAD)." },
  { name: "sarthi_vision_analyze", sig: "sarthi_vision_analyze(target, opts)", doc: "S.A.R.T.H.I. v2 GDI/headless desktop capture and UI region edge analysis." },
  { name: "sarthi_agent_loop", sig: "sarthi_agent_loop(goal, opts)", doc: "S.A.R.T.H.I. v2 Sense-Plan-Guard-Act-Verify autonomous desktop automation loop." },
  { name: "api_generate_tests", sig: "api_generate_tests(openapi_spec, opts)", doc: "HPApiClient v2 OpenAPI 3.x CI test collection generator." },
  { name: "api_live_suite", sig: "api_live_suite(target, protocol, opts)", doc: "HPApiClient v2 multi-protocol WebSocket/gRPC/GraphQL live test runner." },
  { name: "api_sync_encrypt", sig: "api_sync_encrypt(data, secret, opts)", doc: "HPApiClient v2 Vajra-HTTPS post-quantum encrypted workspace sync." },
  { name: "vm_run", sig: "vm_run(source)", doc: "Compile and run GujaratiLang code on Veg-VM v5 (lists, dicts, classes, closures)." },
  { name: "vm_compile", sig: "vm_compile(source)", doc: "Compile GujaratiLang source into Veg-VM bytecode." },
  { name: "vm_exec", sig: "vm_exec(bytecode)", doc: "Execute Veg-VM bytecode and return result + timing telemetry." },
  { name: "vm_status", sig: "vm_status()", doc: "Return Veg-VM v5 runtime engine capabilities." },
  { name: "vm_disasm", sig: "vm_disasm(target)", doc: "Disassemble Veg-VM bytecode or .gjbc binary." },
  { name: "aot_transpile_c", sig: "aot_transpile_c(source_or_path, out_c_path)", doc: "Transpile GujaratiLang + stdlib (canvas, physics, http, pq_https) into standalone C99." },
  { name: "aot_compile_native", sig: "aot_compile_native(source_or_path, out_exe_path, opts)", doc: "Compile GujaratiLang + full stdlib into a standalone native executable." },
  { name: "lsp_signature_help", sig: "lsp_signature_help(symbol_or_call)", doc: "Vidya-LSP signature help and active parameter metadata." },
  { name: "lsp_goto_definition", sig: "lsp_goto_definition(source, symbol)", doc: "Vidya-LSP go-to-definition resolver for functions, classes, and variables." },
  { name: "canvas_create", sig: "canvas_create(width, height)", doc: "Create an RGBA framebuffer canvas for 2D/3D rendering." },
  { name: "canvas_clear", sig: "canvas_clear(canvas_id, hex_or_rgb)", doc: "Fill the entire canvas with a background color." },
  { name: "canvas_fill_rect", sig: "canvas_fill_rect(canvas_id, x, y, w, h, rgb)", doc: "Draw a filled rectangle onto the canvas." },
  { name: "canvas_save_bmp", sig: "canvas_save_bmp(canvas_id, path)", doc: "Export canvas framebuffer to a 24-bit BMP image." },
  { name: "physics_world", sig: "physics_world(gravity_y)", doc: "Create a Gati v2 rigid-body 2D physics world." },
  { name: "physics_body", sig: "physics_body(world_id, type, x, y, w, h)", doc: "Add a dynamic, static, or platform rigid body." },
  { name: "physics_step", sig: "physics_step(world_id, dt)", doc: "Advance Gati v2 physics simulation by dt seconds." },
  { name: "http_get", sig: "http_get(url, headers)", doc: "Execute a synchronous HTTP GET request." },
  { name: "http_post", sig: "http_post(url, body, headers)", doc: "Execute a synchronous HTTP POST request." },
  { name: "pq_https_handshake", sig: "pq_https_handshake(suite, peer_id)", doc: "Perform Vajra-HTTPS hybrid X25519 + ML-KEM post-quantum handshake." },
  { name: "pq_https_seal", sig: "pq_https_seal(session, plaintext)", doc: "Seal payload using SHA256-CTR AEAD + ML-DSA-65 signature." },
  { name: "pq_https_open", sig: "pq_https_open(session, envelope)", doc: "Verify signature and decrypt Vajra-HTTPS envelope." },
  { name: "pq_https_verify", sig: "pq_https_verify(session, envelope)", doc: "Verify Vajra-HTTPS ML-DSA-65 + HMAC envelope integrity." },
  { name: "ws_serve", sig: "ws_serve(port, opts)", doc: "Tarang-WS v2 RFC 6455 WebSocket server." },
  { name: "ws_connect", sig: "ws_connect(url, opts)", doc: "Tarang-WS v2 RFC 6455 WebSocket client handshake." },
  { name: "ws_send", sig: "ws_send(socket, message)", doc: "Send a framed RFC 6455 WebSocket message." },
  { name: "ws_recv", sig: "ws_recv(socket, timeout_ms)", doc: "Receive a framed RFC 6455 WebSocket message." },
  { name: "ub_serve_multi", sig: "ub_serve_multi(port, opts)", doc: "Underbash 3D persistent multi-route HTTP + /ws/coop server." },
  { name: "ub_studio_export", sig: "ub_studio_export(arena_opts, out_html)", doc: "Export interactive Underbash 3D Studio HTML5 editor." },
  { name: "wasm_compile_game", sig: "wasm_compile_game(source, out_wasm)", doc: "Veg-WASM compiler emitting standalone .wasm game binaries." },
  { name: "pathfind_astar", sig: "pathfind_astar(grid, start_xy, goal_xy, opts)", doc: "Khel-AI pure C99 A* grid pathfinder." },
  { name: "khel3d_add_quad", sig: "khel3d_add_quad(scene, sprite_id, opts)", doc: "Khel-3D perspective textured quad primitive." },
  { name: "sarthi_goal_plan", sig: "sarthi_goal_plan(goal_text, context_dict)", doc: "S.A.R.T.H.I. neuro-symbolic autonomous goal planner." },
  { name: "api_load_bench", sig: "api_load_bench(url, total_reqs, concurrency)", doc: "Vega-Doot parallel API load benchmarker returning p50/p95/p99 and RPS." },
  { name: "api_run_collection", sig: "api_run_collection(collection_json)", doc: "Vega-Doot CI runner executing request suites with assertions." },
  { name: "gguf_run_forward", sig: "gguf_run_forward(path, input_vec, quant)", doc: "Satya-GGUF binary GGUF forward pass (F32, Q8_0, Q4_0)." },
  { name: "blender_prompt_to_scene", sig: "blender_prompt_to_scene(prompt, fps, sec)", doc: "Chalachitra zero-UI prompt-to-Blender 3D animation scene generator." },
  { name: "vm_cluster_start", sig: "vm_cluster_start(host, port, opts)", doc: "Start a distributed Veg-VM actor cluster coordinator over TCP." },
  { name: "vm_actor_remote_send", sig: "vm_actor_remote_send(cluster, actor, msg, opts)", doc: "Send a framed message to a remote clustered Veg-VM actor with automatic node failover." },
  { name: "vm_profile_start", sig: "vm_profile_start()", doc: "Start recording Veg-VM opcode histogram, instruction counts, and inline cache hits." },
  { name: "vm_profile_report", sig: "vm_profile_report(out_json_path)", doc: "Return Veg-VM profiling report and optionally export JSON flame metrics." },
  { name: "gpu_shader_compile_spirv", sig: "gpu_shader_compile_spirv(expr, opts)", doc: "Compile a compute kernel expression directly into a validated SPIR-V 1.0 binary module." },
  { name: "gpu_dispatch_kernel", sig: "gpu_dispatch_kernel(pipeline, buffers, workgroups, out_buf)", doc: "Dispatch a compiled SPIR-V GPU compute pipeline across workgroups." },
  { name: "hw_rpa_capabilities", sig: "hw_rpa_capabilities()", doc: "Inspect Win32 SendInput/UIA, Linux X11/XTest/Wayland, and macOS Quartz/AX RPA readiness." },
  { name: "hw_camera_stream_step", sig: "hw_camera_stream_step(camera_index, opts)", doc: "Advance live camera frame stream capture and emit RGB sample/checksum." },
  { name: "rag_chunk_document", sig: "rag_chunk_document(text, chunk_size, overlap)", doc: "Split document text into overlapping chunks for Hybrid RAG indexing." },
  { name: "rag_hybrid_search", sig: "rag_hybrid_search(index, query, top_k)", doc: "Execute fused BM25 + cosine vector hybrid retrieval over indexed documents." },
  { name: "ai_agent_create", sig: "ai_agent_create(name, tools, opts)", doc: "Create a stateful multi-turn GujaratiLang AI tool-calling agent." },
  { name: "ai_chat_serve", sig: "ai_chat_serve(port, opts)", doc: "Serve live OpenAI-compatible /v1/chat/completions + SSE streaming over HTTP." },
  { name: "ai_attention_step", sig: "ai_attention_step(q, k, v, dim)", doc: "Execute scaled dot-product attention over query, key, and value tensors." },
  { name: "hpixel_parse_meta", sig: "hpixel_parse_meta(hp_source_or_path)", doc: "Extract component, state, derived, store, router, and resource metadata from HPixel (.hp) code." },
  { name: "hpixel_serve", sig: "hpixel_serve(port, dist_dir, opts)", doc: "Serve HPixel SPA static bundles, persistent JSON RPC, and live AI SSE streams." },
  { name: "vm_cluster_elect", sig: "vm_cluster_elect(cluster)", doc: "Run a majority-quorum Raft leader election across live cluster nodes." },
  { name: "vm_cluster_replicate", sig: "vm_cluster_replicate(cluster, key, value)", doc: "Append and commit a replicated Raft log entry across live follower nodes." },
  { name: "gpu_vulkan_caps", sig: "gpu_vulkan_caps()", doc: "Probe live Vulkan compute ICD entry points (vkCreateShaderModule, vkCreateComputePipelines, vkQueueSubmit)." },
  { name: "win_wayland_caps", sig: "win_wayland_caps()", doc: "Inspect Wayland/AT-SPI, macOS Quartz events, and Win32 UIA automation readiness." },
  { name: "hw_camera_probe", sig: "hw_camera_probe()", doc: "Probe Media Foundation, Linux V4L2, and macOS AVFoundation camera drivers." }
];

const KEYWORDS = [
  "start", "end", "print", "if", "else", "while", "for", "in", "function", "fn", "return", "class", "constructor", "new", "this", "self", "true", "false", "null",
  "aavo", "aavjo", "chhapo", "lakho", "jo", "nahitar", "jya_sudhi", "darek", "ma", "kary", "parat", "varg", "rachna", "navu", "a_pote", "sachu", "khotu", "khali",
  "આવો", "આવજો", "છાપો", "લખો", "જો", "નહિતર", "જ્યાં_સુધી", "દરેક", "માં", "કાર્ય", "પરત", "વર્ગ", "રચના", "નવું", "આ_પોતે", "સાચું", "ખોટું", "ખાલી"
];

function extractSymbolsFromText(text) {
  const syms = [];
  const lines = text.split(/\r?\n/);
  lines.forEach((line, idx) => {
    const fnMatch = line.match(/^\s*(?:kary|function|fn|કાર્ય)\s+([A-Za-z0-9_\u0A80-\u0AFF]+)\s*\(([^)]*)\)/);
    if (fnMatch) {
      syms.push({
        name: fnMatch[1],
        params: fnMatch[2].trim(),
        kind: "function",
        line: idx,
        col: line.indexOf(fnMatch[1])
      });
      return;
    }
    const clsMatch = line.match(/^\s*(?:varg|class|વર્ગ)\s+([A-Za-z0-9_\u0A80-\u0AFF]+)/);
    if (clsMatch) {
      syms.push({
        name: clsMatch[1],
        params: "",
        kind: "class",
        line: idx,
        col: line.indexOf(clsMatch[1])
      });
      return;
    }
    const varMatch = line.match(/^\s*([A-Za-z_\u0A80-\u0AFF][A-Za-z0-9_\u0A80-\u0AFF]*)\s*=[^=]/);
    if (varMatch && !KEYWORDS.includes(varMatch[1])) {
      syms.push({
        name: varMatch[1],
        params: "",
        kind: "variable",
        line: idx,
        col: line.indexOf(varMatch[1])
      });
    }
  });
  return syms;
}

function collectDiagnostics(doc) {
  const text = doc.getText();
  const diags = [];
  const lines = text.split(/\r?\n/);
  let braces = 0;
  let parens = 0;
  let brackets = 0;

  lines.forEach((line, idx) => {
    let inStr = false;
    for (let i = 0; i < line.length; i++) {
      const ch = line[i];
      if (inStr) {
        if (ch === "\\" && i + 1 < line.length) { i++; continue; }
        if (ch === "\"") inStr = false;
        continue;
      }
      if (ch === "/" && line[i + 1] === "/") break;
      if (ch === "\"") { inStr = true; continue; }
      if (ch === "{") braces++;
      else if (ch === "}") {
        braces--;
        if (braces < 0) {
          diags.push(new vscode.Diagnostic(new vscode.Range(idx, i, idx, i + 1), "Unexpected closing brace '}'", vscode.DiagnosticSeverity.Error));
          braces = 0;
        }
      } else if (ch === "(") parens++;
      else if (ch === ")") {
        parens--;
        if (parens < 0) {
          diags.push(new vscode.Diagnostic(new vscode.Range(idx, i, idx, i + 1), "Unexpected closing parenthesis ')'", vscode.DiagnosticSeverity.Error));
          parens = 0;
        }
      } else if (ch === "[") brackets++;
      else if (ch === "]") {
        brackets--;
        if (brackets < 0) {
          diags.push(new vscode.Diagnostic(new vscode.Range(idx, i, idx, i + 1), "Unexpected closing bracket ']'", vscode.DiagnosticSeverity.Error));
          brackets = 0;
        }
      }
    }
    if (inStr) {
      diags.push(new vscode.Diagnostic(new vscode.Range(idx, 0, idx, line.length), "Unterminated string literal", vscode.DiagnosticSeverity.Error));
    }
  });
  const last = Math.max(0, lines.length - 1);
  const lastLen = (lines[last] || "").length;
  if (braces > 0) diags.push(new vscode.Diagnostic(new vscode.Range(last, 0, last, lastLen), "Unclosed '{' block", vscode.DiagnosticSeverity.Error));
  if (parens > 0) diags.push(new vscode.Diagnostic(new vscode.Range(last, 0, last, lastLen), "Unclosed '(' group", vscode.DiagnosticSeverity.Error));
  if (brackets > 0) diags.push(new vscode.Diagnostic(new vscode.Range(last, 0, last, lastLen), "Unclosed '[' list", vscode.DiagnosticSeverity.Error));
  return diags;
}

function probeVidyaLsp() {
  try {
    const proc = spawn("gujarati", ["vidya:lsp", "--check"], { shell: true });
    proc.on("error", () => {});
  } catch (_) {}
}

function activate(context) {
  const diagnostics = vscode.languages.createDiagnosticCollection("gujarati");
  context.subscriptions.push(diagnostics);

  const validateDoc = (doc) => {
    if (!doc || doc.languageId !== "gujarati") return;
    diagnostics.set(doc.uri, collectDiagnostics(doc));
  };

  context.subscriptions.push(
    vscode.workspace.onDidOpenTextDocument(validateDoc),
    vscode.workspace.onDidChangeTextDocument((e) => validateDoc(e.document)),

    vscode.languages.registerDocumentSymbolProvider("gujarati", {
      provideDocumentSymbols(doc) {
        return extractSymbolsFromText(doc.getText())
          .filter((s) => s.kind === "function" || s.kind === "class")
          .map((s) => {
            const lineLen = doc.lineAt(s.line).text.length;
            const range = new vscode.Range(s.line, 0, s.line, lineLen);
            return new vscode.DocumentSymbol(
              s.name,
              s.kind,
              s.kind === "class" ? vscode.SymbolKind.Class : vscode.SymbolKind.Function,
              range,
              range
            );
          });
      }
    }),

    vscode.languages.registerCompletionItemProvider(
      "gujarati",
      {
        provideCompletionItems(doc) {
          const items = [];
          for (const kw of KEYWORDS) {
            const it = new vscode.CompletionItem(kw, vscode.CompletionItemKind.Keyword);
            items.push(it);
          }
          for (const b of BUILTIN_DOCS) {
            const it = new vscode.CompletionItem(b.name, vscode.CompletionItemKind.Function);
            it.detail = b.sig;
            it.documentation = new vscode.MarkdownString(b.doc);
            items.push(it);
          }
          const seen = new Set();
          for (const sym of extractSymbolsFromText(doc.getText())) {
            if (seen.has(sym.name)) continue;
            seen.add(sym.name);
            const kind = sym.kind === "class"
              ? vscode.CompletionItemKind.Class
              : (sym.kind === "function" ? vscode.CompletionItemKind.Function : vscode.CompletionItemKind.Variable);
            const it = new vscode.CompletionItem(sym.name, kind);
            it.detail = sym.kind === "function" ? `${sym.name}(${sym.params})` : sym.kind;
            items.push(it);
          }
          return items;
        }
      },
      ".",
      "_"
    ),

    vscode.languages.registerSignatureHelpProvider(
      "gujarati",
      {
        provideSignatureHelp(doc, pos) {
          const linePrefix = doc.lineAt(pos.line).text.slice(0, pos.character);
          const openIdx = linePrefix.lastIndexOf("(");
          if (openIdx < 0) return null;
          const before = linePrefix.slice(0, openIdx).trimEnd();
          const nameMatch = before.match(/([A-Za-z0-9_\u0A80-\u0AFF]+)$/);
          if (!nameMatch) return null;
          const fnName = nameMatch[1];
          const argSegment = linePrefix.slice(openIdx + 1);
          const activeParam = (argSegment.match(/,/g) || []).length;

          let sigLabel = null;
          let docText = "";
          const builtin = BUILTIN_DOCS.find((b) => b.name === fnName);
          if (builtin) {
            sigLabel = builtin.sig;
            docText = builtin.doc;
          } else {
            const userSym = extractSymbolsFromText(doc.getText()).find((s) => s.kind === "function" && s.name === fnName);
            if (userSym) {
              sigLabel = `${userSym.name}(${userSym.params})`;
              docText = "User-defined GujaratiLang function.";
            }
          }
          if (!sigLabel) return null;

          const sigInfo = new vscode.SignatureInformation(sigLabel, docText);
          const lp = sigLabel.indexOf("(");
          const rp = sigLabel.lastIndexOf(")");
          if (lp >= 0 && rp > lp + 1) {
            sigInfo.parameters = sigLabel
              .slice(lp + 1, rp)
              .split(",")
              .map((p) => new vscode.ParameterInformation(p.trim()));
          }
          const help = new vscode.SignatureHelp();
          help.signatures = [sigInfo];
          help.activeSignature = 0;
          help.activeParameter = Math.min(activeParam, Math.max(0, (sigInfo.parameters || []).length - 1));
          return help;
        }
      },
      "(",
      ","
    ),

    vscode.languages.registerDefinitionProvider("gujarati", {
      provideDefinition(doc, pos) {
        const range = doc.getWordRangeAtPosition(pos, /[A-Za-z0-9_\u0A80-\u0AFF]+/);
        if (!range) return null;
        const word = doc.getText(range);
        const sym = extractSymbolsFromText(doc.getText()).find((s) => s.name === word);
        if (!sym) return null;
        const start = new vscode.Position(sym.line, Math.max(0, sym.col));
        const end = new vscode.Position(sym.line, Math.max(0, sym.col) + word.length);
        return new vscode.Location(doc.uri, new vscode.Range(start, end));
      }
    }),

    vscode.languages.registerHoverProvider("gujarati", {
      provideHover(doc, pos) {
        const range = doc.getWordRangeAtPosition(pos, /[A-Za-z0-9_\u0A80-\u0AFF]+/);
        if (!range) return null;
        const word = doc.getText(range);
        const builtin = BUILTIN_DOCS.find((b) => b.name === word);
        if (builtin) {
          return new vscode.Hover(new vscode.MarkdownString(`**\`${builtin.sig}\`**\n\n${builtin.doc}`));
        }
        const userSym = extractSymbolsFromText(doc.getText()).find((s) => s.name === word);
        if (userSym) {
          const sig = userSym.kind === "function" ? `${userSym.name}(${userSym.params})` : `${userSym.kind} ${userSym.name}`;
          return new vscode.Hover(new vscode.MarkdownString(`\`${sig}\` *(line ${userSym.line + 1})*`));
        }
        return null;
      }
    })
  );

  vscode.workspace.textDocuments.forEach(validateDoc);
  probeVidyaLsp();

  if (vscode.debug && typeof vscode.debug.registerDebugAdapterDescriptorFactory === "function") {
    context.subscriptions.push(
      vscode.debug.registerDebugAdapterDescriptorFactory("gujarati", {
        createDebugAdapterDescriptor(session) {
          const prog = (session && session.configuration && session.configuration.program) || "";
          return new vscode.DebugAdapterExecutable("gujarati", ["vidya:dap", prog, "0", "--stdio"]);
        }
      })
    );
    context.subscriptions.push(
      vscode.workspace.onDidSaveTextDocument((doc) => {
        if (doc && doc.languageId === "gujarati" && vscode.debug.activeDebugSession && vscode.debug.activeDebugSession.type === "gujarati") {
          vscode.debug.activeDebugSession.customRequest("reload", { source: doc.uri.fsPath }).catch(() => {});
        }
      })
    );
  }
}

function deactivate() {}

module.exports = { activate, deactivate };
