# 🎬 Chalachitra (ચલચિત્ર) — Zero-UI Code-to-Blender 3D Animation & Video Studio

**Don't know how to use Blender's 3D viewport, timeline, nodes, or render menus?**  
With **GujaratiLang v4.9.0 (`Chalachitra`)**, you never need to touch Blender's UI manually. Write a few lines of simple GujaratiLang (in **English, Romanized Gujarati, or Native Gujarati script**), or describe your animation in plain text, and GujaratiLang automatically generates a complete self-contained **Blender Python (`bpy`)** studio script + 1-command `.mp4` render!

---

## ⚡ Step 1: 3-Line Prompt-to-3D Video (Zero Knowledge Required)

Create `my_3d.gj`:

```gj
start
scene = blender_prompt_to_scene("Spinning golden cube with orbiting blue sphere", 30, 4);
out = blender_export_script(scene, "my_scene.py", "my_video.mp4");
print "Generated Blender script: " + out["script_path"] + " -> " + out["output_mp4"];
end
```

Or in **Native Gujarati**:

```gj
આવો
દ્રશ્ય = ચલચિત્ર_વાક્ય_દ્રશ્ય("Spinning golden cube with orbiting blue sphere", 30, 4);
નિકાસ = ચલચિત્ર_સ્ક્રિપ્ટ_નિકાસ(દ્રશ્ય, "my_scene.py", "my_video.mp4");
છાપો નિકાસ["script_path"];
આવજો
```

Run it:
```bash
gujarati my_3d.gj
```

---

## 🛠️ Step 2: Run Inside Blender (Two Easy Ways)

### Option A: 1-Command Headless Video Render (Terminal)
```bash
gujarati blender:check
gujarati blender:render my_scene.py my_video.mp4
```
GujaratiLang invokes `blender --background --python "my_scene.py"` and renders `my_video.mp4` automatically (H.264 MP4, 30 FPS, 1280×720, PBR Metallic materials, SUN + AREA lighting, and tracked camera).

### Option B: Inside Blender App
1. Open Blender.
2. Click the **Scripting** tab at the top.
3. Click **Open** -> pick `my_scene.py` -> press **Run Script** (`Alt+P`).
4. Press **Space** in the 3D Viewport to preview the animation live, or press `Ctrl+F12` (**Render -> Render Animation**) to export `my_video.mp4`.

---

## 🎨 Custom 3D Objects, Presets & Camera Control

You can also compose custom multi-object 3D animations step by step:

```gj
start
// 1. Create 1080p 60fps 3-second studio scene
scene = blender_scene_create("ProductReveal", 60, 180, 1920, 1080);

// 2. Add studio stage + hero objects (shapes: cube, sphere, cylinder, cone, torus, plane)
blender_add_object(scene, "plane", "Floor", 0, 0, -1, "white");
blender_add_object(scene, "torus", "GoldRing", 0, 0, 1, "gold");
blender_add_object(scene, "sphere", "CyanOrb", 3.5, 0, 1.2, "#06b6d4");

// 3. Apply one-line animation presets ("spin", "orbit", "bounce", "pulse")
blender_animate_preset(scene, "GoldRing", "spin", 1, 180);
blender_animate_preset(scene, "CyanOrb", "orbit", 1, 180);

// 4. Add manual keyframes anytime
blender_animate_keyframe(scene, "GoldRing", 90, "location", 0, 0, 2.2);

// 5. Point tracked camera at your hero object
blender_camera_track(scene, 9, -9, 5, "GoldRing");

// 6. Export standalone bpy script + MP4 configuration
blender_export_script(scene, "reveal.py", "reveal.mp4");
end
```

---

## 🚀 Instant Project Scaffolding
Generate a ready-to-run Chalachitra project folder in one command:
```bash
gujarati kit:blender my_3d_studio
cd my_3d_studio
gujarati main.gj
```

---

## What's New in Chalachitra v2 (GujaratiLang v5.0.0)

`v5.0.0` expands Chalachitra with pro 3D typography, orbital cinematography, Cycles/EEVEE Next engine selection, audio-reactive animation keyframes, and automatic host `blender.exe` / `/Applications/Blender.app` discovery:

- `blender_add_text3d(scene, text, extrude)` / `chalachitra_akshar3d` / `ચલચિત્ર_અક્ષર3ડી` — Extruded 3D typography (`bpy.ops.object.text_add`) with bevel & material support.
- `blender_camera_orbit(scene, radius, height, degrees)` / `chalachitra_camera_parikrama` / `ચલચિત્ર_કેમેરા_પરિક્રમા` — Smooth 360-degree orbital camera path around the focal origin.
- `blender_set_engine(scene, engine, samples)` / `chalachitra_engine_set` / `ચલચિત્ર_એન્જિન_સેટ` — Configure `"BLENDER_EEVEE_NEXT"` or `"CYCLES"` with custom sample counts.
- `blender_audio_sync(scene, object_name, wav_path)` / `chalachitra_dhvani_gati` / `ચલચિત્ર_ધ્વનિ_ગતિ` — Beat-driven scale/bounce keyframes synchronized from a WAV audio file.
- **Zero-UI Starter Kit 34:** Scaffold immediately with `gujarati new logo3d --kit=blender-logo`.
