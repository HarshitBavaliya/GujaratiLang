# Game Development in GujaratiLang (`v5.2.0` — *Khel-Net, Veg-WASM & Khel-Jivant*)

GujaratiLang `v5.2.0` builds on `Khel-Jivant` with **Tarang-WS v2** RFC 6455 WebSockets, **Underbash 3D Online Co-op & Persistent Backend** (`ub_serve_multi`, `gujarati underbash:studio`), **Veg-WASM** (`.gj` -> `.wasm` Game Compiler), **Veg-VM v4** (`OP_CALL_BUILTIN` native fast path), **Linux X11 (`dlopen`) / macOS Window & `aplay`/`afplay` Audio Parity**, textured **Khel-3D Quads**, and **Khel-AI** A* grid pathfinding.

All built-ins support **English**, **Romanized Gujarati**, and **Native Gujarati Unicode** interchangeably.

---

## 1. Quick Start (`gujarati new`)

```powershell
gujarati kit:game-2d my_arcade
gujarati .\my_arcade\main.gj

gujarati kit:game-rpg my_rpg
gujarati kit:game-3d my_3d_game
gujarati kit:game-multi my_arena
gujarati kit:underbash my_underbash_mod
gujarati kit:ws-coop my_ws_coop
gujarati kit:wasm-game my_wasm_game
```

Bundle any 2D game into a playable single-file HTML5 Canvas + WebAudio or standalone `.wasm` web game:

```powershell
gujarati game:bundle .\my_arcade\main.gj .\my_arcade\game.html "Sky Arcade"
gujarati wasm:game .\my_arcade\main.gj .\my_arcade\wasm_game.html "Sky Arcade WASM"
gujarati underbash:studio .\my_arena\underbash_studio.html
```

---

## 2. Engine Modules

### Phase 1 — `Khel-Window` (Native Win32 Window, Input & Frame Loop)
- `game_window_open(title, width, height [, opts])` / `khel_bari_kholo` / `ખેલ_બારી_ખોલો` (`{"headless": 1}` for CI/headless tests)
- `game_window_present(win, canvas)` / `khel_pardo_batavo` / `ખેલ_પડદો_બતાવો`
- `game_poll_events(win)` / `khel_ghatna_lo` / `ખેલ_ઘટના_લો`
- `game_window_close(win)` / `khel_bari_bandh` / `ખેલ_બારી_બંધ`
- `input_key_down(key)`, `input_key_pressed(key)`, `input_inject_key(key, down)`, `input_mouse_state()`
- `time_delta()`, `time_sleep_ms(ms)`

### Phase 2 — `Khel-2D` (Sprites, Tilemaps, Camera, Text & Particles)
- `canvas_clear(canvas, hex)` / `kenvas_saf_karo` / `કેનવાસ_સાફ_કરો`
- `sprite_create(w, h, hex_or_rows [, palette])` / `chitra_patra_banavo` / `ચિત્ર_પાત્ર_બનાવો`
- `sprite_load_bmp(path)` / `chitra_bmp_lavo` / `ચિત્ર_બીએમપી_લાવો`
- `canvas_blit(canvas, sprite, x, y [, opts])` (`flip_x`, `flip_y`, `scale`, `camera`)
- `tilemap_create(tile_w, tile_h, rows, palette)` & `tilemap_draw(canvas, tilemap [, cam])`
- `camera_create(x, y, w, h)`, `camera_follow(cam, tx, ty, map_w, map_h)`, `camera_shake(cam, intensity, dur)`
- `particle_emit(x, y, count, opts)` & `particle_step(canvas, dt [, cam])`

### Phase 3 — `Gati v2` Physics & `Niyantran v2` ECS
- `physics_world(gx, gy)` / `gati2_vishva` / `ગતિ૨_વિશ્વ`
- `physics_body(world, opts)` (`kind`: `"dynamic"`, `"static"`, `"platform"` one-way + bumpable from below)
- `physics_step(world, dt)` -> returns `{bodies_updated, collisions, bumped_ids, grounded_ids}`
- `physics_body_get(world, id)`, `physics_body_set(world, id, patch)`, `physics_collide(a, b)`
- `ecs_create()`, `ecs_spawn(world, dict)`, `ecs_get(world, id)`, `ecs_set(world, id, patch)`, `ecs_find(world, keys)`, `ecs_destroy(world, id)`

### Phase 4 — `Dhwani-SFX` & `Khel-Web`
- `sfx_play(preset_or_opts [, wav_path_or_live])` (`"jump"`, `"bump"`, `"coin"`, `"hit"`, `"laser"`, `"explosion"`, `"powerup"`, `"boss_hit"`)
- `sfx_mix_wav(events, out_path)`
- `game_bundle_html(src_or_path, out_html [, title])`

### Phase 5 — `Khel-3D` Software Rasterizer & `Chalachitra` Sprite-Sheet Bridge
- `khel3d_add_mesh(scene, prim_or_mesh, opts)` (`"cube"`, `"pyramid"`, `"plane"`, `pos`, `rot`, `scale`, `color`)
- `khel3d_render_canvas(scene, canvas [, opts])` (perspective Z-buffered flat shading or `"wireframe": 1`)
- `blender_export_spritesheet(scene, obj_name, out_dir, frames)`

### Phase 7 — `Underbash-Setu` (Underbash 3D Engine & Live Runtime Bridge)
Built for [Underbash 3D](https://underbash.hp-square.com/) (`960x580` Sky-Kingdom arena, `Aria` & `Kael` co-op, Boss Mogra, Daily runs, Vault `[MODIFIED]` tag):
- `ub_arena_create(id, name, opts)` / `underbash_akhaado_banavo` / `અંડરબેશ_અખાડો_બનાવો`
- `ub_export_levels_js(arenas, out_path)` / `underbash_levels_nikas` / `અંડરબેશ_લેવલ્સ_નિકાસ`
- `ub_daily_seed(date_str)` / `underbash_daini_beej` / `અંડરબેશ_દૈનિક_બીજ`
- `ub_replay_verify(replay_dict)` / `underbash_replay_tapas` / `અંડરબેશ_રીપ્લે_તપાસ`
- `ub_serve_once(port, state_opts)` / `underbash_seva` / `અંડરબેશ_સેવા` (live `/api/health`, `/api/leaderboard`, `/api/progress/save`, `/levels.json` with CORS)
- `ub_coop_sync(room_code, player_state)` / `underbash_sahayog_sync` / `અંડરબેશ_સહયોગ_સિંક`

CLI commands:
- `gujarati underbash:serve <port> [--once|--listen]`
- `gujarati underbash:export <arenas.gj> <levels.js>`
- `gujarati underbash:verify <replay.json>`
- `gujarati underbash:studio [out.html]`

### Phase 8 (`v5.2.0`) — `Tarang-WS v2`, `Veg-WASM`, `Khel-AI`, Textured Quads & Multi-Route Co-op
- **RFC 6455 WebSockets (`Tarang-WS v2`)**: `ws_accept_key`, `ws_frame_encode`, `ws_frame_decode`, `ws_serve`, `ws_accept`, `ws_connect`, `ws_send`, `ws_recv`, `ws_close` (`tarang_ws2_*` / `તરંગ_ડબલ્યુએસ૨_*`).
- **Underbash Online Co-op & Studio**: `ub_serve_multi(port, opts)` (persistent JSON backend at `/api/health`, `/api/auth/register`, `/api/auth/login`, `/api/progress/save`, `/api/progress/load`, `/api/leaderboard`, `/levels.json`, plus `/ws/coop`), `ub_server_stop`, `ub_backend_dispatch`, `ub_studio_export(out_path)`.
- **Veg-WASM `.gj` -> `.wasm` Compiler**: `wasm_compile_game(src_or_path, out_wasm [, title])`, `wasm_game_bundle(src_or_path, out_html [, title])`, CLI `gujarati wasm:game`.
- **Veg-VM v4 Native Dispatch**: `VEG_OP_CALL_BUILTIN` compiles inner-loop math/physics/canvas calls (`abs`, `sqrt`, `sin`, `cos`, `min`, `max`, `clamp`, `floor`, `ceil`, `pow`, `time_delta`, `input_key_down`, `aabb_overlap`, `canvas_clear`, `canvas_fill_rect`) to native VM opcodes.
- **Khel-AI, Textured Quads & Platform Info**: `pathfind_astar(grid, sx, sy, gx, gy)` (`khel_ai_path_shodh` / `ખેલ_એઆઈ_પથ_શોધ`), `khel3d_add_quad`, `khel3d_set_texture`, and `game_platform_info()` (reports Win32 / `x11_dlopen` / `macos_headless` / `aplay` / `afplay` backend status).
