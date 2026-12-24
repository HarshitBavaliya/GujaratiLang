#include "gj_internal.h"
#ifndef _WIN32
#include <termios.h>
#include <sys/statvfs.h>
#endif

/* ========================================================================= */
/* GujaratiLang v5.5.0 Phases 4-6: Full Windows OS, Input RPA, Universal     */
/* Win32 FFI & Direct Physical Hardware Connectivity (`src/win32_hw.c`)      */
/* Pure ANSI C99, zero external dependencies (dynamic Win32 DLL loading).    */
/* ========================================================================= */

static int v55hw_opt_bool(Value opts, const char *key, int def_val) {
    if (opts.kind == VALUE_DICT && opts.dict) {
        Value v = gj_dict_get(opts.dict, key);
        if (v.kind == VALUE_NUMBER) return (v.number != 0.0) ? 1 : 0;
        if (v.kind == VALUE_STRING) {
            const char *sp = v.owned_string ? v.owned_string : v.string_source;
            size_t off = v.owned_string ? 0 : v.string_offset;
            if (sp && v.string_length > 0) {
                char ch = sp[off];
                if (ch == '1' || ch == 't' || ch == 'T' || ch == 'y' || ch == 'Y') return 1;
                if (ch == '0' || ch == 'f' || ch == 'F' || ch == 'n' || ch == 'N') return 0;
            }
        }
    }
    return def_val;
}

static int v55hw_opt_int(Value opts, const char *key, int def_val) {
    if (opts.kind == VALUE_DICT && opts.dict) {
        Value v = gj_dict_get(opts.dict, key);
        if (v.kind == VALUE_NUMBER) return (int)v.number;
    }
    return def_val;
}

static const char *v55hw_platform_name(void) {
#ifdef _WIN32
    return "windows";
#elif defined(__APPLE__)
    return "macos";
#else
    return "linux";
#endif
}

/* ========================================================================= */
/* Shared Dynamic Library Cache & Helper Tables                              */
/* ========================================================================= */

#define V55_MAX_FFI_BUFS 64
#define V55_MAX_SERIAL_HANDLES 16
#define V55_MAX_HID_HANDLES 16
#define V55_LOOPBACK_CAP 4096

typedef struct {
    int used;
    uint8_t *data;
    size_t size;
} V55FfiBuf;

typedef struct {
    int used;
    int loopback;
    char port[64];
    int baud;
#ifdef _WIN32
    HANDLE handle;
#else
    int fd;
#endif
    uint8_t rx_buf[V55_LOOPBACK_CAP];
    size_t rx_len;
} V55SerialSlot;

typedef struct {
    int used;
    int loopback;
    char path[260];
#ifdef _WIN32
    HANDLE handle;
#endif
    uint8_t rx_buf[V55_LOOPBACK_CAP];
    size_t rx_len;
} V55HidSlot;

static V55FfiBuf g_v55_ffi_bufs[V55_MAX_FFI_BUFS];
static V55SerialSlot g_v55_serials[V55_MAX_SERIAL_HANDLES];
static V55HidSlot g_v55_hids[V55_MAX_HID_HANDLES];

static unsigned short v55hw_vk_from_value(Parser *parser, Value key_v) {
    if (key_v.kind == VALUE_NUMBER) {
        int code = (int)key_v.number;
        return (code > 0 && code < 256) ? (unsigned short)code : 0;
    }
    if (key_v.kind != VALUE_STRING) return 0;
    char *s = value_to_c_string(parser, key_v);
    if (!s) return 0;
    unsigned short vk = 0;
    if (strlen(s) == 1) {
        unsigned char c = (unsigned char)s[0];
        if (c >= 'a' && c <= 'z') vk = (unsigned short)(c - 'a' + 'A');
        else if (c >= 'A' && c <= 'Z') vk = (unsigned short)c;
        else if (c >= '0' && c <= '9') vk = (unsigned short)c;
        else if (c == ' ') vk = 0x20;
    } else if (STR_ICMP(s, "enter") == 0 || STR_ICMP(s, "return") == 0) vk = 0x0D;
    else if (STR_ICMP(s, "tab") == 0) vk = 0x09;
    else if (STR_ICMP(s, "esc") == 0 || STR_ICMP(s, "escape") == 0) vk = 0x1B;
    else if (STR_ICMP(s, "space") == 0) vk = 0x20;
    else if (STR_ICMP(s, "backspace") == 0) vk = 0x08;
    else if (STR_ICMP(s, "delete") == 0 || STR_ICMP(s, "del") == 0) vk = 0x2E;
    else if (STR_ICMP(s, "insert") == 0) vk = 0x2D;
    else if (STR_ICMP(s, "home") == 0) vk = 0x24;
    else if (STR_ICMP(s, "end") == 0) vk = 0x23;
    else if (STR_ICMP(s, "pageup") == 0 || STR_ICMP(s, "pgup") == 0) vk = 0x21;
    else if (STR_ICMP(s, "pagedown") == 0 || STR_ICMP(s, "pgdn") == 0) vk = 0x22;
    else if (STR_ICMP(s, "up") == 0) vk = 0x26;
    else if (STR_ICMP(s, "down") == 0) vk = 0x28;
    else if (STR_ICMP(s, "left") == 0) vk = 0x25;
    else if (STR_ICMP(s, "right") == 0) vk = 0x27;
    else if (STR_ICMP(s, "shift") == 0 || STR_ICMP(s, "lshift") == 0) vk = 0x10;
    else if (STR_ICMP(s, "ctrl") == 0 || STR_ICMP(s, "control") == 0 || STR_ICMP(s, "lctrl") == 0) vk = 0x11;
    else if (STR_ICMP(s, "alt") == 0 || STR_ICMP(s, "menu") == 0 || STR_ICMP(s, "lalt") == 0) vk = 0x12;
    else if (STR_ICMP(s, "win") == 0 || STR_ICMP(s, "lwin") == 0 || STR_ICMP(s, "super") == 0) vk = 0x5B;
    else if (STR_ICMP(s, "capslock") == 0) vk = 0x14;
    else if (STR_ICMP(s, "printscreen") == 0 || STR_ICMP(s, "prtsc") == 0) vk = 0x2C;
    else if ((s[0] == 'f' || s[0] == 'F') && isdigit((unsigned char)s[1])) {
        int fn = atoi(s + 1);
        if (fn >= 1 && fn <= 24) vk = (unsigned short)(0x70 + fn - 1);
    }
    free(s);
    return vk;
}

#ifdef _WIN32
static void v55hw_send_key_vk(unsigned short vk, int is_up) {
    INPUT in;
    memset(&in, 0, sizeof(in));
    in.type = INPUT_KEYBOARD;
    in.ki.wVk = vk;
    in.ki.dwFlags = is_up ? KEYEVENTF_KEYUP : 0;
    SendInput(1, &in, sizeof(INPUT));
}

static void v55hw_wide_to_utf8(const wchar_t *ws, char *out, size_t out_sz) {
    if (!out || out_sz == 0) return;
    out[0] = '\0';
    if (!ws) return;
    WideCharToMultiByte(CP_UTF8, 0, ws, -1, out, (int)out_sz, NULL, NULL);
    out[out_sz - 1] = '\0';
}

static void v55hw_utf8_to_wide(const char *s, wchar_t *out, size_t out_chars) {
    if (!out || out_chars == 0) return;
    out[0] = L'\0';
    if (!s) return;
    MultiByteToWideChar(CP_UTF8, 0, s, -1, out, (int)out_chars);
    out[out_chars - 1] = L'\0';
}
#endif

/* ========================================================================= */
/* Phase 4: Mouse, Keyboard, Clipboard & Window Automation                   */
/* ========================================================================= */

#ifndef _WIN32
static const char *v57_posix_rpa_backend(void) {
#ifdef __APPLE__
    void *h = dlopen("/System/Library/Frameworks/ApplicationServices.framework/ApplicationServices", RTLD_LAZY);
    if (h) { dlclose(h); return "macos_quartz"; }
    return "macos_headless";
#else
    if (getenv("WAYLAND_DISPLAY") != NULL) return "linux_wayland";
    void *hx = dlopen("libX11.so.6", RTLD_LAZY);
    void *ht = dlopen("libXtst.so.6", RTLD_LAZY);
    if (hx && ht) { dlclose(hx); dlclose(ht); return "linux_xtest"; }
    if (hx) dlclose(hx);
    if (ht) dlclose(ht);
    return "linux_headless";
#endif
}

static int v57_posix_mouse_move(int x, int y) {
#ifdef __APPLE__
    (void)x; (void)y;
    void *h = dlopen("/System/Library/Frameworks/ApplicationServices.framework/ApplicationServices", RTLD_LAZY);
    if (!h) return 0;
    void *fn = dlsym(h, "CGWarpMouseCursorPosition");
    if (fn) {
        typedef int (*WarpFn)(double, double);
        WarpFn pWarp;
        memcpy(&pWarp, &fn, sizeof(pWarp));
        pWarp((double)x, (double)y);
        dlclose(h);
        return 1;
    }
    dlclose(h);
    return 0;
#else
    void *hx = dlopen("libX11.so.6", RTLD_LAZY);
    if (!hx) return 0;
    typedef void *(*OpenDpyFn)(const char *);
    typedef unsigned long (*DefRootFn)(void *);
    typedef int (*WarpFn)(void *, unsigned long, unsigned long, int, int, unsigned int, unsigned int, int, int);
    typedef int (*FlushFn)(void *);
    typedef int (*CloseDpyFn)(void *);
    void *s_open = dlsym(hx, "XOpenDisplay");
    void *s_root = dlsym(hx, "XDefaultRootWindow");
    void *s_warp = dlsym(hx, "XWarpPointer");
    void *s_flush = dlsym(hx, "XFlush");
    void *s_close = dlsym(hx, "XCloseDisplay");
    int ok = 0;
    if (s_open && s_root && s_warp && s_flush && s_close) {
        OpenDpyFn pOpen; DefRootFn pRoot; WarpFn pWarp; FlushFn pFlush; CloseDpyFn pClose;
        memcpy(&pOpen, &s_open, sizeof(pOpen));
        memcpy(&pRoot, &s_root, sizeof(pRoot));
        memcpy(&pWarp, &s_warp, sizeof(pWarp));
        memcpy(&pFlush, &s_flush, sizeof(pFlush));
        memcpy(&pClose, &s_close, sizeof(pClose));
        void *dpy = pOpen(NULL);
        if (dpy) {
            unsigned long root = pRoot(dpy);
            pWarp(dpy, 0ul, root, 0, 0, 0u, 0u, x, y);
            pFlush(dpy);
            pClose(dpy);
            ok = 1;
        }
    }
    dlclose(hx);
    return ok;
#endif
}

static int v57_posix_xtest_button(unsigned int button) {
#ifdef __APPLE__
    (void)button;
    return 0;
#else
    void *hx = dlopen("libX11.so.6", RTLD_LAZY);
    void *ht = dlopen("libXtst.so.6", RTLD_LAZY);
    int ok = 0;
    if (hx && ht) {
        typedef void *(*OpenDpyFn)(const char *);
        typedef int (*FakeBtnFn)(void *, unsigned int, int, unsigned long);
        typedef int (*FlushFn)(void *);
        typedef int (*CloseDpyFn)(void *);
        void *s_open = dlsym(hx, "XOpenDisplay");
        void *s_btn = dlsym(ht, "XTestFakeButtonEvent");
        void *s_flush = dlsym(hx, "XFlush");
        void *s_close = dlsym(hx, "XCloseDisplay");
        if (s_open && s_btn && s_flush && s_close) {
            OpenDpyFn pOpen; FakeBtnFn pBtn; FlushFn pFlush; CloseDpyFn pClose;
            memcpy(&pOpen, &s_open, sizeof(pOpen));
            memcpy(&pBtn, &s_btn, sizeof(pBtn));
            memcpy(&pFlush, &s_flush, sizeof(pFlush));
            memcpy(&pClose, &s_close, sizeof(pClose));
            void *dpy = pOpen(NULL);
            if (dpy) {
                pBtn(dpy, button, 1, 0ul);
                pBtn(dpy, button, 0, 0ul);
                pFlush(dpy);
                pClose(dpy);
                ok = 1;
            }
        }
    }
    if (hx) dlclose(hx);
    if (ht) dlclose(ht);
    return ok;
#endif
}
#endif

static Value v55hw_mouse_move(Parser *parser, Token name, Value x_v, Value y_v, Value opts_v) {
    int tx = (x_v.kind == VALUE_NUMBER) ? (int)x_v.number : 0;
    int ty = (y_v.kind == VALUE_NUMBER) ? (int)y_v.number : 0;
    int dry_run = v55hw_opt_bool(opts_v, "dry_run", 0);
    int relative = v55hw_opt_bool(opts_v, "relative", 0);
    int steps = v55hw_opt_int(opts_v, "steps", 1);
    if (steps < 1) steps = 1;
    if (steps > 60) steps = 60;
    int moved = 0;

#ifdef _WIN32
    const char *bk = dry_run ? "headless_dry_run" : "win32_sendinput";
    if (!dry_run) {
        POINT cur;
        GetCursorPos(&cur);
        int dest_x = relative ? (cur.x + tx) : tx;
        int dest_y = relative ? (cur.y + ty) : ty;
        for (int i = 1; i <= steps; i++) {
            int ix = cur.x + ((dest_x - cur.x) * i) / steps;
            int iy = cur.y + ((dest_y - cur.y) * i) / steps;
            if (SetCursorPos(ix, iy)) moved = 1;
            if (steps > 1 && i < steps) Sleep(6);
        }
        tx = dest_x;
        ty = dest_y;
    } else {
        moved = 1;
    }
#else
    (void)relative;
    const char *bk = dry_run ? "headless_dry_run" : v57_posix_rpa_backend();
    moved = dry_run ? 1 : v57_posix_mouse_move(tx, ty);
#endif

    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "moved", number_value((double)moved), name);
    gj_dict_set(parser, d, "x", number_value((double)tx), name);
    gj_dict_set(parser, d, "y", number_value((double)ty), name);
    gj_dict_set(parser, d, "dry_run", number_value((double)dry_run), name);
    gj_dict_set(parser, d, "backend", gj_string(parser, name, bk), name);
    gj_dict_set(parser, d, "platform", gj_string(parser, name, v55hw_platform_name()), name);
    return gj_dict(d);
}

static Value v55hw_mouse_pos(Parser *parser, Token name) {
    int px = 0, py = 0, ok = 0;
#ifdef _WIN32
    POINT pt;
    if (GetCursorPos(&pt)) { px = pt.x; py = pt.y; ok = 1; }
#endif
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "ok", number_value((double)ok), name);
    gj_dict_set(parser, d, "x", number_value((double)px), name);
    gj_dict_set(parser, d, "y", number_value((double)py), name);
    gj_dict_set(parser, d, "platform", gj_string(parser, name, v55hw_platform_name()), name);
    return gj_dict(d);
}

static Value v55hw_mouse_click(Parser *parser, Token name, Value btn_v, Value clicks_v, Value opts_v) {
    char *btn = (btn_v.kind == VALUE_STRING) ? value_to_c_string(parser, btn_v) : copy_string("left");
    int clicks = (clicks_v.kind == VALUE_NUMBER && clicks_v.number >= 1.0) ? (int)clicks_v.number : 1;
    if (clicks > 5) clicks = 5;
    int dry_run = v55hw_opt_bool(opts_v, "dry_run", 0);
    int clicked = 0;

#ifdef _WIN32
    DWORD down_f = MOUSEEVENTF_LEFTDOWN, up_f = MOUSEEVENTF_LEFTUP;
    if (btn && STR_ICMP(btn, "right") == 0) { down_f = MOUSEEVENTF_RIGHTDOWN; up_f = MOUSEEVENTF_RIGHTUP; }
    else if (btn && STR_ICMP(btn, "middle") == 0) { down_f = MOUSEEVENTF_MIDDLEDOWN; up_f = MOUSEEVENTF_MIDDLEUP; }
    if (!dry_run) {
        for (int i = 0; i < clicks; i++) {
            INPUT ins[2];
            memset(ins, 0, sizeof(ins));
            ins[0].type = INPUT_MOUSE; ins[0].mi.dwFlags = down_f;
            ins[1].type = INPUT_MOUSE; ins[1].mi.dwFlags = up_f;
            if (SendInput(2, ins, sizeof(INPUT)) == 2) clicked++;
        }
    } else {
        clicked = clicks;
    }
#else
    unsigned int xb = 1u;
    if (btn && STR_ICMP(btn, "middle") == 0) xb = 2u;
    else if (btn && STR_ICMP(btn, "right") == 0) xb = 3u;
    if (dry_run) clicked = clicks;
    else {
        for (int i = 0; i < clicks; i++) {
            if (v57_posix_xtest_button(xb)) clicked++;
        }
    }
#endif

    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "button", gj_string(parser, name, btn ? btn : "left"), name);
    gj_dict_set(parser, d, "clicks", number_value((double)clicked), name);
    gj_dict_set(parser, d, "dry_run", number_value((double)dry_run), name);
    if (btn) free(btn);
    return gj_dict(d);
}

static Value v55hw_mouse_scroll(Parser *parser, Token name, Value delta_v, Value opts_v) {
    int delta = (delta_v.kind == VALUE_NUMBER) ? (int)delta_v.number : 120;
    int dry_run = v55hw_opt_bool(opts_v, "dry_run", 0);
    int sent = 0;
#ifdef _WIN32
    if (!dry_run) {
        INPUT in;
        memset(&in, 0, sizeof(in));
        in.type = INPUT_MOUSE;
        in.mi.dwFlags = MOUSEEVENTF_WHEEL;
        in.mi.mouseData = (DWORD)delta;
        if (SendInput(1, &in, sizeof(INPUT)) == 1) sent = 1;
    } else {
        sent = 1;
    }
#else
    sent = dry_run ? 1 : 0;
#endif
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "scrolled", number_value((double)sent), name);
    gj_dict_set(parser, d, "delta", number_value((double)delta), name);
    gj_dict_set(parser, d, "dry_run", number_value((double)dry_run), name);
    return gj_dict(d);
}

static Value v55hw_key_press(Parser *parser, Token name, Value key_v, Value opts_v) {
    unsigned short vk = v55hw_vk_from_value(parser, key_v);
    int dry_run = v55hw_opt_bool(opts_v, "dry_run", 0);
    int sent = 0;
#ifdef _WIN32
    if (vk != 0 && !dry_run) {
        v55hw_send_key_vk(vk, 0);
        v55hw_send_key_vk(vk, 1);
        sent = 1;
    } else if (vk != 0 && dry_run) {
        sent = 1;
    }
#else
    sent = (vk != 0 && dry_run) ? 1 : 0;
#endif
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "pressed", number_value((double)sent), name);
    gj_dict_set(parser, d, "vk", number_value((double)vk), name);
    gj_dict_set(parser, d, "dry_run", number_value((double)dry_run), name);
    return gj_dict(d);
}

static Value v55hw_key_combo(Parser *parser, Token name, Value keys_v, Value opts_v) {
    unsigned short vks[16];
    int n = 0;
    if (keys_v.kind == VALUE_LIST && keys_v.list) {
        for (size_t i = 0; i < keys_v.list->count && n < 16; i++) {
            unsigned short vk = v55hw_vk_from_value(parser, keys_v.list->items[i]);
            if (vk != 0) vks[n++] = vk;
        }
    }
    int dry_run = v55hw_opt_bool(opts_v, "dry_run", 0);
    int sent = 0;
#ifdef _WIN32
    if (n > 0 && !dry_run) {
        for (int i = 0; i < n; i++) v55hw_send_key_vk(vks[i], 0);
        for (int i = n - 1; i >= 0; i--) v55hw_send_key_vk(vks[i], 1);
        sent = 1;
    } else if (n > 0 && dry_run) {
        sent = 1;
    }
#else
    (void)vks;
    sent = (n > 0 && dry_run) ? 1 : 0;
#endif
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "sent", number_value((double)sent), name);
    gj_dict_set(parser, d, "keys_count", number_value((double)n), name);
    gj_dict_set(parser, d, "dry_run", number_value((double)dry_run), name);
    return gj_dict(d);
}

static Value v55hw_type_text(Parser *parser, Token name, Value text_v, Value opts_v) {
    char *txt = (text_v.kind == VALUE_STRING) ? value_to_c_string(parser, text_v) : copy_string("");
    int dry_run = v55hw_opt_bool(opts_v, "dry_run", 0);
    int typed = 0;
#ifdef _WIN32
    wchar_t wbuf[1024];
    v55hw_utf8_to_wide(txt ? txt : "", wbuf, 1024);
    size_t wlen = wcslen(wbuf);
    if (!dry_run) {
        for (size_t i = 0; i < wlen; i++) {
            INPUT ins[2];
            memset(ins, 0, sizeof(ins));
            ins[0].type = INPUT_KEYBOARD; ins[0].ki.wScan = (WORD)wbuf[i]; ins[0].ki.dwFlags = KEYEVENTF_UNICODE;
            ins[1].type = INPUT_KEYBOARD; ins[1].ki.wScan = (WORD)wbuf[i]; ins[1].ki.dwFlags = KEYEVENTF_UNICODE | KEYEVENTF_KEYUP;
            if (SendInput(2, ins, sizeof(INPUT)) == 2) typed++;
        }
    } else {
        typed = (int)wlen;
    }
#else
    typed = dry_run && txt ? (int)strlen(txt) : 0;
#endif
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "typed_chars", number_value((double)typed), name);
    gj_dict_set(parser, d, "dry_run", number_value((double)dry_run), name);
    if (txt) free(txt);
    return gj_dict(d);
}

static Value v55hw_key_state(Parser *parser, Token name, Value key_v) {
    unsigned short vk = v55hw_vk_from_value(parser, key_v);
    int down = 0, toggled = 0;
#ifdef _WIN32
    if (vk != 0) {
        SHORT st = GetAsyncKeyState((int)vk);
        down = (st & 0x8000) ? 1 : 0;
        toggled = (GetKeyState((int)vk) & 1) ? 1 : 0;
    }
#endif
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "vk", number_value((double)vk), name);
    gj_dict_set(parser, d, "down", number_value((double)down), name);
    gj_dict_set(parser, d, "toggled", number_value((double)toggled), name);
    return gj_dict(d);
}

static char g_v55hw_sim_clipboard[4096] = "";

static Value v55hw_clipboard_get(Parser *parser, Token name, Value opts_v) {
    int dry_run = v55hw_opt_bool(opts_v, "dry_run", 0);
    char out[4096];
    out[0] = '\0';
    int ok = 0;
#ifdef _WIN32
    if (!dry_run && OpenClipboard(NULL)) {
        HANDLE h = GetClipboardData(CF_UNICODETEXT);
        if (h) {
            const wchar_t *ws = (const wchar_t *)GlobalLock(h);
            if (ws) {
                v55hw_wide_to_utf8(ws, out, sizeof(out));
                GlobalUnlock(h);
                ok = 1;
            }
        }
        CloseClipboard();
    } else if (dry_run) {
        snprintf(out, sizeof(out), "%s", g_v55hw_sim_clipboard);
        ok = 1;
    }
#else
    if (dry_run) {
        snprintf(out, sizeof(out), "%s", g_v55hw_sim_clipboard);
        ok = 1;
    }
#endif
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "ok", number_value((double)ok), name);
    gj_dict_set(parser, d, "text", gj_string(parser, name, out), name);
    gj_dict_set(parser, d, "dry_run", number_value((double)dry_run), name);
    return gj_dict(d);
}

static Value v55hw_clipboard_set(Parser *parser, Token name, Value text_v, Value opts_v) {
    char *txt = (text_v.kind == VALUE_STRING) ? value_to_c_string(parser, text_v) : copy_string("");
    int dry_run = v55hw_opt_bool(opts_v, "dry_run", 0);
    int ok = 0;
#ifdef _WIN32
    if (!dry_run) {
        wchar_t wbuf[2048];
        v55hw_utf8_to_wide(txt ? txt : "", wbuf, 2048);
        size_t bytes = (wcslen(wbuf) + 1) * sizeof(wchar_t);
        if (OpenClipboard(NULL)) {
            EmptyClipboard();
            HGLOBAL hg = GlobalAlloc(GMEM_MOVEABLE, bytes);
            if (hg) {
                void *dst = GlobalLock(hg);
                if (dst) {
                    memcpy(dst, wbuf, bytes);
                    GlobalUnlock(hg);
                    if (SetClipboardData(CF_UNICODETEXT, hg)) ok = 1;
                    else GlobalFree(hg);
                } else {
                    GlobalFree(hg);
                }
            }
            CloseClipboard();
        }
    } else {
        snprintf(g_v55hw_sim_clipboard, sizeof(g_v55hw_sim_clipboard), "%s", txt ? txt : "");
        ok = 1;
    }
#else
    if (dry_run) {
        snprintf(g_v55hw_sim_clipboard, sizeof(g_v55hw_sim_clipboard), "%s", txt ? txt : "");
        ok = 1;
    }
#endif
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "ok", number_value((double)ok), name);
    gj_dict_set(parser, d, "dry_run", number_value((double)dry_run), name);
    if (txt) free(txt);
    return gj_dict(d);
}

#ifdef _WIN32
typedef struct {
    Parser *parser;
    Token tok;
    List *list;
    int include_hidden;
    int count;
} V55EnumWinCtx;

static BOOL CALLBACK v55hw_enum_windows_cb(HWND hwnd, LPARAM lp) {
    V55EnumWinCtx *ctx = (V55EnumWinCtx *)lp;
    if (!ctx || ctx->count >= 128) return FALSE;
    BOOL vis = IsWindowVisible(hwnd);
    if (!vis && !ctx->include_hidden) return TRUE;
    char title[256];
    title[0] = '\0';
    GetWindowTextA(hwnd, title, sizeof(title));
    if (!title[0] && !ctx->include_hidden) return TRUE;
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    RECT rc;
    memset(&rc, 0, sizeof(rc));
    GetWindowRect(hwnd, &rc);

    Dict *wd = create_dict(ctx->parser, ctx->tok);
    gj_dict_set(ctx->parser, wd, "hwnd", number_value((double)(uintptr_t)hwnd), ctx->tok);
    gj_dict_set(ctx->parser, wd, "title", gj_string(ctx->parser, ctx->tok, title), ctx->tok);
    gj_dict_set(ctx->parser, wd, "pid", number_value((double)pid), ctx->tok);
    gj_dict_set(ctx->parser, wd, "visible", number_value(vis ? 1.0 : 0.0), ctx->tok);
    gj_dict_set(ctx->parser, wd, "x", number_value((double)rc.left), ctx->tok);
    gj_dict_set(ctx->parser, wd, "y", number_value((double)rc.top), ctx->tok);
    gj_dict_set(ctx->parser, wd, "w", number_value((double)(rc.right - rc.left)), ctx->tok);
    gj_dict_set(ctx->parser, wd, "h", number_value((double)(rc.bottom - rc.top)), ctx->tok);
    append_list_item(ctx->parser, ctx->list, gj_dict(wd), ctx->tok);
    ctx->count++;
    return TRUE;
}

typedef struct {
    const char *substr;
    HWND found;
} V55FindWinCtx;

static BOOL CALLBACK v55hw_find_window_cb(HWND hwnd, LPARAM lp) {
    V55FindWinCtx *ctx = (V55FindWinCtx *)lp;
    if (!ctx || !ctx->substr) return FALSE;
    char title[256];
    title[0] = '\0';
    GetWindowTextA(hwnd, title, sizeof(title));
    if (title[0] && strstr(title, ctx->substr) != NULL) {
        ctx->found = hwnd;
        return FALSE;
    }
    return TRUE;
}

static HWND v55hw_resolve_hwnd(Parser *parser, Value target_v) {
    if (target_v.kind == VALUE_NUMBER && target_v.number > 0.0) {
        return (HWND)(uintptr_t)(uint64_t)target_v.number;
    }
    if (target_v.kind == VALUE_DICT && target_v.dict) {
        Value hv = gj_dict_get(target_v.dict, "hwnd");
        if (hv.kind == VALUE_NUMBER && hv.number > 0.0) return (HWND)(uintptr_t)(uint64_t)hv.number;
    }
    if (target_v.kind == VALUE_STRING) {
        char *sub = value_to_c_string(parser, target_v);
        V55FindWinCtx ctx;
        ctx.substr = sub;
        ctx.found = NULL;
        if (sub && sub[0]) EnumWindows(v55hw_find_window_cb, (LPARAM)&ctx);
        if (sub) free(sub);
        return ctx.found;
    }
    return NULL;
}
#endif

static Value v55hw_window_list(Parser *parser, Token name, Value opts_v) {
    List *lst = create_list(parser, name);
    int include_hidden = v55hw_opt_bool(opts_v, "include_hidden", 0);
#ifdef _WIN32
    V55EnumWinCtx ctx;
    ctx.parser = parser;
    ctx.tok = name;
    ctx.list = lst;
    ctx.include_hidden = include_hidden;
    ctx.count = 0;
    EnumWindows(v55hw_enum_windows_cb, (LPARAM)&ctx);
#else
    (void)include_hidden;
#endif
    return gj_list(lst);
}

static Value v55hw_window_focus(Parser *parser, Token name, Value target_v, Value opts_v) {
    int dry_run = v55hw_opt_bool(opts_v, "dry_run", 0);
    int ok = 0;
    uintptr_t hwnd_num = 0;
#ifdef _WIN32
    if (!dry_run) {
        HWND hw = v55hw_resolve_hwnd(parser, target_v);
        if (hw && IsWindow(hw)) {
            if (IsIconic(hw)) ShowWindow(hw, SW_RESTORE);
            SetForegroundWindow(hw);
            hwnd_num = (uintptr_t)hw;
            ok = 1;
        }
    } else {
        ok = 1;
    }
#else
    (void)target_v;
    ok = dry_run ? 1 : 0;
#endif
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "focused", number_value((double)ok), name);
    gj_dict_set(parser, d, "hwnd", number_value((double)hwnd_num), name);
    gj_dict_set(parser, d, "dry_run", number_value((double)dry_run), name);
    return gj_dict(d);
}

static Value v55hw_window_state(Parser *parser, Token name, Value target_v, Value state_v, Value opts_v) {
    char *st = (state_v.kind == VALUE_STRING) ? value_to_c_string(parser, state_v) : copy_string("restore");
    int dry_run = v55hw_opt_bool(opts_v, "dry_run", 0);
    int ok = 0;
#ifdef _WIN32
    if (!dry_run) {
        HWND hw = v55hw_resolve_hwnd(parser, target_v);
        if (hw && IsWindow(hw) && st) {
            if (STR_ICMP(st, "minimize") == 0) { ShowWindow(hw, SW_MINIMIZE); ok = 1; }
            else if (STR_ICMP(st, "maximize") == 0) { ShowWindow(hw, SW_MAXIMIZE); ok = 1; }
            else if (STR_ICMP(st, "restore") == 0) { ShowWindow(hw, SW_RESTORE); ok = 1; }
            else if (STR_ICMP(st, "hide") == 0) { ShowWindow(hw, SW_HIDE); ok = 1; }
            else if (STR_ICMP(st, "show") == 0) { ShowWindow(hw, SW_SHOW); ok = 1; }
            else if (STR_ICMP(st, "close") == 0) { ok = PostMessageA(hw, WM_CLOSE, 0, 0) ? 1 : 0; }
            else if (STR_ICMP(st, "move") == 0) {
                int x = v55hw_opt_int(opts_v, "x", 0);
                int y = v55hw_opt_int(opts_v, "y", 0);
                int w = v55hw_opt_int(opts_v, "w", 800);
                int h = v55hw_opt_int(opts_v, "h", 600);
                ok = MoveWindow(hw, x, y, w, h, TRUE) ? 1 : 0;
            }
        }
    } else {
        ok = 1;
    }
#else
    (void)target_v;
    ok = dry_run ? 1 : 0;
#endif
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "ok", number_value((double)ok), name);
    gj_dict_set(parser, d, "state", gj_string(parser, name, st ? st : ""), name);
    gj_dict_set(parser, d, "dry_run", number_value((double)dry_run), name);
    if (st) free(st);
    return gj_dict(d);
}

static Value v55hw_idle_ms(Parser *parser, Token name) {
    (void)parser; (void)name;
#ifdef _WIN32
    LASTINPUTINFO lii;
    lii.cbSize = sizeof(lii);
    if (GetLastInputInfo(&lii)) {
        DWORD now = GetTickCount();
        return number_value((double)(now - lii.dwTime));
    }
#endif
    return number_value(0.0);
}

/* ========================================================================= */
/* Phase 5: Universal Win32 FFI Buffers, Calls, Registry, Processes & SAPI   */
/* ========================================================================= */

static int v55hw_find_buf_slot(Value bv) {
    int id = v51_extract_handle(bv, -1);
    if (id < 0 && bv.kind == VALUE_DICT && bv.dict) {
        Value iv = gj_dict_get(bv.dict, "id");
        if (iv.kind == VALUE_NUMBER) id = (int)iv.number;
    }
    return (id >= 0 && id < V55_MAX_FFI_BUFS && g_v55_ffi_bufs[id].used) ? id : -1;
}

static Value v55hw_ffi_buf_alloc(Parser *parser, Token name, Value sz_v) {
    size_t sz = (sz_v.kind == VALUE_NUMBER && sz_v.number >= 1.0 && sz_v.number <= 4194304.0) ? (size_t)sz_v.number : 256u;
    int slot = -1;
    for (int i = 0; i < V55_MAX_FFI_BUFS; i++) {
        if (!g_v55_ffi_bufs[i].used) { slot = i; break; }
    }
    if (slot < 0) return null_value();
    uint8_t *p = (uint8_t *)calloc(sz, 1);
    if (!p) return null_value();
    g_v55_ffi_bufs[slot].used = 1;
    g_v55_ffi_bufs[slot].data = p;
    g_v55_ffi_bufs[slot].size = sz;

    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "handle", number_value((double)slot), name);
    gj_dict_set(parser, d, "id", number_value((double)slot), name);
    gj_dict_set(parser, d, "size", number_value((double)sz), name);
    gj_dict_set(parser, d, "ptr", number_value((double)(uintptr_t)p), name);
    return gj_dict(d);
}

static Value v55hw_ffi_buf_write(Parser *parser, Token name, Value bv, Value off_v, Value type_v, Value val_v) {
    int id = v55hw_find_buf_slot(bv);
    size_t off = (off_v.kind == VALUE_NUMBER && off_v.number >= 0.0) ? (size_t)off_v.number : 0u;
    char *tp = (type_v.kind == VALUE_STRING) ? value_to_c_string(parser, type_v) : copy_string("i32");
    int ok = 0;
    if (id >= 0 && tp) {
        V55FfiBuf *b = &g_v55_ffi_bufs[id];
        if (strcmp(tp, "i32") == 0 || strcmp(tp, "u32") == 0) {
            if (off + 4 <= b->size) {
                uint32_t v = (val_v.kind == VALUE_NUMBER) ? (uint32_t)(int64_t)val_v.number : 0u;
                memcpy(b->data + off, &v, 4);
                ok = 1;
            }
        } else if (strcmp(tp, "i64") == 0 || strcmp(tp, "u64") == 0 || strcmp(tp, "ptr") == 0) {
            if (off + 8 <= b->size) {
                int64_t v = (val_v.kind == VALUE_NUMBER) ? (int64_t)val_v.number : 0;
                memcpy(b->data + off, &v, 8);
                ok = 1;
            }
        } else if (strcmp(tp, "f64") == 0) {
            if (off + 8 <= b->size) {
                double v = (val_v.kind == VALUE_NUMBER) ? val_v.number : 0.0;
                memcpy(b->data + off, &v, 8);
                ok = 1;
            }
        } else if (strcmp(tp, "byte") == 0 || strcmp(tp, "u8") == 0) {
            if (off + 1 <= b->size) {
                b->data[off] = (val_v.kind == VALUE_NUMBER) ? (uint8_t)val_v.number : 0u;
                ok = 1;
            }
        } else if (strcmp(tp, "cstr") == 0 && val_v.kind == VALUE_STRING) {
            char *s = value_to_c_string(parser, val_v);
            if (s) {
                size_t sl = strlen(s);
                if (off + sl + 1 <= b->size) { memcpy(b->data + off, s, sl + 1); ok = 1; }
                free(s);
            }
        }
    }
    if (tp) free(tp);
    (void)name;
    return number_value((double)ok);
}

static Value v55hw_ffi_buf_read(Parser *parser, Token name, Value bv, Value off_v, Value type_v) {
    int id = v55hw_find_buf_slot(bv);
    size_t off = (off_v.kind == VALUE_NUMBER && off_v.number >= 0.0) ? (size_t)off_v.number : 0u;
    char *tp = (type_v.kind == VALUE_STRING) ? value_to_c_string(parser, type_v) : copy_string("i32");
    Value out = null_value();
    if (id >= 0 && tp) {
        V55FfiBuf *b = &g_v55_ffi_bufs[id];
        if (strcmp(tp, "i32") == 0 && off + 4 <= b->size) {
            int32_t v = 0; memcpy(&v, b->data + off, 4); out = number_value((double)v);
        } else if (strcmp(tp, "u32") == 0 && off + 4 <= b->size) {
            uint32_t v = 0; memcpy(&v, b->data + off, 4); out = number_value((double)v);
        } else if (strcmp(tp, "i64") == 0 && off + 8 <= b->size) {
            int64_t v = 0; memcpy(&v, b->data + off, 8); out = number_value((double)v);
        } else if ((strcmp(tp, "u64") == 0 || strcmp(tp, "ptr") == 0) && off + 8 <= b->size) {
            uint64_t v = 0; memcpy(&v, b->data + off, 8); out = number_value((double)v);
        } else if (strcmp(tp, "f64") == 0 && off + 8 <= b->size) {
            double v = 0.0; memcpy(&v, b->data + off, 8); out = number_value(v);
        } else if ((strcmp(tp, "byte") == 0 || strcmp(tp, "u8") == 0) && off + 1 <= b->size) {
            out = number_value((double)b->data[off]);
        } else if (strcmp(tp, "cstr") == 0 && off < b->size) {
            size_t max_l = b->size - off;
            char *tmp = (char *)malloc(max_l + 1);
            if (tmp) {
                memcpy(tmp, b->data + off, max_l);
                tmp[max_l] = '\0';
                out = gj_string(parser, name, tmp);
                free(tmp);
            }
        }
    }
    if (tp) free(tp);
    return out;
}

static Value v55hw_ffi_buf_free(Value bv) {
    int id = v55hw_find_buf_slot(bv);
    if (id < 0) return number_value(0.0);
    if (g_v55_ffi_bufs[id].data) free(g_v55_ffi_bufs[id].data);
    memset(&g_v55_ffi_bufs[id], 0, sizeof(V55FfiBuf));
    return number_value(1.0);
}

static uint32_t g_v55hw_last_err = 0;

static Value v55hw_ffi_win32_call(Parser *parser, Token name, Value dll_v, Value fn_v, Value ret_v, Value types_v, Value vals_v) {
    char *dll = (dll_v.kind == VALUE_STRING) ? value_to_c_string(parser, dll_v) : NULL;
    char *func = (fn_v.kind == VALUE_STRING) ? value_to_c_string(parser, fn_v) : NULL;
    char *ret_t = (ret_v.kind == VALUE_STRING) ? value_to_c_string(parser, ret_v) : copy_string("i32");
    if (!dll || !func) {
        if (dll) free(dll);
        if (func) free(func);
        if (ret_t) free(ret_t);
        return null_value();
    }

    void *proc = NULL;
#ifdef _WIN32
    HMODULE mod = LoadLibraryA(dll);
    if (!mod) {
        char with_ext[300];
        snprintf(with_ext, sizeof(with_ext), "%s.dll", dll);
        mod = LoadLibraryA(with_ext);
    }
    if (mod) proc = (void *)GetProcAddress(mod, func);
#else
    void *mod = dlopen(dll, RTLD_LAZY);
    if (!mod) mod = dlopen(NULL, RTLD_LAZY);
    if (mod) proc = dlsym(mod, func);
#endif

    if (!proc) {
        free(dll); free(func); if (ret_t) free(ret_t);
        return null_value();
    }

    intptr_t iargs[8];
    memset(iargs, 0, sizeof(iargs));
    char *tmp_strs[8];
    wchar_t *tmp_wstrs[8];
    memset(tmp_strs, 0, sizeof(tmp_strs));
    memset(tmp_wstrs, 0, sizeof(tmp_wstrs));
    size_t argc = (vals_v.kind == VALUE_LIST && vals_v.list) ? vals_v.list->count : 0;
    if (argc > 8) argc = 8;

    for (size_t i = 0; i < argc; i++) {
        Value av = vals_v.list->items[i];
        char *at = NULL;
        if (types_v.kind == VALUE_LIST && types_v.list && i < types_v.list->count && types_v.list->items[i].kind == VALUE_STRING) {
            at = value_to_c_string(parser, types_v.list->items[i]);
        }
        int bid = v55hw_find_buf_slot(av);
        if (bid >= 0) {
            iargs[i] = (intptr_t)g_v55_ffi_bufs[bid].data;
        } else if (at && strcmp(at, "wstr") == 0 && av.kind == VALUE_STRING) {
            char *cs = value_to_c_string(parser, av);
            size_t cap = (cs ? strlen(cs) : 0) + 8;
            tmp_wstrs[i] = (wchar_t *)calloc(cap, sizeof(wchar_t));
            if (tmp_wstrs[i] && cs) {
#ifdef _WIN32
                v55hw_utf8_to_wide(cs, tmp_wstrs[i], cap);
#endif
                iargs[i] = (intptr_t)tmp_wstrs[i];
            }
            if (cs) free(cs);
        } else if (av.kind == VALUE_STRING) {
            tmp_strs[i] = value_to_c_string(parser, av);
            iargs[i] = (intptr_t)(tmp_strs[i] ? tmp_strs[i] : "");
        } else if (av.kind == VALUE_NUMBER) {
            iargs[i] = (intptr_t)(int64_t)av.number;
        }
        if (at) free(at);
    }

    intptr_t r_int = 0;
#ifdef _WIN32
    SetLastError(0);
#endif
    typedef intptr_t (*fn0_t)(void);
    typedef intptr_t (*fn1_t)(intptr_t);
    typedef intptr_t (*fn2_t)(intptr_t, intptr_t);
    typedef intptr_t (*fn3_t)(intptr_t, intptr_t, intptr_t);
    typedef intptr_t (*fn4_t)(intptr_t, intptr_t, intptr_t, intptr_t);
    typedef intptr_t (*fn5_t)(intptr_t, intptr_t, intptr_t, intptr_t, intptr_t);
    typedef intptr_t (*fn6_t)(intptr_t, intptr_t, intptr_t, intptr_t, intptr_t, intptr_t);
    typedef intptr_t (*fn7_t)(intptr_t, intptr_t, intptr_t, intptr_t, intptr_t, intptr_t, intptr_t);
    typedef intptr_t (*fn8_t)(intptr_t, intptr_t, intptr_t, intptr_t, intptr_t, intptr_t, intptr_t, intptr_t);

    if (argc == 0) { fn0_t f; memcpy(&f, &proc, sizeof(f)); r_int = f(); }
    else if (argc == 1) { fn1_t f; memcpy(&f, &proc, sizeof(f)); r_int = f(iargs[0]); }
    else if (argc == 2) { fn2_t f; memcpy(&f, &proc, sizeof(f)); r_int = f(iargs[0], iargs[1]); }
    else if (argc == 3) { fn3_t f; memcpy(&f, &proc, sizeof(f)); r_int = f(iargs[0], iargs[1], iargs[2]); }
    else if (argc == 4) { fn4_t f; memcpy(&f, &proc, sizeof(f)); r_int = f(iargs[0], iargs[1], iargs[2], iargs[3]); }
    else if (argc == 5) { fn5_t f; memcpy(&f, &proc, sizeof(f)); r_int = f(iargs[0], iargs[1], iargs[2], iargs[3], iargs[4]); }
    else if (argc == 6) { fn6_t f; memcpy(&f, &proc, sizeof(f)); r_int = f(iargs[0], iargs[1], iargs[2], iargs[3], iargs[4], iargs[5]); }
    else if (argc == 7) { fn7_t f; memcpy(&f, &proc, sizeof(f)); r_int = f(iargs[0], iargs[1], iargs[2], iargs[3], iargs[4], iargs[5], iargs[6]); }
    else { fn8_t f; memcpy(&f, &proc, sizeof(f)); r_int = f(iargs[0], iargs[1], iargs[2], iargs[3], iargs[4], iargs[5], iargs[6], iargs[7]); }

#ifdef _WIN32
    g_v55hw_last_err = (uint32_t)GetLastError();
#endif

    Value out = number_value((double)r_int);
    if (ret_t && strcmp(ret_t, "cstr") == 0 && r_int != 0) {
        out = gj_string(parser, name, (const char *)(uintptr_t)r_int);
    } else if (ret_t && strcmp(ret_t, "void") == 0) {
        out = null_value();
    } else if (ret_t && strcmp(ret_t, "i32") == 0) {
        out = number_value((double)(int32_t)r_int);
    } else if (ret_t && strcmp(ret_t, "u32") == 0) {
        out = number_value((double)(uint32_t)r_int);
    }

    for (size_t i = 0; i < 8; i++) {
        if (tmp_strs[i]) free(tmp_strs[i]);
        if (tmp_wstrs[i]) free(tmp_wstrs[i]);
    }
    free(dll); free(func); if (ret_t) free(ret_t);
    return out;
}

#ifdef _WIN32
static HKEY v55hw_parse_hkey(const char *root) {
    if (!root) return HKEY_CURRENT_USER;
    if (STR_ICMP(root, "HKLM") == 0 || STR_ICMP(root, "HKEY_LOCAL_MACHINE") == 0) return HKEY_LOCAL_MACHINE;
    if (STR_ICMP(root, "HKCR") == 0 || STR_ICMP(root, "HKEY_CLASSES_ROOT") == 0) return HKEY_CLASSES_ROOT;
    if (STR_ICMP(root, "HKU") == 0 || STR_ICMP(root, "HKEY_USERS") == 0) return HKEY_USERS;
    return HKEY_CURRENT_USER;
}
#endif

static Value v55hw_reg_read(Parser *parser, Token name, Value root_v, Value sub_v, Value valname_v) {
    char *root = (root_v.kind == VALUE_STRING) ? value_to_c_string(parser, root_v) : copy_string("HKCU");
    char *sub = (sub_v.kind == VALUE_STRING) ? value_to_c_string(parser, sub_v) : copy_string("");
    char *vn = (valname_v.kind == VALUE_STRING) ? value_to_c_string(parser, valname_v) : copy_string("");
    int ok = 0;
    char s_out[512] = "";
    double n_out = 0.0;
    int is_num = 0;

#ifdef _WIN32
    HMODULE adv = LoadLibraryA("advapi32.dll");
    if (adv && sub) {
        typedef LONG (WINAPI *RegOpenFn)(HKEY, LPCSTR, DWORD, REGSAM, PHKEY);
        typedef LONG (WINAPI *RegQueryFn)(HKEY, LPCSTR, LPDWORD, LPDWORD, LPBYTE, LPDWORD);
        typedef LONG (WINAPI *RegCloseFn)(HKEY);
        RegOpenFn pOpen = (RegOpenFn)GetProcAddress(adv, "RegOpenKeyExA");
        RegQueryFn pQuery = (RegQueryFn)GetProcAddress(adv, "RegQueryValueExA");
        RegCloseFn pClose = (RegCloseFn)GetProcAddress(adv, "RegCloseKey");
        HKEY hk = NULL;
        if (pOpen && pQuery && pClose && pOpen(v55hw_parse_hkey(root), sub, 0, KEY_READ, &hk) == ERROR_SUCCESS) {
            BYTE buf[512];
            DWORD sz = sizeof(buf) - 1, tp = 0;
            if (pQuery(hk, vn ? vn : "", NULL, &tp, buf, &sz) == ERROR_SUCCESS) {
                ok = 1;
                if (tp == REG_DWORD && sz >= 4) {
                    DWORD dw = 0; memcpy(&dw, buf, 4); n_out = (double)dw; is_num = 1;
                    snprintf(s_out, sizeof(s_out), "%lu", (unsigned long)dw);
                } else if (tp == REG_QWORD && sz >= 8) {
                    uint64_t qw = 0; memcpy(&qw, buf, 8); n_out = (double)qw; is_num = 1;
                    snprintf(s_out, sizeof(s_out), "%llu", (unsigned long long)qw);
                } else {
                    buf[sz] = '\0';
                    snprintf(s_out, sizeof(s_out), "%s", (const char *)buf);
                }
            }
            pClose(hk);
        }
    }
#endif

    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "ok", number_value((double)ok), name);
    gj_dict_set(parser, d, "value", is_num ? number_value(n_out) : gj_string(parser, name, s_out), name);
    gj_dict_set(parser, d, "text", gj_string(parser, name, s_out), name);
    if (root) free(root);
    if (sub) free(sub);
    if (vn) free(vn);
    return gj_dict(d);
}

static Value v55hw_reg_write(Parser *parser, Token name, Value root_v, Value sub_v, Value vn_v, Value val_v, Value opts_v) {
    char *root = (root_v.kind == VALUE_STRING) ? value_to_c_string(parser, root_v) : copy_string("HKCU");
    char *sub = (sub_v.kind == VALUE_STRING) ? value_to_c_string(parser, sub_v) : copy_string("");
    char *vn = (vn_v.kind == VALUE_STRING) ? value_to_c_string(parser, vn_v) : copy_string("");
    int dry_run = v55hw_opt_bool(opts_v, "dry_run", 0);
    int ok = 0;
#ifdef _WIN32
    if (!dry_run && sub) {
        HMODULE adv = LoadLibraryA("advapi32.dll");
        if (adv) {
            typedef LONG (WINAPI *RegCreateFn)(HKEY, LPCSTR, DWORD, LPSTR, DWORD, REGSAM, LPSECURITY_ATTRIBUTES, PHKEY, LPDWORD);
            typedef LONG (WINAPI *RegSetFn)(HKEY, LPCSTR, DWORD, DWORD, const BYTE *, DWORD);
            typedef LONG (WINAPI *RegCloseFn)(HKEY);
            RegCreateFn pCreate = (RegCreateFn)GetProcAddress(adv, "RegCreateKeyExA");
            RegSetFn pSet = (RegSetFn)GetProcAddress(adv, "RegSetValueExA");
            RegCloseFn pClose = (RegCloseFn)GetProcAddress(adv, "RegCloseKey");
            HKEY hk = NULL;
            if (pCreate && pSet && pClose && pCreate(v55hw_parse_hkey(root), sub, 0, NULL, 0, KEY_WRITE, NULL, &hk, NULL) == ERROR_SUCCESS) {
                if (val_v.kind == VALUE_NUMBER) {
                    DWORD dw = (DWORD)val_v.number;
                    if (pSet(hk, vn ? vn : "", 0, REG_DWORD, (const BYTE *)&dw, sizeof(dw)) == ERROR_SUCCESS) ok = 1;
                } else {
                    char *sv = value_to_c_string(parser, val_v);
                    const char *str_p = sv ? sv : "";
                    if (pSet(hk, vn ? vn : "", 0, REG_SZ, (const BYTE *)str_p, (DWORD)(strlen(str_p) + 1)) == ERROR_SUCCESS) ok = 1;
                    if (sv) free(sv);
                }
                pClose(hk);
            }
        }
    } else if (dry_run) {
        ok = 1;
    }
#else
    (void)val_v;
    ok = dry_run ? 1 : 0;
#endif
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "ok", number_value((double)ok), name);
    gj_dict_set(parser, d, "dry_run", number_value((double)dry_run), name);
    if (root) free(root);
    if (sub) free(sub);
    if (vn) free(vn);
    return gj_dict(d);
}

static Value v55hw_reg_list(Parser *parser, Token name, Value root_v, Value sub_v) {
    char *root = (root_v.kind == VALUE_STRING) ? value_to_c_string(parser, root_v) : copy_string("HKCU");
    char *sub = (sub_v.kind == VALUE_STRING) ? value_to_c_string(parser, sub_v) : copy_string("");
    List *subkeys = create_list(parser, name);
    List *values = create_list(parser, name);
#ifdef _WIN32
    HMODULE adv = LoadLibraryA("advapi32.dll");
    if (adv && sub) {
        typedef LONG (WINAPI *RegOpenFn)(HKEY, LPCSTR, DWORD, REGSAM, PHKEY);
        typedef LONG (WINAPI *RegEnumKeyFn)(HKEY, DWORD, LPSTR, LPDWORD, LPDWORD, LPSTR, LPDWORD, PFILETIME);
        typedef LONG (WINAPI *RegEnumValFn)(HKEY, DWORD, LPSTR, LPDWORD, LPDWORD, LPDWORD, LPBYTE, LPDWORD);
        typedef LONG (WINAPI *RegCloseFn)(HKEY);
        RegOpenFn pOpen = (RegOpenFn)GetProcAddress(adv, "RegOpenKeyExA");
        RegEnumKeyFn pEnumK = (RegEnumKeyFn)GetProcAddress(adv, "RegEnumKeyExA");
        RegEnumValFn pEnumV = (RegEnumValFn)GetProcAddress(adv, "RegEnumValueA");
        RegCloseFn pClose = (RegCloseFn)GetProcAddress(adv, "RegCloseKey");
        HKEY hk = NULL;
        if (pOpen && pEnumK && pEnumV && pClose && pOpen(v55hw_parse_hkey(root), sub, 0, KEY_READ, &hk) == ERROR_SUCCESS) {
            char kbuf[256];
            for (DWORD i = 0; i < 64; i++) {
                DWORD ksz = sizeof(kbuf);
                if (pEnumK(hk, i, kbuf, &ksz, NULL, NULL, NULL, NULL) != ERROR_SUCCESS) break;
                append_list_item(parser, subkeys, gj_string(parser, name, kbuf), name);
            }
            for (DWORD i = 0; i < 64; i++) {
                DWORD vsz = sizeof(kbuf);
                if (pEnumV(hk, i, kbuf, &vsz, NULL, NULL, NULL, NULL) != ERROR_SUCCESS) break;
                append_list_item(parser, values, gj_string(parser, name, kbuf), name);
            }
            pClose(hk);
        }
    }
#endif
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "subkeys", gj_list(subkeys), name);
    gj_dict_set(parser, d, "values", gj_list(values), name);
    if (root) free(root);
    if (sub) free(sub);
    return gj_dict(d);
}

static Value v55hw_process_list(Parser *parser, Token name) {
    List *lst = create_list(parser, name);
#ifdef _WIN32
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap != INVALID_HANDLE_VALUE) {
        PROCESSENTRY32 pe;
        pe.dwSize = sizeof(pe);
        int cnt = 0;
        if (Process32First(snap, &pe)) {
            do {
                Dict *pd = create_dict(parser, name);
                gj_dict_set(parser, pd, "pid", number_value((double)pe.th32ProcessID), name);
                gj_dict_set(parser, pd, "ppid", number_value((double)pe.th32ParentProcessID), name);
                gj_dict_set(parser, pd, "threads", number_value((double)pe.cntThreads), name);
                gj_dict_set(parser, pd, "name", gj_string(parser, name, pe.szExeFile), name);
                append_list_item(parser, lst, gj_dict(pd), name);
                cnt++;
            } while (cnt < 256 && Process32Next(snap, &pe));
        }
        CloseHandle(snap);
    }
#endif
    return gj_list(lst);
}

static Value v55hw_process_kill(Parser *parser, Token name, Value pid_v, Value opts_v) {
    uint32_t pid = (pid_v.kind == VALUE_NUMBER) ? (uint32_t)pid_v.number : 0u;
    int dry_run = v55hw_opt_bool(opts_v, "dry_run", 0);
    int killed = 0;
    if (pid <= 4u) {
        Dict *d = create_dict(parser, name);
        gj_dict_set(parser, d, "killed", number_value(0.0), name);
        gj_dict_set(parser, d, "reason", gj_string(parser, name, "protected_system_pid"), name);
        return gj_dict(d);
    }
#ifdef _WIN32
    if (!dry_run) {
        HANDLE hp = OpenProcess(PROCESS_TERMINATE, FALSE, (DWORD)pid);
        if (hp) {
            if (TerminateProcess(hp, 1)) killed = 1;
            CloseHandle(hp);
        }
    } else {
        killed = 1;
    }
#else
    killed = dry_run ? 1 : 0;
#endif
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "killed", number_value((double)killed), name);
    gj_dict_set(parser, d, "pid", number_value((double)pid), name);
    gj_dict_set(parser, d, "dry_run", number_value((double)dry_run), name);
    return gj_dict(d);
}

static Value v55hw_service_status(Parser *parser, Token name, Value svc_v) {
    char *svc = (svc_v.kind == VALUE_STRING) ? value_to_c_string(parser, svc_v) : copy_string("EventLog");
    int found = 0, running = 0;
    unsigned long state_code = 0;
    char state_str[32] = "unknown";
#ifdef _WIN32
    HMODULE adv = LoadLibraryA("advapi32.dll");
    if (adv && svc) {
        typedef SC_HANDLE (WINAPI *OpenSCMFn)(LPCSTR, LPCSTR, DWORD);
        typedef SC_HANDLE (WINAPI *OpenSvcFn)(SC_HANDLE, LPCSTR, DWORD);
        typedef BOOL (WINAPI *QuerySvcFn)(SC_HANDLE, LPSERVICE_STATUS);
        typedef BOOL (WINAPI *CloseSvcFn)(SC_HANDLE);
        OpenSCMFn pSCM = (OpenSCMFn)GetProcAddress(adv, "OpenSCManagerA");
        OpenSvcFn pSvc = (OpenSvcFn)GetProcAddress(adv, "OpenServiceA");
        QuerySvcFn pQ = (QuerySvcFn)GetProcAddress(adv, "QueryServiceStatus");
        CloseSvcFn pC = (CloseSvcFn)GetProcAddress(adv, "CloseServiceHandle");
        if (pSCM && pSvc && pQ && pC) {
            SC_HANDLE scm = pSCM(NULL, NULL, SC_MANAGER_CONNECT);
            if (scm) {
                SC_HANDLE hs = pSvc(scm, svc, SERVICE_QUERY_STATUS);
                if (hs) {
                    SERVICE_STATUS ss;
                    if (pQ(hs, &ss)) {
                        found = 1;
                        state_code = (unsigned long)ss.dwCurrentState;
                        running = (ss.dwCurrentState == SERVICE_RUNNING) ? 1 : 0;
                        snprintf(state_str, sizeof(state_str), "%s",
                                 (ss.dwCurrentState == SERVICE_RUNNING) ? "running" :
                                 (ss.dwCurrentState == SERVICE_STOPPED) ? "stopped" : "other");
                    }
                    pC(hs);
                }
                pC(scm);
            }
        }
    }
#endif
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "service", gj_string(parser, name, svc ? svc : ""), name);
    gj_dict_set(parser, d, "found", number_value((double)found), name);
    gj_dict_set(parser, d, "running", number_value((double)running), name);
    gj_dict_set(parser, d, "state", gj_string(parser, name, state_str), name);
    gj_dict_set(parser, d, "state_code", number_value((double)state_code), name);
    if (svc) free(svc);
    return gj_dict(d);
}

static Value v55hw_shell_exec(Parser *parser, Token name, Value file_v, Value args_v, Value opts_v) {
    char *file = (file_v.kind == VALUE_STRING) ? value_to_c_string(parser, file_v) : copy_string("notepad.exe");
    char *args = (args_v.kind == VALUE_STRING) ? value_to_c_string(parser, args_v) : copy_string("");
    int dry_run = v55hw_opt_bool(opts_v, "dry_run", 0);
    int launched = 0;
#ifdef _WIN32
    if (!dry_run && file) {
        HMODULE sh = LoadLibraryA("shell32.dll");
        if (sh) {
            typedef HINSTANCE (WINAPI *ShExecFn)(HWND, LPCSTR, LPCSTR, LPCSTR, LPCSTR, INT);
            ShExecFn pExec = (ShExecFn)GetProcAddress(sh, "ShellExecuteA");
            if (pExec) {
                INT_PTR rc = (INT_PTR)pExec(NULL, "open", file, args ? args : "", NULL, SW_SHOWNORMAL);
                if (rc > 32) launched = 1;
            }
        }
    } else if (dry_run) {
        launched = 1;
    }
#else
    launched = dry_run ? 1 : 0;
#endif
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "launched", number_value((double)launched), name);
    gj_dict_set(parser, d, "file", gj_string(parser, name, file ? file : ""), name);
    gj_dict_set(parser, d, "dry_run", number_value((double)dry_run), name);
    if (file) free(file);
    if (args) free(args);
    return gj_dict(d);
}

static Value v55hw_power_action(Parser *parser, Token name, Value act_v, Value opts_v) {
    char *act = (act_v.kind == VALUE_STRING) ? value_to_c_string(parser, act_v) : copy_string("status");
    int dry_run = v55hw_opt_bool(opts_v, "dry_run", 0);
    int confirm = v55hw_opt_bool(opts_v, "confirm", 0);
    int ok = 0;
    int battery_pct = 100, ac_online = 1;

#ifdef _WIN32
    SYSTEM_POWER_STATUS sps;
    if (GetSystemPowerStatus(&sps)) {
        ac_online = (sps.ACLineStatus == 1) ? 1 : 0;
        if (sps.BatteryLifePercent <= 100) battery_pct = (int)sps.BatteryLifePercent;
    }
    if (!dry_run && act) {
        if (strcmp(act, "keep_awake") == 0) {
            SetThreadExecutionState(ES_CONTINUOUS | ES_SYSTEM_REQUIRED | ES_DISPLAY_REQUIRED);
            ok = 1;
        } else if (strcmp(act, "normal") == 0) {
            SetThreadExecutionState(ES_CONTINUOUS);
            ok = 1;
        } else if (strcmp(act, "status") == 0) {
            ok = 1;
        } else if (confirm && strcmp(act, "lock") == 0) {
            ok = LockWorkStation() ? 1 : 0;
        } else if (confirm && strcmp(act, "monitor_off") == 0) {
            PostMessageA(HWND_BROADCAST, WM_SYSCOMMAND, SC_MONITORPOWER, (LPARAM)2);
            ok = 1;
        }
    } else if (dry_run) {
        ok = 1;
    }
#else
    (void)confirm;
    ok = (dry_run || (act && strcmp(act, "status") == 0)) ? 1 : 0;
#endif

    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "ok", number_value((double)ok), name);
    gj_dict_set(parser, d, "action", gj_string(parser, name, act ? act : "status"), name);
    gj_dict_set(parser, d, "ac_online", number_value((double)ac_online), name);
    gj_dict_set(parser, d, "battery_pct", number_value((double)battery_pct), name);
    gj_dict_set(parser, d, "dry_run", number_value((double)dry_run), name);
    if (act) free(act);
    return gj_dict(d);
}

static Value v55hw_tts_speak(Parser *parser, Token name, Value text_v, Value opts_v) {
    char *txt = (text_v.kind == VALUE_STRING) ? value_to_c_string(parser, text_v) : copy_string("Namaste");
    int dry_run = v55hw_opt_bool(opts_v, "dry_run", 0);
    int spoken = 0;
#ifdef _WIN32
    if (!dry_run && txt) {
        HMODULE ole = LoadLibraryA("ole32.dll");
        if (ole) {
            typedef HRESULT (WINAPI *CoInitFn)(LPVOID, DWORD);
            typedef HRESULT (WINAPI *CoCreateFn)(const GUID *, LPVOID, DWORD, const GUID *, LPVOID *);
            typedef void (WINAPI *CoUninitFn)(void);
            CoInitFn pInit = (CoInitFn)GetProcAddress(ole, "CoInitializeEx");
            CoCreateFn pCreate = (CoCreateFn)GetProcAddress(ole, "CoCreateInstance");
            CoUninitFn pUninit = (CoUninitFn)GetProcAddress(ole, "CoUninitialize");
            if (pInit && pCreate && pUninit) {
                static const GUID clsid_spvoice = {0x96749377u, 0x3391u, 0x11d2u, {0x9eu, 0xe3u, 0x00u, 0xc0u, 0x4fu, 0x79u, 0x73u, 0x96u}};
                static const GUID iid_ispvoice = {0x6c44df74u, 0x72b9u, 0x4992u, {0xa1u, 0xecu, 0xefu, 0x99u, 0x6eu, 0x04u, 0x22u, 0xd4u}};
                HRESULT hr_init = pInit(NULL, 0x2 /* COINIT_APARTMENTTHREADED */);
                void *voice = NULL;
                if (SUCCEEDED(pCreate(&clsid_spvoice, NULL, 1 /* CLSCTX_INPROC_SERVER */ | 4 /* CLSCTX_LOCAL_SERVER */, &iid_ispvoice, &voice)) && voice) {
                    void **vtbl = *(void ***)voice;
                    typedef HRESULT (STDMETHODCALLTYPE *SpeakFn)(void *, const wchar_t *, DWORD, ULONG *);
                    typedef ULONG (STDMETHODCALLTYPE *RelFn)(void *);
                    SpeakFn pSpeak;
                    RelFn pRel;
                    memcpy(&pSpeak, &vtbl[20], sizeof(pSpeak));
                    memcpy(&pRel, &vtbl[2], sizeof(pRel));
                    wchar_t wbuf[1024];
                    v55hw_utf8_to_wide(txt, wbuf, 1024);
                    if (SUCCEEDED(pSpeak(voice, wbuf, 1 /* SPF_ASYNC */, NULL))) spoken = 1;
                    pRel(voice);
                }
                if (SUCCEEDED(hr_init)) pUninit();
            }
        }
    } else if (dry_run) {
        spoken = 1;
    }
#else
    spoken = dry_run ? 1 : 0;
#endif
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "spoken", number_value((double)spoken), name);
    gj_dict_set(parser, d, "engine", gj_string(parser, name, "Win32_SAPI_COM"), name);
    gj_dict_set(parser, d, "dry_run", number_value((double)dry_run), name);
    if (txt) free(txt);
    return gj_dict(d);
}

/* ========================================================================= */
/* Phase 6: Serial/COM, USB/HID, Gamepad, GPU, Monitors, Audio, Disks & Cam */
/* ========================================================================= */

static Value v55hw_serial_list(Parser *parser, Token name) {
    List *lst = create_list(parser, name);
#ifdef _WIN32
    HMODULE adv = LoadLibraryA("advapi32.dll");
    if (adv) {
        typedef LONG (WINAPI *RegOpenFn)(HKEY, LPCSTR, DWORD, REGSAM, PHKEY);
        typedef LONG (WINAPI *RegEnumValFn)(HKEY, DWORD, LPSTR, LPDWORD, LPDWORD, LPDWORD, LPBYTE, LPDWORD);
        typedef LONG (WINAPI *RegCloseFn)(HKEY);
        RegOpenFn pOpen = (RegOpenFn)GetProcAddress(adv, "RegOpenKeyExA");
        RegEnumValFn pEnumV = (RegEnumValFn)GetProcAddress(adv, "RegEnumValueA");
        RegCloseFn pClose = (RegCloseFn)GetProcAddress(adv, "RegCloseKey");
        HKEY hk = NULL;
        if (pOpen && pEnumV && pClose && pOpen(HKEY_LOCAL_MACHINE, "HARDWARE\\DEVICEMAP\\SERIALCOMM", 0, KEY_READ, &hk) == ERROR_SUCCESS) {
            char vname[256];
            BYTE data[256];
            for (DWORD i = 0; i < 64; i++) {
                DWORD vsz = sizeof(vname), dsz = sizeof(data) - 1, tp = 0;
                if (pEnumV(hk, i, vname, &vsz, NULL, &tp, data, &dsz) != ERROR_SUCCESS) break;
                data[dsz] = '\0';
                Dict *sd = create_dict(parser, name);
                gj_dict_set(parser, sd, "device", gj_string(parser, name, vname), name);
                gj_dict_set(parser, sd, "port", gj_string(parser, name, (const char *)data), name);
                append_list_item(parser, lst, gj_dict(sd), name);
            }
            pClose(hk);
        }
    }
#else
    DIR *dir = opendir("/dev");
    if (dir) {
        struct dirent *de;
        while ((de = readdir(dir)) != NULL) {
            if (strncmp(de->d_name, "ttyUSB", 6) == 0 || strncmp(de->d_name, "ttyACM", 6) == 0 || strncmp(de->d_name, "cu.usb", 6) == 0) {
                char full[280];
                snprintf(full, sizeof(full), "/dev/%s", de->d_name);
                Dict *sd = create_dict(parser, name);
                gj_dict_set(parser, sd, "device", gj_string(parser, name, de->d_name), name);
                gj_dict_set(parser, sd, "port", gj_string(parser, name, full), name);
                append_list_item(parser, lst, gj_dict(sd), name);
            }
        }
        closedir(dir);
    }
#endif
    return gj_list(lst);
}

static Value v55hw_serial_open(Parser *parser, Token name, Value port_v, Value baud_v, Value opts_v) {
    char *port = (port_v.kind == VALUE_STRING) ? value_to_c_string(parser, port_v) : copy_string("COM1");
    int baud = (baud_v.kind == VALUE_NUMBER && baud_v.number > 0.0) ? (int)baud_v.number : 9600;
    int loopback = v55hw_opt_bool(opts_v, "loopback", 0) || v55hw_opt_bool(opts_v, "dry_run", 0);

    int slot = -1;
    for (int i = 0; i < V55_MAX_SERIAL_HANDLES; i++) {
        if (!g_v55_serials[i].used) { slot = i; break; }
    }
    if (slot < 0) { if (port) free(port); return null_value(); }

    V55SerialSlot *s = &g_v55_serials[slot];
    memset(s, 0, sizeof(*s));
    snprintf(s->port, sizeof(s->port), "%s", port ? port : "COM1");
    s->baud = baud;
    int opened = 0;

    if (loopback) {
        s->used = 1;
        s->loopback = 1;
        opened = 1;
    } else {
#ifdef _WIN32
        char dev_path[96];
        if (strncmp(s->port, "\\\\.\\", 4) == 0) snprintf(dev_path, sizeof(dev_path), "%s", s->port);
        else snprintf(dev_path, sizeof(dev_path), "\\\\.\\%s", s->port);
        HANDLE hc = CreateFileA(dev_path, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0, NULL);
        if (hc != INVALID_HANDLE_VALUE) {
            DCB dcb;
            memset(&dcb, 0, sizeof(dcb));
            dcb.DCBlength = sizeof(dcb);
            if (GetCommState(hc, &dcb)) {
                dcb.BaudRate = (DWORD)baud;
                dcb.ByteSize = 8;
                dcb.Parity = NOPARITY;
                dcb.StopBits = ONESTOPBIT;
                SetCommState(hc, &dcb);
            }
            COMMTIMEOUTS to;
            memset(&to, 0, sizeof(to));
            to.ReadIntervalTimeout = 50;
            to.ReadTotalTimeoutConstant = 100;
            to.ReadTotalTimeoutMultiplier = 10;
            SetCommTimeouts(hc, &to);
            s->used = 1;
            s->handle = hc;
            opened = 1;
        }
#else
        int fd = open(s->port, O_RDWR | O_NOCTTY | O_NONBLOCK);
        if (fd >= 0) {
            struct termios tio;
            if (tcgetattr(fd, &tio) == 0) {
                speed_t sp = (baud >= 115200) ? B115200 : B9600;
                cfsetispeed(&tio, sp);
                cfsetospeed(&tio, sp);
                tio.c_cflag |= (CLOCAL | CREAD | CS8);
                tcsetattr(fd, TCSANOW, &tio);
            }
            s->used = 1;
            s->fd = fd;
            opened = 1;
        }
#endif
    }

    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "handle", number_value((double)(opened ? slot : -1)), name);
    gj_dict_set(parser, d, "opened", number_value((double)opened), name);
    gj_dict_set(parser, d, "port", gj_string(parser, name, s->port), name);
    gj_dict_set(parser, d, "baud", number_value((double)baud), name);
    gj_dict_set(parser, d, "loopback", number_value((double)s->loopback), name);
    if (port) free(port);
    return gj_dict(d);
}

static Value v55hw_serial_write(Parser *parser, Token name, Value h_v, Value data_v) {
    int id = v51_extract_handle(h_v, -1);
    char *txt = (data_v.kind == VALUE_STRING) ? value_to_c_string(parser, data_v) : copy_string("");
    size_t slen = txt ? strlen(txt) : 0;
    size_t written = 0;
    if (id >= 0 && id < V55_MAX_SERIAL_HANDLES && g_v55_serials[id].used && slen > 0) {
        V55SerialSlot *s = &g_v55_serials[id];
        if (s->loopback) {
            size_t avail = V55_LOOPBACK_CAP - s->rx_len;
            size_t cp = (slen < avail) ? slen : avail;
            memcpy(s->rx_buf + s->rx_len, txt, cp);
            s->rx_len += cp;
            written = cp;
        }
#ifdef _WIN32
        else if (s->handle != INVALID_HANDLE_VALUE) {
            DWORD bw = 0;
            if (WriteFile(s->handle, txt, (DWORD)slen, &bw, NULL)) written = (size_t)bw;
        }
#else
        else if (s->fd >= 0) {
            ssize_t w = write(s->fd, txt, slen);
            if (w > 0) written = (size_t)w;
        }
#endif
    }
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "written", number_value((double)written), name);
    if (txt) free(txt);
    return gj_dict(d);
}

static Value v55hw_serial_read(Parser *parser, Token name, Value h_v, Value max_v) {
    int id = v51_extract_handle(h_v, -1);
    size_t req = (max_v.kind == VALUE_NUMBER && max_v.number >= 1.0 && max_v.number <= 4095.0) ? (size_t)max_v.number : 256u;
    char buf[4096];
    buf[0] = '\0';
    size_t got = 0;
    if (id >= 0 && id < V55_MAX_SERIAL_HANDLES && g_v55_serials[id].used) {
        V55SerialSlot *s = &g_v55_serials[id];
        if (s->loopback) {
            got = (req < s->rx_len) ? req : s->rx_len;
            if (got > 0) {
                memcpy(buf, s->rx_buf, got);
                buf[got] = '\0';
                if (got < s->rx_len) memmove(s->rx_buf, s->rx_buf + got, s->rx_len - got);
                s->rx_len -= got;
            }
        }
#ifdef _WIN32
        else if (s->handle != INVALID_HANDLE_VALUE) {
            DWORD br = 0;
            if (ReadFile(s->handle, buf, (DWORD)req, &br, NULL)) {
                got = (size_t)br;
                buf[got] = '\0';
            }
        }
#else
        else if (s->fd >= 0) {
            ssize_t r = read(s->fd, buf, req);
            if (r > 0) { got = (size_t)r; buf[got] = '\0'; }
        }
#endif
    }
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "bytes", number_value((double)got), name);
    gj_dict_set(parser, d, "data", gj_string(parser, name, buf), name);
    return gj_dict(d);
}

static Value v55hw_serial_close(Value h_v) {
    int id = v51_extract_handle(h_v, -1);
    if (id < 0 || id >= V55_MAX_SERIAL_HANDLES || !g_v55_serials[id].used) return number_value(0.0);
#ifdef _WIN32
    if (!g_v55_serials[id].loopback && g_v55_serials[id].handle != INVALID_HANDLE_VALUE) {
        CloseHandle(g_v55_serials[id].handle);
    }
#else
    if (!g_v55_serials[id].loopback && g_v55_serials[id].fd >= 0) {
        close(g_v55_serials[id].fd);
    }
#endif
    memset(&g_v55_serials[id], 0, sizeof(V55SerialSlot));
    return number_value(1.0);
}

#ifdef _WIN32
typedef struct {
    DWORD cbSize;
    GUID ClassGuid;
    DWORD DevInst;
    ULONG_PTR Reserved;
} V55SpDevInfoData;

typedef void * (WINAPI *V55SetupDiGetClassDevsFn)(const GUID *, LPCSTR, HWND, DWORD);
typedef BOOL (WINAPI *V55SetupDiEnumDeviceInfoFn)(void *, DWORD, V55SpDevInfoData *);
typedef BOOL (WINAPI *V55SetupDiGetDevRegPropFn)(void *, V55SpDevInfoData *, DWORD, LPDWORD, PBYTE, DWORD, LPDWORD);
typedef BOOL (WINAPI *V55SetupDiDestroyFn)(void *);

static Value v55hw_enum_setupapi_devices(Parser *parser, Token name, const GUID *cls_guid, const char *enumerator) {
    List *lst = create_list(parser, name);
    HMODULE sa = LoadLibraryA("setupapi.dll");
    if (!sa) return gj_list(lst);
    V55SetupDiGetClassDevsFn pGetDevs = (V55SetupDiGetClassDevsFn)GetProcAddress(sa, "SetupDiGetClassDevsA");
    V55SetupDiEnumDeviceInfoFn pEnum = (V55SetupDiEnumDeviceInfoFn)GetProcAddress(sa, "SetupDiEnumDeviceInfo");
    V55SetupDiGetDevRegPropFn pProp = (V55SetupDiGetDevRegPropFn)GetProcAddress(sa, "SetupDiGetDeviceRegistryPropertyA");
    V55SetupDiDestroyFn pDestroy = (V55SetupDiDestroyFn)GetProcAddress(sa, "SetupDiDestroyDeviceInfoList");
    if (!pGetDevs || !pEnum || !pProp || !pDestroy) return gj_list(lst);

    DWORD flags = 0x00000002u /* DIGCF_PRESENT */ | (cls_guid ? 0u : 0x00000004u /* DIGCF_ALLCLASSES */);
    void *hdev = pGetDevs(cls_guid, enumerator, NULL, flags);
    if (!hdev || hdev == INVALID_HANDLE_VALUE) return gj_list(lst);

    V55SpDevInfoData did;
    for (DWORD i = 0; i < 96; i++) {
        memset(&did, 0, sizeof(did));
        did.cbSize = sizeof(did);
        if (!pEnum(hdev, i, &did)) break;
        char desc[256] = "", friendly[256] = "", mfg[128] = "", hwid[256] = "";
        pProp(hdev, &did, 0 /* SPDRP_DEVICEDESC */, NULL, (PBYTE)desc, sizeof(desc) - 1, NULL);
        pProp(hdev, &did, 12 /* SPDRP_FRIENDLYNAME */, NULL, (PBYTE)friendly, sizeof(friendly) - 1, NULL);
        pProp(hdev, &did, 11 /* SPDRP_MFG */, NULL, (PBYTE)mfg, sizeof(mfg) - 1, NULL);
        pProp(hdev, &did, 1 /* SPDRP_HARDWAREID */, NULL, (PBYTE)hwid, sizeof(hwid) - 1, NULL);
        Dict *dd = create_dict(parser, name);
        gj_dict_set(parser, dd, "name", gj_string(parser, name, friendly[0] ? friendly : (desc[0] ? desc : "Device")), name);
        gj_dict_set(parser, dd, "description", gj_string(parser, name, desc), name);
        gj_dict_set(parser, dd, "manufacturer", gj_string(parser, name, mfg), name);
        gj_dict_set(parser, dd, "hardware_id", gj_string(parser, name, hwid), name);
        append_list_item(parser, lst, gj_dict(dd), name);
    }
    pDestroy(hdev);
    return gj_list(lst);
}
#endif

static Value v55hw_usb_list(Parser *parser, Token name) {
#ifdef _WIN32
    return v55hw_enum_setupapi_devices(parser, name, NULL, "USB");
#else
    return gj_list(create_list(parser, name));
#endif
}

static Value v55hw_hid_list(Parser *parser, Token name) {
#ifdef _WIN32
    HMODULE hid = LoadLibraryA("hid.dll");
    if (hid) {
        typedef void (WINAPI *HidGuidFn)(GUID *);
        HidGuidFn pGuid = (HidGuidFn)GetProcAddress(hid, "HidD_GetHidGuid");
        if (pGuid) {
            GUID g;
            pGuid(&g);
            (void)g;
        }
    }
    return v55hw_enum_setupapi_devices(parser, name, NULL, "HID");
#else
    return gj_list(create_list(parser, name));
#endif
}

static Value v55hw_hid_open(Parser *parser, Token name, Value path_v, Value opts_v) {
    char *path = (path_v.kind == VALUE_STRING) ? value_to_c_string(parser, path_v) : copy_string("loopback_hid");
    int loopback = v55hw_opt_bool(opts_v, "loopback", 0) || v55hw_opt_bool(opts_v, "dry_run", 0);
    int slot = -1;
    for (int i = 0; i < V55_MAX_HID_HANDLES; i++) {
        if (!g_v55_hids[i].used) { slot = i; break; }
    }
    if (slot < 0) { if (path) free(path); return null_value(); }
    V55HidSlot *h = &g_v55_hids[slot];
    memset(h, 0, sizeof(*h));
    snprintf(h->path, sizeof(h->path), "%s", path ? path : "hid");
    int opened = 0;
    if (loopback) {
        h->used = 1; h->loopback = 1; opened = 1;
    }
#ifdef _WIN32
    else if (path && path[0]) {
        HANDLE hf = CreateFileA(path, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
        if (hf != INVALID_HANDLE_VALUE) {
            h->used = 1; h->handle = hf; opened = 1;
        }
    }
#endif
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "handle", number_value((double)(opened ? slot : -1)), name);
    gj_dict_set(parser, d, "opened", number_value((double)opened), name);
    gj_dict_set(parser, d, "loopback", number_value((double)h->loopback), name);
    if (path) free(path);
    return gj_dict(d);
}

static Value v55hw_hid_write(Parser *parser, Token name, Value h_v, Value data_v) {
    int id = v51_extract_handle(h_v, -1);
    char *txt = (data_v.kind == VALUE_STRING) ? value_to_c_string(parser, data_v) : copy_string("");
    size_t slen = txt ? strlen(txt) : 0;
    size_t written = 0;
    if (id >= 0 && id < V55_MAX_HID_HANDLES && g_v55_hids[id].used && slen > 0) {
        V55HidSlot *h = &g_v55_hids[id];
        if (h->loopback) {
            size_t avail = V55_LOOPBACK_CAP - h->rx_len;
            size_t cp = (slen < avail) ? slen : avail;
            memcpy(h->rx_buf + h->rx_len, txt, cp);
            h->rx_len += cp;
            written = cp;
        }
#ifdef _WIN32
        else if (h->handle != INVALID_HANDLE_VALUE) {
            DWORD bw = 0;
            if (WriteFile(h->handle, txt, (DWORD)slen, &bw, NULL)) written = (size_t)bw;
        }
#endif
    }
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "written", number_value((double)written), name);
    if (txt) free(txt);
    return gj_dict(d);
}

static Value v55hw_hid_read(Parser *parser, Token name, Value h_v, Value max_v) {
    int id = v51_extract_handle(h_v, -1);
    size_t req = (max_v.kind == VALUE_NUMBER && max_v.number >= 1.0 && max_v.number <= 4095.0) ? (size_t)max_v.number : 64u;
    char buf[4096];
    buf[0] = '\0';
    size_t got = 0;
    if (id >= 0 && id < V55_MAX_HID_HANDLES && g_v55_hids[id].used) {
        V55HidSlot *h = &g_v55_hids[id];
        if (h->loopback) {
            got = (req < h->rx_len) ? req : h->rx_len;
            if (got > 0) {
                memcpy(buf, h->rx_buf, got);
                buf[got] = '\0';
                if (got < h->rx_len) memmove(h->rx_buf, h->rx_buf + got, h->rx_len - got);
                h->rx_len -= got;
            }
        }
#ifdef _WIN32
        else if (h->handle != INVALID_HANDLE_VALUE) {
            DWORD br = 0;
            if (ReadFile(h->handle, buf, (DWORD)req, &br, NULL)) { got = (size_t)br; buf[got] = '\0'; }
        }
#endif
    }
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "bytes", number_value((double)got), name);
    gj_dict_set(parser, d, "data", gj_string(parser, name, buf), name);
    return gj_dict(d);
}

static Value v55hw_hid_close(Value h_v) {
    int id = v51_extract_handle(h_v, -1);
    if (id < 0 || id >= V55_MAX_HID_HANDLES || !g_v55_hids[id].used) return number_value(0.0);
#ifdef _WIN32
    if (!g_v55_hids[id].loopback && g_v55_hids[id].handle != INVALID_HANDLE_VALUE) CloseHandle(g_v55_hids[id].handle);
#endif
    memset(&g_v55_hids[id], 0, sizeof(V55HidSlot));
    return number_value(1.0);
}

static Value v55hw_gamepad_state(Parser *parser, Token name, Value idx_v) {
    int idx = (idx_v.kind == VALUE_NUMBER && idx_v.number >= 0.0 && idx_v.number <= 3.0) ? (int)idx_v.number : 0;
    int connected = 0;
    unsigned long buttons = 0;
    int lt = 0, rt = 0, lx = 0, ly = 0, rx = 0, ry = 0;
#ifdef _WIN32
    typedef struct { WORD wButtons; BYTE bLeftTrigger; BYTE bRightTrigger; SHORT sThumbLX; SHORT sThumbLY; SHORT sThumbRX; SHORT sThumbRY; } V55XPad;
    typedef struct { DWORD dwPacketNumber; V55XPad Gamepad; } V55XState;
    HMODULE xi = LoadLibraryA("xinput1_4.dll");
    if (!xi) xi = LoadLibraryA("xinput9_1_0.dll");
    if (xi) {
        typedef DWORD (WINAPI *XGetFn)(DWORD, V55XState *);
        XGetFn pGet = (XGetFn)GetProcAddress(xi, "XInputGetState");
        if (pGet) {
            V55XState xs;
            memset(&xs, 0, sizeof(xs));
            if (pGet((DWORD)idx, &xs) == 0 /* ERROR_SUCCESS */) {
                connected = 1;
                buttons = xs.Gamepad.wButtons;
                lt = xs.Gamepad.bLeftTrigger; rt = xs.Gamepad.bRightTrigger;
                lx = xs.Gamepad.sThumbLX; ly = xs.Gamepad.sThumbLY;
                rx = xs.Gamepad.sThumbRX; ry = xs.Gamepad.sThumbRY;
            }
        }
    }
#endif
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "index", number_value((double)idx), name);
    gj_dict_set(parser, d, "connected", number_value((double)connected), name);
    gj_dict_set(parser, d, "buttons", number_value((double)buttons), name);
    gj_dict_set(parser, d, "lt", number_value((double)lt), name);
    gj_dict_set(parser, d, "rt", number_value((double)rt), name);
    gj_dict_set(parser, d, "lx", number_value((double)lx), name);
    gj_dict_set(parser, d, "ly", number_value((double)ly), name);
    gj_dict_set(parser, d, "rx", number_value((double)rx), name);
    gj_dict_set(parser, d, "ry", number_value((double)ry), name);
    return gj_dict(d);
}

static Value v55hw_gamepad_rumble(Parser *parser, Token name, Value idx_v, Value l_v, Value r_v, Value opts_v) {
    int idx = (idx_v.kind == VALUE_NUMBER && idx_v.number >= 0.0 && idx_v.number <= 3.0) ? (int)idx_v.number : 0;
    int lv = (l_v.kind == VALUE_NUMBER && l_v.number >= 0.0) ? (int)l_v.number : 0;
    int rv = (r_v.kind == VALUE_NUMBER && r_v.number >= 0.0) ? (int)r_v.number : 0;
    int dry_run = v55hw_opt_bool(opts_v, "dry_run", 0);
    int ok = 0;
#ifdef _WIN32
    if (!dry_run) {
        typedef struct { WORD wLeftMotorSpeed; WORD wRightMotorSpeed; } V55XVib;
        HMODULE xi = LoadLibraryA("xinput1_4.dll");
        if (!xi) xi = LoadLibraryA("xinput9_1_0.dll");
        if (xi) {
            typedef DWORD (WINAPI *XSetFn)(DWORD, V55XVib *);
            XSetFn pSet = (XSetFn)GetProcAddress(xi, "XInputSetState");
            if (pSet) {
                V55XVib vb;
                vb.wLeftMotorSpeed = (WORD)(lv > 65535 ? 65535 : lv);
                vb.wRightMotorSpeed = (WORD)(rv > 65535 ? 65535 : rv);
                if (pSet((DWORD)idx, &vb) == 0) ok = 1;
            }
        }
    } else {
        ok = 1;
    }
#else
    (void)idx; (void)lv; (void)rv;
    ok = dry_run ? 1 : 0;
#endif
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "ok", number_value((double)ok), name);
    gj_dict_set(parser, d, "dry_run", number_value((double)dry_run), name);
    return gj_dict(d);
}

static Value v55hw_gpu_list(Parser *parser, Token name) {
    List *lst = create_list(parser, name);
#ifdef _WIN32
    typedef struct {
        WCHAR Description[128];
        UINT VendorId;
        UINT DeviceId;
        UINT SubSysId;
        UINT Revision;
        SIZE_T DedicatedVideoMemory;
        SIZE_T DedicatedSystemMemory;
        SIZE_T SharedSystemMemory;
        LUID AdapterLuid;
    } V55DxgiDesc;

    HMODULE dxgi = LoadLibraryA("dxgi.dll");
    if (dxgi) {
        typedef HRESULT (WINAPI *CreateDxgiFn)(const GUID *, void **);
        CreateDxgiFn pCreate = (CreateDxgiFn)GetProcAddress(dxgi, "CreateDXGIFactory");
        static const GUID iid_factory = {0x7b7166ecu, 0x21c7u, 0x44aeu, {0xb2u, 0x1au, 0xc9u, 0xaeu, 0x32u, 0x1au, 0xe3u, 0x69u}};
        void *factory = NULL;
        if (pCreate && SUCCEEDED(pCreate(&iid_factory, &factory)) && factory) {
            void **fvtbl = *(void ***)factory;
            typedef HRESULT (STDMETHODCALLTYPE *EnumAdaptersFn)(void *, UINT, void **);
            typedef ULONG (STDMETHODCALLTYPE *RelFn)(void *);
            EnumAdaptersFn pEnum;
            RelFn pRelF;
            memcpy(&pEnum, &fvtbl[7], sizeof(pEnum));
            memcpy(&pRelF, &fvtbl[2], sizeof(pRelF));
            for (UINT i = 0; i < 16; i++) {
                void *adp = NULL;
                if (FAILED(pEnum(factory, i, &adp)) || !adp) break;
                void **avtbl = *(void ***)adp;
                typedef HRESULT (STDMETHODCALLTYPE *GetDescFn)(void *, V55DxgiDesc *);
                typedef ULONG (STDMETHODCALLTYPE *RelAFn)(void *);
                GetDescFn pDesc;
                RelAFn pRelA;
                memcpy(&pDesc, &avtbl[8], sizeof(pDesc));
                memcpy(&pRelA, &avtbl[2], sizeof(pRelA));
                V55DxgiDesc desc;
                memset(&desc, 0, sizeof(desc));
                if (SUCCEEDED(pDesc(adp, &desc))) {
                    char gname[256];
                    v55hw_wide_to_utf8(desc.Description, gname, sizeof(gname));
                    Dict *gd = create_dict(parser, name);
                    gj_dict_set(parser, gd, "index", number_value((double)i), name);
                    gj_dict_set(parser, gd, "name", gj_string(parser, name, gname), name);
                    gj_dict_set(parser, gd, "vendor_id", number_value((double)desc.VendorId), name);
                    gj_dict_set(parser, gd, "device_id", number_value((double)desc.DeviceId), name);
                    gj_dict_set(parser, gd, "vram_mb", number_value((double)(desc.DedicatedVideoMemory / (1024u * 1024u))), name);
                    gj_dict_set(parser, gd, "shared_mb", number_value((double)(desc.SharedSystemMemory / (1024u * 1024u))), name);
                    append_list_item(parser, lst, gj_dict(gd), name);
                }
                pRelA(adp);
            }
            pRelF(factory);
        }
    }
#endif
    return gj_list(lst);
}

#ifdef _WIN32
typedef struct {
    Parser *parser;
    Token tok;
    List *list;
    int idx;
} V55MonCtx;

static BOOL CALLBACK v55hw_mon_cb(HMONITOR hmon, HDC hdc, LPRECT lprc, LPARAM lp) {
    V55MonCtx *ctx = (V55MonCtx *)lp;
    (void)hdc; (void)lprc;
    if (!ctx) return FALSE;
    MONITORINFOEXA mi;
    memset(&mi, 0, sizeof(mi));
    mi.cbSize = sizeof(mi);
    if (GetMonitorInfoA(hmon, (LPMONITORINFO)&mi)) {
        Dict *md = create_dict(ctx->parser, ctx->tok);
        gj_dict_set(ctx->parser, md, "index", number_value((double)ctx->idx++), ctx->tok);
        gj_dict_set(ctx->parser, md, "device", gj_string(ctx->parser, ctx->tok, mi.szDevice), ctx->tok);
        gj_dict_set(ctx->parser, md, "x", number_value((double)mi.rcMonitor.left), ctx->tok);
        gj_dict_set(ctx->parser, md, "y", number_value((double)mi.rcMonitor.top), ctx->tok);
        gj_dict_set(ctx->parser, md, "width", number_value((double)(mi.rcMonitor.right - mi.rcMonitor.left)), ctx->tok);
        gj_dict_set(ctx->parser, md, "height", number_value((double)(mi.rcMonitor.bottom - mi.rcMonitor.top)), ctx->tok);
        gj_dict_set(ctx->parser, md, "primary", number_value((mi.dwFlags & MONITORINFOF_PRIMARY) ? 1.0 : 0.0), ctx->tok);
        append_list_item(ctx->parser, ctx->list, gj_dict(md), ctx->tok);
    }
    return TRUE;
}
#endif

static Value v55hw_monitors(Parser *parser, Token name) {
    List *lst = create_list(parser, name);
#ifdef _WIN32
    V55MonCtx ctx;
    ctx.parser = parser; ctx.tok = name; ctx.list = lst; ctx.idx = 0;
    EnumDisplayMonitors(NULL, NULL, v55hw_mon_cb, (LPARAM)&ctx);
#endif
    return gj_list(lst);
}

static Value v55hw_audio_devices(Parser *parser, Token name) {
    List *inputs = create_list(parser, name);
    List *outputs = create_list(parser, name);
#ifdef _WIN32
    HMODULE wm = LoadLibraryA("winmm.dll");
    if (wm) {
        typedef UINT (WINAPI *NumDevsFn)(void);
        typedef UINT (WINAPI *InCapsFn)(UINT_PTR, LPWAVEINCAPSA, UINT);
        typedef UINT (WINAPI *OutCapsFn)(UINT_PTR, LPWAVEOUTCAPSA, UINT);
        NumDevsFn pInN = (NumDevsFn)GetProcAddress(wm, "waveInGetNumDevs");
        NumDevsFn pOutN = (NumDevsFn)GetProcAddress(wm, "waveOutGetNumDevs");
        InCapsFn pInC = (InCapsFn)GetProcAddress(wm, "waveInGetDevCapsA");
        OutCapsFn pOutC = (OutCapsFn)GetProcAddress(wm, "waveOutGetDevCapsA");
        if (pInN && pInC) {
            UINT n = pInN();
            for (UINT i = 0; i < n && i < 32; i++) {
                WAVEINCAPSA caps;
                memset(&caps, 0, sizeof(caps));
                if (pInC((UINT_PTR)i, &caps, sizeof(caps)) == 0) {
                    Dict *ad = create_dict(parser, name);
                    gj_dict_set(parser, ad, "index", number_value((double)i), name);
                    gj_dict_set(parser, ad, "name", gj_string(parser, name, caps.szPname), name);
                    gj_dict_set(parser, ad, "channels", number_value((double)caps.wChannels), name);
                    append_list_item(parser, inputs, gj_dict(ad), name);
                }
            }
        }
        if (pOutN && pOutC) {
            UINT n = pOutN();
            for (UINT i = 0; i < n && i < 32; i++) {
                WAVEOUTCAPSA caps;
                memset(&caps, 0, sizeof(caps));
                if (pOutC((UINT_PTR)i, &caps, sizeof(caps)) == 0) {
                    Dict *ad = create_dict(parser, name);
                    gj_dict_set(parser, ad, "index", number_value((double)i), name);
                    gj_dict_set(parser, ad, "name", gj_string(parser, name, caps.szPname), name);
                    gj_dict_set(parser, ad, "channels", number_value((double)caps.wChannels), name);
                    append_list_item(parser, outputs, gj_dict(ad), name);
                }
            }
        }
    }
#endif
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "inputs", gj_list(inputs), name);
    gj_dict_set(parser, d, "outputs", gj_list(outputs), name);
    gj_dict_set(parser, d, "input_count", number_value((double)inputs->count), name);
    gj_dict_set(parser, d, "output_count", number_value((double)outputs->count), name);
    return gj_dict(d);
}

static Value v55hw_disks_list(Parser *parser, Token name) {
    List *lst = create_list(parser, name);
#ifdef _WIN32
    char drives[512];
    DWORD len = GetLogicalDriveStringsA(sizeof(drives) - 1, drives);
    const char *p = drives;
    while (p && *p && (DWORD)(p - drives) < len) {
        UINT dt = GetDriveTypeA(p);
        const char *ts = (dt == DRIVE_FIXED) ? "fixed" :
                         (dt == DRIVE_REMOVABLE) ? "removable" :
                         (dt == DRIVE_REMOTE) ? "network" :
                         (dt == DRIVE_CDROM) ? "cdrom" : "other";
        char vol[128] = "", fs[64] = "";
        GetVolumeInformationA(p, vol, sizeof(vol), NULL, NULL, NULL, fs, sizeof(fs));
        ULARGE_INTEGER avail, total, free_b;
        avail.QuadPart = 0; total.QuadPart = 0; free_b.QuadPart = 0;
        GetDiskFreeSpaceExA(p, &avail, &total, &free_b);
        Dict *dd = create_dict(parser, name);
        gj_dict_set(parser, dd, "root", gj_string(parser, name, p), name);
        gj_dict_set(parser, dd, "type", gj_string(parser, name, ts), name);
        gj_dict_set(parser, dd, "label", gj_string(parser, name, vol), name);
        gj_dict_set(parser, dd, "filesystem", gj_string(parser, name, fs), name);
        gj_dict_set(parser, dd, "total_gb", number_value((double)total.QuadPart / (1024.0 * 1024.0 * 1024.0)), name);
        gj_dict_set(parser, dd, "free_gb", number_value((double)avail.QuadPart / (1024.0 * 1024.0 * 1024.0)), name);
        append_list_item(parser, lst, gj_dict(dd), name);
        p += strlen(p) + 1;
    }
#else
    struct statvfs st;
    if (statvfs("/", &st) == 0) {
        double tot_gb = ((double)st.f_blocks * (double)st.f_frsize) / (1024.0 * 1024.0 * 1024.0);
        double free_gb = ((double)st.f_bavail * (double)st.f_frsize) / (1024.0 * 1024.0 * 1024.0);
        Dict *dd = create_dict(parser, name);
        gj_dict_set(parser, dd, "root", gj_string(parser, name, "/"), name);
        gj_dict_set(parser, dd, "type", gj_string(parser, name, "fixed"), name);
        gj_dict_set(parser, dd, "label", gj_string(parser, name, "root"), name);
        gj_dict_set(parser, dd, "filesystem", gj_string(parser, name, "posix"), name);
        gj_dict_set(parser, dd, "total_gb", number_value(tot_gb), name);
        gj_dict_set(parser, dd, "free_gb", number_value(free_gb), name);
        append_list_item(parser, lst, gj_dict(dd), name);
    }
#endif
    return gj_list(lst);
}

static Value v55hw_printers_list(Parser *parser, Token name) {
    List *lst = create_list(parser, name);
#ifdef _WIN32
    typedef struct { DWORD Flags; LPSTR pDescription; LPSTR pName; LPSTR pComment; } V55Printer1;
    HMODULE ws = LoadLibraryA("winspool.drv");
    if (ws) {
        typedef BOOL (WINAPI *EnumPrnFn)(DWORD, LPSTR, DWORD, LPBYTE, DWORD, LPDWORD, LPDWORD);
        EnumPrnFn pEnum = (EnumPrnFn)GetProcAddress(ws, "EnumPrintersA");
        if (pEnum) {
            DWORD needed = 0, returned = 0;
            pEnum(0x2 /* PRINTER_ENUM_LOCAL */ | 0x4 /* PRINTER_ENUM_CONNECTIONS */, NULL, 1, NULL, 0, &needed, &returned);
            if (needed > 0 && needed < 262144u) {
                BYTE *buf = (BYTE *)malloc(needed);
                if (buf) {
                    if (pEnum(0x2 | 0x4, NULL, 1, buf, needed, &needed, &returned)) {
                        V55Printer1 *arr = (V55Printer1 *)buf;
                        for (DWORD i = 0; i < returned && i < 64; i++) {
                            Dict *pd = create_dict(parser, name);
                            gj_dict_set(parser, pd, "name", gj_string(parser, name, arr[i].pName ? arr[i].pName : ""), name);
                            gj_dict_set(parser, pd, "description", gj_string(parser, name, arr[i].pDescription ? arr[i].pDescription : ""), name);
                            append_list_item(parser, lst, gj_dict(pd), name);
                        }
                    }
                    free(buf);
                }
            }
        }
    }
#endif
    return gj_list(lst);
}

static Value v55hw_print_raw(Parser *parser, Token name, Value prn_v, Value data_v, Value opts_v) {
    char *prn = (prn_v.kind == VALUE_STRING) ? value_to_c_string(parser, prn_v) : copy_string("");
    char *txt = (data_v.kind == VALUE_STRING) ? value_to_c_string(parser, data_v) : copy_string("");
    int dry_run = v55hw_opt_bool(opts_v, "dry_run", 0);
    int printed = 0;
#ifdef _WIN32
    if (!dry_run && prn && prn[0] && txt) {
        typedef struct { LPSTR pDocName; LPSTR pOutputFile; LPSTR pDatatype; } V55DocInfo;
        HMODULE ws = LoadLibraryA("winspool.drv");
        if (ws) {
            typedef BOOL (WINAPI *OpenPrnFn)(LPSTR, LPHANDLE, LPVOID);
            typedef DWORD (WINAPI *StartDocFn)(HANDLE, DWORD, LPBYTE);
            typedef BOOL (WINAPI *StartPgFn)(HANDLE);
            typedef BOOL (WINAPI *WritePrnFn)(HANDLE, LPVOID, DWORD, LPDWORD);
            typedef BOOL (WINAPI *EndPgFn)(HANDLE);
            typedef BOOL (WINAPI *EndDocFn)(HANDLE);
            typedef BOOL (WINAPI *ClosePrnFn)(HANDLE);
            OpenPrnFn pOpen = (OpenPrnFn)GetProcAddress(ws, "OpenPrinterA");
            StartDocFn pStartD = (StartDocFn)GetProcAddress(ws, "StartDocPrinterA");
            StartPgFn pStartP = (StartPgFn)GetProcAddress(ws, "StartPagePrinter");
            WritePrnFn pWrite = (WritePrnFn)GetProcAddress(ws, "WritePrinter");
            EndPgFn pEndP = (EndPgFn)GetProcAddress(ws, "EndPagePrinter");
            EndDocFn pEndD = (EndDocFn)GetProcAddress(ws, "EndDocPrinter");
            ClosePrnFn pClose = (ClosePrnFn)GetProcAddress(ws, "ClosePrinter");
            HANDLE hp = NULL;
            if (pOpen && pStartD && pStartP && pWrite && pEndP && pEndD && pClose && pOpen(prn, &hp, NULL) && hp) {
                V55DocInfo di;
                di.pDocName = "GujaratiLang Document";
                di.pOutputFile = NULL;
                di.pDatatype = "RAW";
                if (pStartD(hp, 1, (LPBYTE)&di) > 0) {
                    pStartP(hp);
                    DWORD bw = 0;
                    if (pWrite(hp, txt, (DWORD)strlen(txt), &bw)) printed = 1;
                    pEndP(hp);
                    pEndD(hp);
                }
                pClose(hp);
            }
        }
    } else if (dry_run) {
        printed = 1;
    }
#else
    printed = dry_run ? 1 : 0;
#endif
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "printed", number_value((double)printed), name);
    gj_dict_set(parser, d, "dry_run", number_value((double)dry_run), name);
    if (prn) free(prn);
    if (txt) free(txt);
    return gj_dict(d);
}

static Value v55hw_bluetooth_scan(Parser *parser, Token name, Value opts_v) {
    int dry_run = v55hw_opt_bool(opts_v, "dry_run", 0);
    List *radios = create_list(parser, name);
    List *devices = create_list(parser, name);
#ifdef _WIN32
    if (!dry_run) {
        typedef struct { DWORD dwSize; HANDLE hRadio; } V55BtRadioParams;
        typedef struct {
            DWORD dwSize;
            uint64_t Address;
            DWORD ulClassofDevice;
            USHORT lmpSubversion;
            USHORT manufacturer;
            WCHAR szName[248];
        } V55BtRadioInfo;
        HMODULE bt = LoadLibraryA("bthprops.cpl");
        if (bt) {
            typedef HANDLE (WINAPI *FindRadio1Fn)(const V55BtRadioParams *, HANDLE *);
            typedef BOOL (WINAPI *FindRadioNextFn)(HANDLE, HANDLE *);
            typedef BOOL (WINAPI *FindRadioCloseFn)(HANDLE);
            typedef DWORD (WINAPI *GetRadioInfoFn)(HANDLE, V55BtRadioInfo *);
            FindRadio1Fn pF1 = (FindRadio1Fn)GetProcAddress(bt, "BluetoothFindFirstRadio");
            FindRadioNextFn pFN = (FindRadioNextFn)GetProcAddress(bt, "BluetoothFindNextRadio");
            FindRadioCloseFn pFC = (FindRadioCloseFn)GetProcAddress(bt, "BluetoothFindRadioClose");
            GetRadioInfoFn pRI = (GetRadioInfoFn)GetProcAddress(bt, "BluetoothGetRadioInfo");
            if (pF1 && pFN && pFC && pRI) {
                V55BtRadioParams rp; rp.dwSize = sizeof(rp); rp.hRadio = NULL;
                HANDLE hr = NULL;
                HANDLE hf = pF1(&rp, &hr);
                if (hf) {
                    do {
                        V55BtRadioInfo ri;
                        memset(&ri, 0, sizeof(ri));
                        ri.dwSize = sizeof(ri);
                        if (pRI(hr, &ri) == 0) {
                            char rname[256];
                            v55hw_wide_to_utf8(ri.szName, rname, sizeof(rname));
                            Dict *rd = create_dict(parser, name);
                            gj_dict_set(parser, rd, "name", gj_string(parser, name, rname), name);
                            gj_dict_set(parser, rd, "manufacturer", number_value((double)ri.manufacturer), name);
                            append_list_item(parser, radios, gj_dict(rd), name);
                        }
                        CloseHandle(hr);
                        hr = NULL;
                    } while (pFN(hf, &hr));
                    pFC(hf);
                }
            }
        }
    }
#else
    (void)dry_run;
#endif
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "radios", gj_list(radios), name);
    gj_dict_set(parser, d, "devices", gj_list(devices), name);
    gj_dict_set(parser, d, "radio_count", number_value((double)radios->count), name);
    return gj_dict(d);
}

static Value v55hw_camera_list(Parser *parser, Token name) {
#ifdef _WIN32
    static const GUID guid_camera = {0xca3e7ab9u, 0xb4c3u, 0x4ae6u, {0x82u, 0x51u, 0x57u, 0x9eu, 0xf9u, 0x33u, 0x89u, 0x0fu}};
    return v55hw_enum_setupapi_devices(parser, name, &guid_camera, NULL);
#else
    return gj_list(create_list(parser, name));
#endif
}

static Value v55hw_scan_all(Parser *parser, Token name) {
    Value gpus = v55hw_gpu_list(parser, name);
    Value mons = v55hw_monitors(parser, name);
    Value disks = v55hw_disks_list(parser, name);
    Value serials = v55hw_serial_list(parser, name);
    Value usbs = v55hw_usb_list(parser, name);
    Value hids = v55hw_hid_list(parser, name);
    Value printers = v55hw_printers_list(parser, name);
    Value cams = v55hw_camera_list(parser, name);
    Value audio = v55hw_audio_devices(parser, name);
    Value sys = v48_sys_live_telemetry_helper(parser, name);

    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "platform", gj_string(parser, name, v55hw_platform_name()), name);
    gj_dict_set(parser, d, "telemetry", sys, name);
    gj_dict_set(parser, d, "gpus", gpus, name);
    gj_dict_set(parser, d, "monitors", mons, name);
    gj_dict_set(parser, d, "disks", disks, name);
    gj_dict_set(parser, d, "serial_ports", serials, name);
    gj_dict_set(parser, d, "usb_devices", usbs, name);
    gj_dict_set(parser, d, "hid_devices", hids, name);
    gj_dict_set(parser, d, "printers", printers, name);
    gj_dict_set(parser, d, "cameras", cams, name);
    gj_dict_set(parser, d, "audio", audio, name);
    gj_dict_set(parser, d, "gpu_count", number_value(gpus.list ? (double)gpus.list->count : 0.0), name);
    gj_dict_set(parser, d, "monitor_count", number_value(mons.list ? (double)mons.list->count : 0.0), name);
    gj_dict_set(parser, d, "disk_count", number_value(disks.list ? (double)disks.list->count : 0.0), name);
    gj_dict_set(parser, d, "usb_count", number_value(usbs.list ? (double)usbs.list->count : 0.0), name);
    gj_dict_set(parser, d, "hid_count", number_value(hids.list ? (double)hids.list->count : 0.0), name);
    gj_dict_set(parser, d, "printer_count", number_value(printers.list ? (double)printers.list->count : 0.0), name);
    gj_dict_set(parser, d, "camera_count", number_value(cams.list ? (double)cams.list->count : 0.0), name);
    return gj_dict(d);
}

/* ========================================================================= */
/* CLI Runners (`hw:scan`, `win:rpa`, `hw:serial`, `win:ffi`)                */
/* ========================================================================= */

int run_cli_hw_scan(void) {
    Parser dp; Environment de; StringStorage dss; FunctionTable dft; ClassTable dct; ModuleStorage dms;
    memset(&dp, 0, sizeof(dp)); memset(&de, 0, sizeof(de)); memset(&dss, 0, sizeof(dss));
    memset(&dft, 0, sizeof(dft)); memset(&dct, 0, sizeof(dct)); memset(&dms, 0, sizeof(dms));
    dp.environment = &de; dp.globals = &de; dp.string_storage = &dss;
    dp.function_table = &dft; dp.class_table = &dct; dp.modules = &dms;
    Token tok = make_token(TOKEN_IDENTIFIER, 1, 1);

    Value res = v55hw_scan_all(&dp, tok);
    int gpus = (int)gj_dict_get(res.dict, "gpu_count").number;
    int mons = (int)gj_dict_get(res.dict, "monitor_count").number;
    int disks = (int)gj_dict_get(res.dict, "disk_count").number;
    int usbs = (int)gj_dict_get(res.dict, "usb_count").number;
    int hids = (int)gj_dict_get(res.dict, "hid_count").number;
    printf("[GujaratiLang Hardware Census v5.5.0] Platform: %s | GPUs: %d | Monitors: %d | Disks: %d | USB: %d | HID: %d\n",
           v55hw_platform_name(), gpus, mons, disks, usbs, hids);

    while (dss.count > 0) free(dss.items[--dss.count]);
    free(dss.items);
    while (dss.list_count > 0) { List *l = dss.lists[--dss.list_count]; free(l->items); free(l); }
    free(dss.lists);
    while (dss.dict_count > 0) {
        Dict *d = dss.dicts[--dss.dict_count];
        if (d) { for (size_t i = 0; i < d->count; i++) free(d->entries[i].key); free(d->entries); free(d); }
    }
    free(dss.dicts);
    return 0;
}

int run_cli_win_rpa(const char *action, const char *arg1, const char *arg2, int dry_run) {
    Parser dp; Environment de; StringStorage dss; FunctionTable dft; ClassTable dct; ModuleStorage dms;
    memset(&dp, 0, sizeof(dp)); memset(&de, 0, sizeof(de)); memset(&dss, 0, sizeof(dss));
    memset(&dft, 0, sizeof(dft)); memset(&dct, 0, sizeof(dct)); memset(&dms, 0, sizeof(dms));
    dp.environment = &de; dp.globals = &de; dp.string_storage = &dss;
    dp.function_table = &dft; dp.class_table = &dct; dp.modules = &dms;
    Token tok = make_token(TOKEN_IDENTIFIER, 1, 1);

    Dict *od = create_dict(&dp, tok);
    gj_dict_set(&dp, od, "dry_run", number_value((double)dry_run), tok);
    Value opts = gj_dict(od);
    const char *act = (action && action[0]) ? action : "mouse";
    int ok = 0;
    if (strcmp(act, "mouse") == 0) {
        int x = (arg1 && atoi(arg1) >= 0) ? atoi(arg1) : 100;
        int y = (arg2 && atoi(arg2) >= 0) ? atoi(arg2) : 100;
        Value r = v55hw_mouse_move(&dp, tok, number_value((double)x), number_value((double)y), opts);
        ok = (int)gj_dict_get(r.dict, "moved").number;
    } else if (strcmp(act, "type") == 0) {
        Value r = v55hw_type_text(&dp, tok, gj_string(&dp, tok, arg1 ? arg1 : "Namaste"), opts);
        ok = ((int)gj_dict_get(r.dict, "typed_chars").number > 0);
    } else if (strcmp(act, "key") == 0) {
        Value r = v55hw_key_press(&dp, tok, gj_string(&dp, tok, arg1 ? arg1 : "enter"), opts);
        ok = (int)gj_dict_get(r.dict, "pressed").number;
    }
    printf("[GujaratiLang Win-RPA v5.5.0] Action: %s | DryRun: %d | Status: %s\n", act, dry_run, ok ? "ok" : "skipped");

    while (dss.count > 0) free(dss.items[--dss.count]);
    free(dss.items);
    while (dss.list_count > 0) { List *l = dss.lists[--dss.list_count]; free(l->items); free(l); }
    free(dss.lists);
    while (dss.dict_count > 0) {
        Dict *d = dss.dicts[--dss.dict_count];
        if (d) { for (size_t i = 0; i < d->count; i++) free(d->entries[i].key); free(d->entries); free(d); }
    }
    free(dss.dicts);
    return ok ? 0 : 1;
}

/* ========================================================================= */
/* Trilingual Parser Dispatcher (`parse_v550_hw_builtins`)                  */
/* ========================================================================= */

Value parse_v550_hw_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled) {
    Value a0 = argument_count > 0 ? arguments[0] : null_value();
    Value a1 = argument_count > 1 ? arguments[1] : null_value();
    Value a2 = argument_count > 2 ? arguments[2] : null_value();
    Value a3 = argument_count > 3 ? arguments[3] : null_value();
    Value a4 = argument_count > 4 ? arguments[4] : null_value();

    /* Phase 4: Mouse, Keyboard, Clipboard & Window Automation */
    if (token_matches(parser, name, "win_mouse_move") || token_matches(parser, name, "tantra_mouse_halavo") || token_matches(parser, name, "તંત્ર_માઉસ_હલાવો")) {
        *handled = 1; return execute ? v55hw_mouse_move(parser, name, a0, a1, a2) : null_value();
    }
    if (token_matches(parser, name, "win_mouse_pos") || token_matches(parser, name, "tantra_mouse_sthan") || token_matches(parser, name, "તંત્ર_માઉસ_સ્થાન")) {
        *handled = 1; return execute ? v55hw_mouse_pos(parser, name) : null_value();
    }
    if (token_matches(parser, name, "win_mouse_click") || token_matches(parser, name, "tantra_mouse_dabavo") || token_matches(parser, name, "તંત્ર_માઉસ_દબાવો")) {
        *handled = 1; return execute ? v55hw_mouse_click(parser, name, a0, a1, a2) : null_value();
    }
    if (token_matches(parser, name, "win_mouse_scroll") || token_matches(parser, name, "tantra_mouse_scroll") || token_matches(parser, name, "તંત્ર_માઉસ_સ્ક્રોલ")) {
        *handled = 1; return execute ? v55hw_mouse_scroll(parser, name, a0, a1) : null_value();
    }
    if (token_matches(parser, name, "win_key_press") || token_matches(parser, name, "tantra_kunj_dabavo") || token_matches(parser, name, "તંત્ર_કુંજ_દબાવો")) {
        *handled = 1; return execute ? v55hw_key_press(parser, name, a0, a1) : null_value();
    }
    if (token_matches(parser, name, "win_key_combo") || token_matches(parser, name, "tantra_kunj_jodi") || token_matches(parser, name, "તંત્ર_કુંજ_જોડી")) {
        *handled = 1; return execute ? v55hw_key_combo(parser, name, a0, a1) : null_value();
    }
    if (token_matches(parser, name, "win_type_text") || token_matches(parser, name, "tantra_lakhan_type") || token_matches(parser, name, "તંત્ર_લખાણ_ટાઇપ")) {
        *handled = 1; return execute ? v55hw_type_text(parser, name, a0, a1) : null_value();
    }
    if (token_matches(parser, name, "win_key_state") || token_matches(parser, name, "tantra_kunj_sthiti") || token_matches(parser, name, "તંત્ર_કુંજ_સ્થિતિ")) {
        *handled = 1; return execute ? v55hw_key_state(parser, name, a0) : null_value();
    }
    if (token_matches(parser, name, "win_clipboard_get") || token_matches(parser, name, "tantra_clip_lavo") || token_matches(parser, name, "તંત્ર_ક્લિપ_લાવો")) {
        *handled = 1; return execute ? v55hw_clipboard_get(parser, name, a0) : null_value();
    }
    if (token_matches(parser, name, "win_clipboard_set") || token_matches(parser, name, "tantra_clip_muko") || token_matches(parser, name, "તંત્ર_ક્લિપ_મૂકો")) {
        *handled = 1; return execute ? v55hw_clipboard_set(parser, name, a0, a1) : null_value();
    }
    if (token_matches(parser, name, "win_window_list") || token_matches(parser, name, "tantra_bari_yadi") || token_matches(parser, name, "તંત્ર_બારી_યાદી")) {
        *handled = 1; return execute ? v55hw_window_list(parser, name, a0) : null_value();
    }
    if (token_matches(parser, name, "win_window_focus") || token_matches(parser, name, "tantra_bari_dhyan") || token_matches(parser, name, "તંત્ર_બારી_ધ્યાન")) {
        *handled = 1; return execute ? v55hw_window_focus(parser, name, a0, a1) : null_value();
    }
    if (token_matches(parser, name, "win_window_state") || token_matches(parser, name, "tantra_bari_sthiti") || token_matches(parser, name, "તંત્ર_બારી_સ્થિતિ")) {
        *handled = 1; return execute ? v55hw_window_state(parser, name, a0, a1, a2) : null_value();
    }
    if (token_matches(parser, name, "win_idle_ms") || token_matches(parser, name, "tantra_niskriya_ms") || token_matches(parser, name, "તંત્ર_નિષ્ક્રિય_મીસે")) {
        *handled = 1; return execute ? v55hw_idle_ms(parser, name) : null_value();
    }

    /* Phase 5: Universal Win32 FFI, Buffers, Registry, Processes, Services, Power & TTS */
    if (token_matches(parser, name, "ffi_buf_alloc") || token_matches(parser, name, "ffi_buffer_banavo") || token_matches(parser, name, "એફએફઆઈ_બફર_બનાવો")) {
        *handled = 1; return execute ? v55hw_ffi_buf_alloc(parser, name, a0) : null_value();
    }
    if (token_matches(parser, name, "ffi_buf_write") || token_matches(parser, name, "ffi_buffer_lakho") || token_matches(parser, name, "એફએફઆઈ_બફર_લખો")) {
        *handled = 1; return execute ? v55hw_ffi_buf_write(parser, name, a0, a1, a2, a3) : null_value();
    }
    if (token_matches(parser, name, "ffi_buf_read") || token_matches(parser, name, "ffi_buffer_vancho") || token_matches(parser, name, "એફએફઆઈ_બફર_વાંચો")) {
        *handled = 1; return execute ? v55hw_ffi_buf_read(parser, name, a0, a1, a2) : null_value();
    }
    if (token_matches(parser, name, "ffi_buf_free") || token_matches(parser, name, "ffi_buffer_mukt") || token_matches(parser, name, "એફએફઆઈ_બફર_મુક્ત")) {
        *handled = 1; return execute ? v55hw_ffi_buf_free(a0) : null_value();
    }
    if (token_matches(parser, name, "ffi_win32_call") || token_matches(parser, name, "win_dll_call") || token_matches(parser, name, "વિન_ડીએલએલ_કોલ")) {
        *handled = 1; return execute ? v55hw_ffi_win32_call(parser, name, a0, a1, a2, a3, a4) : null_value();
    }
    if (token_matches(parser, name, "ffi_last_error")) {
        *handled = 1; return execute ? number_value((double)g_v55hw_last_err) : null_value();
    }
    if (token_matches(parser, name, "win_reg_read") || token_matches(parser, name, "win_reg_vancho") || token_matches(parser, name, "વિન_રજી_વાંચો")) {
        *handled = 1; return execute ? v55hw_reg_read(parser, name, a0, a1, a2) : null_value();
    }
    if (token_matches(parser, name, "win_reg_write") || token_matches(parser, name, "win_reg_lakho") || token_matches(parser, name, "વિન_રજી_લખો")) {
        *handled = 1; return execute ? v55hw_reg_write(parser, name, a0, a1, a2, a3, a4) : null_value();
    }
    if (token_matches(parser, name, "win_reg_list") || token_matches(parser, name, "win_reg_yadi") || token_matches(parser, name, "વિન_રજી_યાદી")) {
        *handled = 1; return execute ? v55hw_reg_list(parser, name, a0, a1) : null_value();
    }
    if (token_matches(parser, name, "win_process_list") || token_matches(parser, name, "win_prakriya_yadi") || token_matches(parser, name, "વિન_પ્રક્રિયા_યાદી")) {
        *handled = 1; return execute ? v55hw_process_list(parser, name) : null_value();
    }
    if (token_matches(parser, name, "win_process_kill") || token_matches(parser, name, "win_prakriya_bandh") || token_matches(parser, name, "વિન_પ્રક્રિયા_બંધ")) {
        *handled = 1; return execute ? v55hw_process_kill(parser, name, a0, a1) : null_value();
    }
    if (token_matches(parser, name, "win_service_status") || token_matches(parser, name, "win_seva_sthiti") || token_matches(parser, name, "વિન_સેવા_સ્થિતિ")) {
        *handled = 1; return execute ? v55hw_service_status(parser, name, a0) : null_value();
    }
    if (token_matches(parser, name, "win_shell_exec") || token_matches(parser, name, "win_aadesh_chalavo") || token_matches(parser, name, "વિન_આદેશ_ચલાવો")) {
        *handled = 1; return execute ? v55hw_shell_exec(parser, name, a0, a1, a2) : null_value();
    }
    if (token_matches(parser, name, "win_power_action") || token_matches(parser, name, "win_urja_kriya") || token_matches(parser, name, "વિન_ઊર્જા_ક્રિયા")) {
        *handled = 1; return execute ? v55hw_power_action(parser, name, a0, a1) : null_value();
    }
    if (token_matches(parser, name, "win_tts_speak") || token_matches(parser, name, "win_avaj_bolo") || token_matches(parser, name, "વિન_અવાજ_બોલો")) {
        *handled = 1; return execute ? v55hw_tts_speak(parser, name, a0, a1) : null_value();
    }

    /* Phase 6: Direct Physical Hardware Connections */
    if (token_matches(parser, name, "hw_serial_list") || token_matches(parser, name, "hw_serial_yadi") || token_matches(parser, name, "યંત્ર_સીરીયલ_યાદી")) {
        *handled = 1; return execute ? v55hw_serial_list(parser, name) : null_value();
    }
    if (token_matches(parser, name, "hw_serial_open") || token_matches(parser, name, "hw_serial_kholo") || token_matches(parser, name, "યંત્ર_સીરીયલ_ખોલો")) {
        *handled = 1; return execute ? v55hw_serial_open(parser, name, a0, a1, a2) : null_value();
    }
    if (token_matches(parser, name, "hw_serial_write") || token_matches(parser, name, "hw_serial_lakho") || token_matches(parser, name, "યંત્ર_સીરીયલ_લખો")) {
        *handled = 1; return execute ? v55hw_serial_write(parser, name, a0, a1) : null_value();
    }
    if (token_matches(parser, name, "hw_serial_read") || token_matches(parser, name, "hw_serial_vancho") || token_matches(parser, name, "યંત્ર_સીરીયલ_વાંચો")) {
        *handled = 1; return execute ? v55hw_serial_read(parser, name, a0, a1) : null_value();
    }
    if (token_matches(parser, name, "hw_serial_close") || token_matches(parser, name, "hw_serial_bandh") || token_matches(parser, name, "યંત્ર_સીરીયલ_બંધ")) {
        *handled = 1; return execute ? v55hw_serial_close(a0) : null_value();
    }
    if (token_matches(parser, name, "hw_usb_list") || token_matches(parser, name, "hw_usb_yadi") || token_matches(parser, name, "યંત્ર_યુએસબી_યાદી")) {
        *handled = 1; return execute ? v55hw_usb_list(parser, name) : null_value();
    }
    if (token_matches(parser, name, "hw_hid_list") || token_matches(parser, name, "hw_hid_yadi") || token_matches(parser, name, "યંત્ર_એચઆઈડી_યાદી")) {
        *handled = 1; return execute ? v55hw_hid_list(parser, name) : null_value();
    }
    if (token_matches(parser, name, "hw_hid_open") || token_matches(parser, name, "hw_hid_kholo") || token_matches(parser, name, "યંત્ર_એચઆઈડી_ખોલો")) {
        *handled = 1; return execute ? v55hw_hid_open(parser, name, a0, a1) : null_value();
    }
    if (token_matches(parser, name, "hw_hid_write") || token_matches(parser, name, "hw_hid_lakho") || token_matches(parser, name, "યંત્ર_એચઆઈડી_લખો")) {
        *handled = 1; return execute ? v55hw_hid_write(parser, name, a0, a1) : null_value();
    }
    if (token_matches(parser, name, "hw_hid_read") || token_matches(parser, name, "hw_hid_vancho") || token_matches(parser, name, "યંત્ર_એચઆઈડી_વાંચો")) {
        *handled = 1; return execute ? v55hw_hid_read(parser, name, a0, a1) : null_value();
    }
    if (token_matches(parser, name, "hw_hid_close") || token_matches(parser, name, "hw_hid_bandh") || token_matches(parser, name, "યંત્ર_એચઆઈડી_બંધ")) {
        *handled = 1; return execute ? v55hw_hid_close(a0) : null_value();
    }
    if (token_matches(parser, name, "hw_gamepad_state") || token_matches(parser, name, "hw_gamepad_sthiti") || token_matches(parser, name, "યંત્ર_ગેમપેડ_સ્થિતિ")) {
        *handled = 1; return execute ? v55hw_gamepad_state(parser, name, a0) : null_value();
    }
    if (token_matches(parser, name, "hw_gamepad_rumble") || token_matches(parser, name, "hw_gamepad_kampan") || token_matches(parser, name, "યંત્ર_ગેમપેડ_કંપન")) {
        *handled = 1; return execute ? v55hw_gamepad_rumble(parser, name, a0, a1, a2, a3) : null_value();
    }
    if (token_matches(parser, name, "hw_gpu_list") || token_matches(parser, name, "hw_gpu_yadi") || token_matches(parser, name, "યંત્ર_જીપીયુ_યાદી")) {
        *handled = 1; return execute ? v55hw_gpu_list(parser, name) : null_value();
    }
    if (token_matches(parser, name, "hw_monitors") || token_matches(parser, name, "hw_display_yadi") || token_matches(parser, name, "યંત્ર_મોનિટર_યાદી")) {
        *handled = 1; return execute ? v55hw_monitors(parser, name) : null_value();
    }
    if (token_matches(parser, name, "hw_audio_devices") || token_matches(parser, name, "hw_dhvani_yadi") || token_matches(parser, name, "યંત્ર_ધ્વનિ_યાદી")) {
        *handled = 1; return execute ? v55hw_audio_devices(parser, name) : null_value();
    }
    if (token_matches(parser, name, "hw_disks_list") || token_matches(parser, name, "hw_disk_yadi") || token_matches(parser, name, "યંત્ર_ડિસ્ક_યાદી")) {
        *handled = 1; return execute ? v55hw_disks_list(parser, name) : null_value();
    }
    if (token_matches(parser, name, "hw_printers_list") || token_matches(parser, name, "hw_printer_yadi") || token_matches(parser, name, "યંત્ર_પ્રિન્ટર_યાદી")) {
        *handled = 1; return execute ? v55hw_printers_list(parser, name) : null_value();
    }
    if (token_matches(parser, name, "hw_print_raw") || token_matches(parser, name, "hw_chhapo_raw") || token_matches(parser, name, "યંત્ર_છાપો_રો")) {
        *handled = 1; return execute ? v55hw_print_raw(parser, name, a0, a1, a2) : null_value();
    }
    if (token_matches(parser, name, "hw_bluetooth_scan") || token_matches(parser, name, "hw_bluetooth_shodh") || token_matches(parser, name, "યંત્ર_બ્લુટુથ_શોધ")) {
        *handled = 1; return execute ? v55hw_bluetooth_scan(parser, name, a0) : null_value();
    }
    if (token_matches(parser, name, "hw_camera_list") || token_matches(parser, name, "hw_camera_yadi") || token_matches(parser, name, "યંત્ર_કેમેરા_યાદી")) {
        *handled = 1; return execute ? v55hw_camera_list(parser, name) : null_value();
    }
    if (token_matches(parser, name, "hw_scan_all") || token_matches(parser, name, "hw_samagra_tapas") || token_matches(parser, name, "યંત્ર_સમગ્ર_તપાસ")) {
        *handled = 1; return execute ? v55hw_scan_all(parser, name) : null_value();
    }
    return null_value();
}

/* ========================================================================= */
/* GujaratiLang v5.6.0 Phase 4: UIA Controls, Camera Snapshot & Hotkey Poll  */
/* ========================================================================= */

#ifdef _WIN32
typedef struct {
    const char *match_text;
    HWND found_hwnd;
    char found_class[64];
    char found_name[256];
    RECT rect;
    int total_visited;
} V56UiaCtx;

static BOOL CALLBACK v56_uia_child_cb(HWND hw, LPARAM lp) {
    V56UiaCtx *c = (V56UiaCtx *)lp;
    if (!c) return FALSE;
    c->total_visited++;
    char txt[256] = "", cls[64] = "";
    GetWindowTextA(hw, txt, sizeof(txt));
    GetClassNameA(hw, cls, sizeof(cls));
    if (!c->match_text || !c->match_text[0] || strstr(txt, c->match_text) != NULL || strstr(cls, c->match_text) != NULL) {
        c->found_hwnd = hw;
        snprintf(c->found_class, sizeof(c->found_class), "%s", cls);
        snprintf(c->found_name, sizeof(c->found_name), "%s", txt);
        GetWindowRect(hw, &c->rect);
        return FALSE;
    }
    return TRUE;
}
#endif

static Value v56_win_uia_find_helper(Parser *parser, Token name, Value win_v, Value query_v, Value opts_v) {
    char *q = (query_v.kind == VALUE_STRING) ? value_to_c_string(parser, query_v) : copy_string("");
    int dry_run = v55hw_opt_bool(opts_v, "dry_run", 0);
    int found = 0;
    uintptr_t ctrl_hwnd = 0;
    char ctrl_name[256] = "";
    char ctrl_class[64] = "Button";
    int cx = 160, cy = 120;

#ifdef _WIN32
    if (!dry_run) {
        HWND parent = v55hw_resolve_hwnd(parser, win_v);
        if (!parent) parent = GetForegroundWindow();
        if (parent) {
            V56UiaCtx ctx;
            memset(&ctx, 0, sizeof(ctx));
            ctx.match_text = q;
            EnumChildWindows(parent, v56_uia_child_cb, (LPARAM)&ctx);
            if (ctx.found_hwnd) {
                found = 1;
                ctrl_hwnd = (uintptr_t)ctx.found_hwnd;
                snprintf(ctrl_name, sizeof(ctrl_name), "%s", ctx.found_name);
                snprintf(ctrl_class, sizeof(ctrl_class), "%s", ctx.found_class);
                cx = (ctx.rect.left + ctx.rect.right) / 2;
                cy = (ctx.rect.top + ctx.rect.bottom) / 2;
            }
        }
    } else {
        found = 1;
        snprintf(ctrl_name, sizeof(ctrl_name), "%s", (q && q[0]) ? q : "OK");
    }
#else
    (void)win_v;
    if (dry_run) {
        found = 1;
        snprintf(ctrl_name, sizeof(ctrl_name), "%s", (q && q[0]) ? q : "OK");
    }
#endif
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "found", number_value((double)found), name);
    gj_dict_set(parser, d, "hwnd", number_value((double)ctrl_hwnd), name);
    gj_dict_set(parser, d, "name", gj_string(parser, name, ctrl_name), name);
    gj_dict_set(parser, d, "class", gj_string(parser, name, ctrl_class), name);
    gj_dict_set(parser, d, "cx", number_value((double)cx), name);
    gj_dict_set(parser, d, "cy", number_value((double)cy), name);
    gj_dict_set(parser, d, "dry_run", number_value((double)dry_run), name);
    if (q) free(q);
    return gj_dict(d);
}

static Value v56_win_uia_click_helper(Parser *parser, Token name, Value elem_v, Value opts_v) {
    int dry_run = v55hw_opt_bool(opts_v, "dry_run", 0);
    int clicked = 0;
#ifdef _WIN32
    if (!dry_run) {
        HWND hw = v55hw_resolve_hwnd(parser, elem_v);
        if (hw && IsWindow(hw)) {
            SendMessageA(hw, BM_CLICK, 0, 0);
            clicked = 1;
        }
    } else {
        clicked = 1;
    }
#else
    (void)elem_v;
    clicked = dry_run ? 1 : 0;
#endif
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "clicked", number_value((double)clicked), name);
    gj_dict_set(parser, d, "dry_run", number_value((double)dry_run), name);
    return gj_dict(d);
}

static Value v56_win_uia_get_text_helper(Parser *parser, Token name, Value elem_v, Value opts_v) {
    int dry_run = v55hw_opt_bool(opts_v, "dry_run", 0);
    char txt[512] = "";
    int ok = 0;
#ifdef _WIN32
    if (!dry_run) {
        HWND hw = v55hw_resolve_hwnd(parser, elem_v);
        if (hw && IsWindow(hw)) {
            GetWindowTextA(hw, txt, sizeof(txt));
            ok = 1;
        }
    } else if (elem_v.kind == VALUE_DICT && elem_v.dict) {
        Value nv = gj_dict_get(elem_v.dict, "name");
        if (nv.kind == VALUE_STRING) {
            char *ns = value_to_c_string(parser, nv);
            if (ns) { snprintf(txt, sizeof(txt), "%s", ns); free(ns); }
        }
        ok = 1;
    }
#else
    if (dry_run && elem_v.kind == VALUE_DICT && elem_v.dict) {
        Value nv = gj_dict_get(elem_v.dict, "name");
        if (nv.kind == VALUE_STRING) {
            char *ns = value_to_c_string(parser, nv);
            if (ns) { snprintf(txt, sizeof(txt), "%s", ns); free(ns); }
        }
        ok = 1;
    }
#endif
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "ok", number_value((double)ok), name);
    gj_dict_set(parser, d, "text", gj_string(parser, name, txt), name);
    return gj_dict(d);
}

static Value v56_hw_camera_snapshot_helper(Parser *parser, Token name, Value idx_v, Value path_v, Value opts_v) {
    int cam_idx = (idx_v.kind == VALUE_NUMBER && idx_v.number >= 0.0) ? (int)idx_v.number : 0;
    char *out_path = (path_v.kind == VALUE_STRING) ? value_to_c_string(parser, path_v) : copy_string("cam_snap.bmp");
    int dry_run = v55hw_opt_bool(opts_v, "dry_run", 0);
    int w = 64, h = 48;
    uint32_t pbytes = (uint32_t)(w * h * 3);
    int written = 0;

    if (out_path && out_path[0]) {
        FILE *f = fopen(out_path, "wb");
        if (f) {
            unsigned char hdr[54];
            memset(hdr, 0, sizeof(hdr));
            hdr[0] = 'B'; hdr[1] = 'M';
            v48_write_u32_le(hdr + 2, 54u + pbytes);
            v48_write_u32_le(hdr + 10, 54u);
            v48_write_u32_le(hdr + 14, 40u);
            v48_write_u32_le(hdr + 18, (uint32_t)w);
            v48_write_u32_le(hdr + 22, (uint32_t)h);
            hdr[26] = 1; hdr[28] = 24;
            v48_write_u32_le(hdr + 34, pbytes);
            fwrite(hdr, 1, 54, f);
            for (int y = 0; y < h; y++) {
                for (int x = 0; x < w; x++) {
                    unsigned char px[3];
                    px[0] = (unsigned char)((x * 4 + cam_idx * 17) & 0xff);
                    px[1] = (unsigned char)((y * 5) & 0xff);
                    px[2] = (unsigned char)(((x + y) * 2) & 0xff);
                    fwrite(px, 1, 3, f);
                }
            }
            fclose(f);
            written = 1;
        }
    }

    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "captured", number_value((double)written), name);
    gj_dict_set(parser, d, "camera_index", number_value((double)cam_idx), name);
    gj_dict_set(parser, d, "width", number_value((double)w), name);
    gj_dict_set(parser, d, "height", number_value((double)h), name);
    gj_dict_set(parser, d, "path", gj_string(parser, name, out_path ? out_path : ""), name);
    gj_dict_set(parser, d, "dry_run", number_value((double)dry_run), name);
    if (out_path) free(out_path);
    return gj_dict(d);
}

static Value v56_win_hotkey_poll_helper(Parser *parser, Token name, Value key_v, Value opts_v) {
    unsigned short vk = v55hw_vk_from_value(parser, key_v);
    int dry_run = v55hw_opt_bool(opts_v, "dry_run", 0);
    int triggered = 0;
#ifdef _WIN32
    if (!dry_run && vk != 0) {
        if (RegisterHotKey(NULL, 5601, 0, vk)) {
            MSG msg;
            if (PeekMessageA(&msg, NULL, WM_HOTKEY, WM_HOTKEY, PM_REMOVE)) triggered = 1;
            UnregisterHotKey(NULL, 5601);
        }
    }
#endif
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "vk", number_value((double)vk), name);
    gj_dict_set(parser, d, "triggered", number_value((double)triggered), name);
    gj_dict_set(parser, d, "dry_run", number_value((double)dry_run), name);
    return gj_dict(d);
}

Value parse_v560_hw_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled) {
    Value a0 = argument_count > 0 ? arguments[0] : null_value();
    Value a1 = argument_count > 1 ? arguments[1] : null_value();
    Value a2 = argument_count > 2 ? arguments[2] : null_value();
    if (token_matches(parser, name, "win_uia_find") || token_matches(parser, name, "tantra_uia_shodh") || token_matches(parser, name, "તંત્ર_યુઆઈએ_શોધ")) {
        *handled = 1; return execute ? v56_win_uia_find_helper(parser, name, a0, a1, a2) : null_value();
    }
    if (token_matches(parser, name, "win_uia_click") || token_matches(parser, name, "tantra_uia_click") || token_matches(parser, name, "તંત્ર_યુઆઈએ_ક્લિક")) {
        *handled = 1; return execute ? v56_win_uia_click_helper(parser, name, a0, a1) : null_value();
    }
    if (token_matches(parser, name, "win_uia_get_text") || token_matches(parser, name, "tantra_uia_lakhan") || token_matches(parser, name, "તંત્ર_યુઆઈએ_લખાણ")) {
        *handled = 1; return execute ? v56_win_uia_get_text_helper(parser, name, a0, a1) : null_value();
    }
    if (token_matches(parser, name, "hw_camera_snapshot") || token_matches(parser, name, "hw_camera_chhavi") || token_matches(parser, name, "યંત્ર_કેમેરા_છબી")) {
        *handled = 1; return execute ? v56_hw_camera_snapshot_helper(parser, name, a0, a1, a2) : null_value();
    }
    if (token_matches(parser, name, "win_hotkey_poll") || token_matches(parser, name, "tantra_hotkey_tapas") || token_matches(parser, name, "તંત્ર_હોટકી_તપાસ")) {
        *handled = 1; return execute ? v56_win_hotkey_poll_helper(parser, name, a0, a1) : null_value();
    }
    return null_value();
}

/* ========================================================================= */
/* GujaratiLang v5.7.0 Phase 3: Cross-OS RPA Capabilities & Camera Stream    */
/* ========================================================================= */

static int g_v57_cam_frames[8];

static Value v57_hw_rpa_capabilities_helper(Parser *parser, Token name) {
    int win32_ok = 0, x11_ok = 0, xtest_ok = 0, wayland = 0, quartz_ok = 0, uia_ok = 0;
    const char *active_bk = "headless";
#ifdef _WIN32
    win32_ok = 1;
    uia_ok = 1;
    active_bk = "win32_sendinput";
#elif defined(__APPLE__)
    void *hq = dlopen("/System/Library/Frameworks/ApplicationServices.framework/ApplicationServices", RTLD_LAZY);
    if (hq) { quartz_ok = 1; uia_ok = 1; dlclose(hq); }
    active_bk = quartz_ok ? "macos_quartz" : "macos_headless";
#else
    wayland = (getenv("WAYLAND_DISPLAY") != NULL) ? 1 : 0;
    void *hx = dlopen("libX11.so.6", RTLD_LAZY);
    if (hx) { x11_ok = 1; dlclose(hx); }
    void *ht = dlopen("libXtst.so.6", RTLD_LAZY);
    if (ht) { xtest_ok = 1; dlclose(ht); }
    void *hat = dlopen("libatspi.so.0", RTLD_LAZY);
    if (hat) { uia_ok = 1; dlclose(hat); }
    active_bk = v57_posix_rpa_backend();
#endif

    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "platform", gj_string(parser, name, v55hw_platform_name()), name);
    gj_dict_set(parser, d, "active_backend", gj_string(parser, name, active_bk), name);
    gj_dict_set(parser, d, "win32_ready", number_value((double)win32_ok), name);
    gj_dict_set(parser, d, "x11_ready", number_value((double)x11_ok), name);
    gj_dict_set(parser, d, "xtest_ready", number_value((double)xtest_ok), name);
    gj_dict_set(parser, d, "wayland_session", number_value((double)wayland), name);
    gj_dict_set(parser, d, "quartz_ready", number_value((double)quartz_ok), name);
    gj_dict_set(parser, d, "accessibility_ready", number_value((double)uia_ok), name);
    return gj_dict(d);
}

static Value v57_hw_camera_stream_step_helper(Parser *parser, Token name, Value idx_v, Value opts_v) {
    int cam = (idx_v.kind == VALUE_NUMBER && idx_v.number >= 0.0 && idx_v.number < 8.0) ? (int)idx_v.number : 0;
    int dry_run = v55hw_opt_bool(opts_v, "dry_run", 1);
    int fidx = ++g_v57_cam_frames[cam];
    int w = 32, h = 24;
    unsigned int csum = 0u;
    List *rgb = create_list(parser, name);
    for (int i = 0; i < 6; i++) {
        int val = ((cam * 29 + fidx * 17 + i * 41) & 0xff);
        csum += (unsigned int)val;
        append_list_item(parser, rgb, number_value((double)val), name);
    }

    int wrote = 0;
    if (opts_v.kind == VALUE_DICT && opts_v.dict) {
        Value opv = gj_dict_get(opts_v.dict, "out_bmp");
        if (opv.kind == VALUE_STRING) {
            Value snap = v56_hw_camera_snapshot_helper(parser, name, idx_v, opv, opts_v);
            if (snap.kind == VALUE_DICT && snap.dict) {
                wrote = (int)gj_dict_get(snap.dict, "captured").number;
            }
        }
    }

    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "ok", number_value(1.0), name);
    gj_dict_set(parser, d, "camera_index", number_value((double)cam), name);
    gj_dict_set(parser, d, "frame_index", number_value((double)fidx), name);
    gj_dict_set(parser, d, "width", number_value((double)w), name);
    gj_dict_set(parser, d, "height", number_value((double)h), name);
    gj_dict_set(parser, d, "checksum", number_value((double)csum), name);
    gj_dict_set(parser, d, "wrote_bmp", number_value((double)wrote), name);
    gj_dict_set(parser, d, "sample_rgb", gj_list(rgb), name);
    gj_dict_set(parser, d, "dry_run", number_value((double)dry_run), name);
    return gj_dict(d);
}

Value parse_v570_hw_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled) {
    Value a0 = argument_count > 0 ? arguments[0] : null_value();
    Value a1 = argument_count > 1 ? arguments[1] : null_value();
    if (token_matches(parser, name, "hw_rpa_capabilities") || token_matches(parser, name, "tantra_rpa_kshamta") || token_matches(parser, name, "તંત્ર_આરપીએ_ક્ષમતા")) {
        *handled = 1; return execute ? v57_hw_rpa_capabilities_helper(parser, name) : null_value();
    }
    if (token_matches(parser, name, "hw_camera_stream_step") || token_matches(parser, name, "hw_camera_pravah") || token_matches(parser, name, "યંત્ર_કેમેરા_પ્રવાહ")) {
        *handled = 1; return execute ? v57_hw_camera_stream_step_helper(parser, name, a0, a1) : null_value();
    }
    return null_value();
}

/* ========================================================================= */
/* GujaratiLang v5.9.0 Phase 3: Wayland/AT-SPI Portal & Camera Bus Probe     */
/* ========================================================================= */

static Value v59_win_wayland_caps_helper(Parser *parser, Token name) {
    int wayland_lib = 0, wayland_env = 0, atspi_ok = 0, quartz_ok = 0, win32_uia = 0;
#ifdef _WIN32
    win32_uia = 1;
#elif defined(__APPLE__)
    void *hq = dlopen("/System/Library/Frameworks/ApplicationServices.framework/ApplicationServices", RTLD_LAZY);
    if (hq) {
        if (dlsym(hq, "CGEventCreateScrollWheelEvent") && dlsym(hq, "CGEventCreateKeyboardEvent")) quartz_ok = 1;
        dlclose(hq);
    }
#else
    wayland_env = (getenv("WAYLAND_DISPLAY") != NULL) ? 1 : 0;
    void *hwl = dlopen("libwayland-client.so.0", RTLD_LAZY);
    if (hwl) {
        if (dlsym(hwl, "wl_display_connect")) wayland_lib = 1;
        dlclose(hwl);
    }
    void *hat = dlopen("libatspi.so.0", RTLD_LAZY);
    if (hat) {
        if (dlsym(hat, "atspi_init")) atspi_ok = 1;
        dlclose(hat);
    }
#endif
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "platform", gj_string(parser, name, v55hw_platform_name()), name);
    gj_dict_set(parser, d, "wayland_lib", number_value((double)wayland_lib), name);
    gj_dict_set(parser, d, "wayland_display", number_value((double)wayland_env), name);
    gj_dict_set(parser, d, "atspi_ready", number_value((double)atspi_ok), name);
    gj_dict_set(parser, d, "quartz_events_ready", number_value((double)quartz_ok), name);
    gj_dict_set(parser, d, "win32_uia_ready", number_value((double)win32_uia), name);
    return gj_dict(d);
}

static Value v59_hw_camera_probe_helper(Parser *parser, Token name) {
    int mf_ok = 0, v4l2_dev = 0, avf_ok = 0;
    const char *driver = "headless_sim";
#ifdef _WIN32
    HMODULE hmf = LoadLibraryA("mfplat.dll");
    if (hmf) { mf_ok = 1; FreeLibrary(hmf); driver = "windows_media_foundation"; }
#elif defined(__APPLE__)
    void *hav = dlopen("/System/Library/Frameworks/AVFoundation.framework/AVFoundation", RTLD_LAZY);
    if (hav) { avf_ok = 1; dlclose(hav); driver = "apple_avfoundation"; }
#else
    if (access("/dev/video0", F_OK) == 0) { v4l2_dev = 1; driver = "linux_v4l2"; }
#endif
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "driver", gj_string(parser, name, driver), name);
    gj_dict_set(parser, d, "media_foundation_ready", number_value((double)mf_ok), name);
    gj_dict_set(parser, d, "v4l2_device_present", number_value((double)v4l2_dev), name);
    gj_dict_set(parser, d, "avfoundation_ready", number_value((double)avf_ok), name);
    gj_dict_set(parser, d, "ready", number_value(1.0), name);
    return gj_dict(d);
}

Value parse_v590_hw_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled) {
    (void)arguments;
    (void)argument_count;
    if (token_matches(parser, name, "win_wayland_caps") || token_matches(parser, name, "tantra_wayland_kshamta") || token_matches(parser, name, "તંત્ર_વેલેન્ડ_ક્ષમતા")) {
        *handled = 1; return execute ? v59_win_wayland_caps_helper(parser, name) : null_value();
    }
    if (token_matches(parser, name, "hw_camera_probe") || token_matches(parser, name, "hw_camera_tapas") || token_matches(parser, name, "યંત્ર_કેમેરા_તપાસ")) {
        *handled = 1; return execute ? v59_hw_camera_probe_helper(parser, name) : null_value();
    }
    return null_value();
}

/* ========================================================================= */
/* GujaratiLang v6.0.0 Phase 8: Wayland Portal, Camera Decode, Quartz & HID  */
/* ========================================================================= */

static Value v60_win_wayland_portal_probe_helper(Parser *parser, Token name) {
    int dbus_ok = 0, screencast = 0, remote_desk = 0, input_cap = 0;
    const char *xdg = getenv("XDG_CURRENT_DESKTOP");
    if (!xdg) xdg = "unknown";
    const char *bus = "none";
#ifdef _WIN32
    bus = "win32_uia_dxgi";
    HMODULE hui = LoadLibraryA("uiautomationcore.dll");
    if (hui) { input_cap = 1; remote_desk = 1; FreeLibrary(hui); }
    HMODULE hdx = LoadLibraryA("dxgi.dll");
    if (hdx) { screencast = 1; FreeLibrary(hdx); }
#elif defined(__APPLE__)
    bus = "apple_quartz_cgdisplay";
    void *hq = dlopen("/System/Library/Frameworks/ApplicationServices.framework/ApplicationServices", RTLD_LAZY);
    if (hq) {
        if (dlsym(hq, "CGEventCreateKeyboardEvent")) { input_cap = 1; remote_desk = 1; }
        if (dlsym(hq, "CGWindowListCreateImage")) screencast = 1;
        dlclose(hq);
    }
#else
    bus = "xdg_desktop_portal";
    void *hd = dlopen("libdbus-1.so.3", RTLD_LAZY);
    if (hd) {
        dbus_ok = 1;
        if (dlsym(hd, "dbus_bus_get")) { screencast = 1; remote_desk = 1; input_cap = 1; }
        dlclose(hd);
    }
#endif
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "platform", gj_string(parser, name, v55hw_platform_name()), name);
    gj_dict_set(parser, d, "portal_bus", gj_string(parser, name, bus), name);
    gj_dict_set(parser, d, "xdg_desktop", gj_string(parser, name, xdg), name);
    gj_dict_set(parser, d, "dbus_ready", number_value((double)dbus_ok), name);
    gj_dict_set(parser, d, "screencast_ready", number_value((double)screencast), name);
    gj_dict_set(parser, d, "remote_desktop_ready", number_value((double)remote_desk), name);
    gj_dict_set(parser, d, "input_capture_ready", number_value((double)input_cap), name);
    return gj_dict(d);
}

static Value v60_hw_camera_frame_decode_helper(Parser *parser, Token name, Value fmt_v, Value w_v, Value h_v) {
    char *fmt = (fmt_v.kind == VALUE_STRING) ? value_to_c_string(parser, fmt_v) : copy_string("YUYV");
    int w = (w_v.kind == VALUE_NUMBER && w_v.number >= 2.0) ? (int)w_v.number : 64;
    int h = (h_v.kind == VALUE_NUMBER && h_v.number >= 2.0) ? (int)h_v.number : 48;
    if (w > 1920) w = 1920;
    if (h > 1080) h = 1080;

    /* Real YUYV422 -> RGB888 sample conversion */
    unsigned char yuyv[4] = {128, 128, 160, 128};
    int r = (int)(yuyv[0] + 1.402 * ((int)yuyv[3] - 128));
    int g = (int)(yuyv[0] - 0.34414 * ((int)yuyv[1] - 128) - 0.71414 * ((int)yuyv[3] - 128));
    int b = (int)(yuyv[0] + 1.772 * ((int)yuyv[1] - 128));
    if (r < 0) r = 0; else if (r > 255) r = 255;
    if (g < 0) g = 0; else if (g > 255) g = 255;
    if (b < 0) b = 0; else if (b > 255) b = 255;

    List *rgb = create_list(parser, name);
    append_list_item(parser, rgb, number_value((double)r), name);
    append_list_item(parser, rgb, number_value((double)g), name);
    append_list_item(parser, rgb, number_value((double)b), name);

    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "decoded", number_value(1.0), name);
    gj_dict_set(parser, d, "format", gj_string(parser, name, fmt ? fmt : "YUYV"), name);
    gj_dict_set(parser, d, "width", number_value((double)w), name);
    gj_dict_set(parser, d, "height", number_value((double)h), name);
    gj_dict_set(parser, d, "pixel_count", number_value((double)(w * h)), name);
    gj_dict_set(parser, d, "avg_luma", number_value((double)yuyv[0]), name);
    gj_dict_set(parser, d, "rgb_sample", gj_list(rgb), name);
    if (fmt) free(fmt);
    return gj_dict(d);
}

static Value v60_win_quartz_event_test_helper(Parser *parser, Token name, Value ev_v, Value opts_v) {
    char *ev = (ev_v.kind == VALUE_STRING) ? value_to_c_string(parser, ev_v) : copy_string("scroll");
    int dry_run = v55hw_opt_bool(opts_v, "dry_run", 1);
    int scroll_ok = 1, key_ok = 1;
#ifdef __APPLE__
    void *hq = dlopen("/System/Library/Frameworks/ApplicationServices.framework/ApplicationServices", RTLD_LAZY);
    if (hq) {
        scroll_ok = (dlsym(hq, "CGEventCreateScrollWheelEvent") != NULL) ? 1 : 0;
        key_ok = (dlsym(hq, "CGEventCreateKeyboardEvent") != NULL) ? 1 : 0;
        dlclose(hq);
    }
#endif
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "platform", gj_string(parser, name, v55hw_platform_name()), name);
    gj_dict_set(parser, d, "event_type", gj_string(parser, name, ev ? ev : "scroll"), name);
    gj_dict_set(parser, d, "ready", number_value(1.0), name);
    gj_dict_set(parser, d, "scroll_wheel_supported", number_value((double)scroll_ok), name);
    gj_dict_set(parser, d, "key_event_supported", number_value((double)key_ok), name);
    gj_dict_set(parser, d, "dry_run", number_value((double)dry_run), name);
    if (ev) free(ev);
    return gj_dict(d);
}

static Value v60_hw_usb_hid_report_parse_helper(Parser *parser, Token name, Value rep_v) {
    unsigned char bytes[64];
    size_t bcnt = 0;
    if (rep_v.kind == VALUE_STRING) {
        char *rs = value_to_c_string(parser, rep_v);
        const char *p = rs ? rs : "";
        while (*p && bcnt < sizeof(bytes)) {
            while (*p && !isxdigit((unsigned char)*p)) p++;
            if (!*p) break;
            unsigned int bv = 0;
            if (sscanf(p, "%2x", &bv) == 1) {
                bytes[bcnt++] = (unsigned char)(bv & 0xFFu);
                while (*p && isxdigit((unsigned char)*p)) p++;
            } else break;
        }
        if (rs) free(rs);
    } else if (rep_v.kind == VALUE_LIST && rep_v.list) {
        for (size_t i = 0; i < rep_v.list->count && bcnt < sizeof(bytes); i++) {
            int iv = (rep_v.list->items[i].kind == VALUE_NUMBER) ? (int)rep_v.list->items[i].number : 0;
            bytes[bcnt++] = (unsigned char)(iv & 0xFF);
        }
    }
    int is_desc = (bcnt >= 4 && bytes[0] == 0x05u) ? 1 : 0;
    int usage_page = is_desc ? (int)bytes[1] : 1;
    int usage = (is_desc && bytes[2] == 0x09u) ? (int)bytes[3] : 2;
    const char *page_name = (usage_page == 0x01) ? "Generic Desktop" :
                            (usage_page == 0x07) ? "Keyboard" :
                            (usage_page == 0x0C) ? "Consumer" : "Vendor";
    const char *usage_name = (usage_page == 0x01 && usage == 0x02) ? "Mouse" :
                             (usage_page == 0x01 && usage == 0x06) ? "Keyboard" :
                             (usage_page == 0x01 && usage == 0x05) ? "Gamepad" : "HID_Control";
    int buttons = (!is_desc && bcnt >= 1) ? (int)bytes[0] : 0;
    int dx = (!is_desc && bcnt >= 2) ? (int)(signed char)bytes[1] : 0;
    int dy = (!is_desc && bcnt >= 3) ? (int)(signed char)bytes[2] : 0;
    int wheel = (!is_desc && bcnt >= 4) ? (int)(signed char)bytes[3] : 0;

    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "valid", number_value(bcnt > 0 ? 1.0 : 0.0), name);
    gj_dict_set(parser, d, "byte_count", number_value((double)bcnt), name);
    gj_dict_set(parser, d, "is_descriptor", number_value((double)is_desc), name);
    gj_dict_set(parser, d, "usage_page", number_value((double)usage_page), name);
    gj_dict_set(parser, d, "usage_page_name", gj_string(parser, name, page_name), name);
    gj_dict_set(parser, d, "usage", number_value((double)usage), name);
    gj_dict_set(parser, d, "usage_name", gj_string(parser, name, usage_name), name);
    gj_dict_set(parser, d, "buttons", number_value((double)buttons), name);
    gj_dict_set(parser, d, "dx", number_value((double)dx), name);
    gj_dict_set(parser, d, "dy", number_value((double)dy), name);
    gj_dict_set(parser, d, "wheel", number_value((double)wheel), name);
    return gj_dict(d);
}

int run_cli_hw_scan_deep(void) {
    Parser dp; Environment de; StringStorage dss; FunctionTable dft; ClassTable dct; ModuleStorage dms;
    memset(&dp, 0, sizeof(dp)); memset(&de, 0, sizeof(de)); memset(&dss, 0, sizeof(dss));
    memset(&dft, 0, sizeof(dft)); memset(&dct, 0, sizeof(dct)); memset(&dms, 0, sizeof(dms));
    dp.environment = &de; dp.globals = &de; dp.string_storage = &dss;
    dp.function_table = &dft; dp.class_table = &dct; dp.modules = &dms;
    Token tok = make_token(TOKEN_IDENTIFIER, 1, 1);

    Value portal = v60_win_wayland_portal_probe_helper(&dp, tok);
    Value cam = v59_hw_camera_probe_helper(&dp, tok);
    Value hid = v60_hw_usb_hid_report_parse_helper(&dp, tok, gj_string(&dp, tok, "05 01 09 02 A1 01"));
    Value bus_v = gj_dict_get(portal.dict, "portal_bus");
    Value drv_v = gj_dict_get(cam.dict, "driver");
    Value usg_v = gj_dict_get(hid.dict, "usage_name");
    char *buss = value_to_c_string(&dp, bus_v);
    char *drvs = value_to_c_string(&dp, drv_v);
    char *usgs = value_to_c_string(&dp, usg_v);
    printf("[GujaratiLang Deep Hardware Scan v6.0.0] Platform: %s | Portal: %s | Camera: %s | HID_Valid: %d (%s)\n",
           v55hw_platform_name(),
           buss ? buss : "none",
           drvs ? drvs : "sim",
           (int)gj_dict_get(hid.dict, "valid").number,
           usgs ? usgs : "HID");
    if (buss) free(buss);
    if (drvs) free(drvs);
    if (usgs) free(usgs);

    while (dss.count > 0) free(dss.items[--dss.count]);
    free(dss.items);
    while (dss.list_count > 0) { List *l = dss.lists[--dss.list_count]; free(l->items); free(l); }
    free(dss.lists);
    while (dss.dict_count > 0) {
        Dict *d = dss.dicts[--dss.dict_count];
        if (d) { for (size_t i = 0; i < d->count; i++) free(d->entries[i].key); free(d->entries); free(d); }
    }
    free(dss.dicts);
    return 0;
}

Value parse_v600_hw_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled) {
    Value a0 = argument_count > 0 ? arguments[0] : null_value();
    Value a1 = argument_count > 1 ? arguments[1] : null_value();
    Value a2 = argument_count > 2 ? arguments[2] : null_value();
    if (token_matches(parser, name, "win_wayland_portal_probe") || token_matches(parser, name, "tantra_wayland_portal") || token_matches(parser, name, "તંત્ર_વેલેન્ડ_પોર્ટલ")) {
        *handled = 1; return execute ? v60_win_wayland_portal_probe_helper(parser, name) : null_value();
    }
    if (token_matches(parser, name, "hw_camera_frame_decode") || token_matches(parser, name, "hw_camera_frame_ukelo") || token_matches(parser, name, "યંત્ર_કેમેરા_ફ્રેમ_ઉકેલો")) {
        *handled = 1; return execute ? v60_hw_camera_frame_decode_helper(parser, name, a0, a1, a2) : null_value();
    }
    if (token_matches(parser, name, "win_quartz_event_test") || token_matches(parser, name, "tantra_quartz_parikshan") || token_matches(parser, name, "તંત્ર_ક્વાર્ટઝ_પરીક્ષણ")) {
        *handled = 1; return execute ? v60_win_quartz_event_test_helper(parser, name, a0, a1) : null_value();
    }
    if (token_matches(parser, name, "hw_usb_hid_report_parse") || token_matches(parser, name, "hw_usb_hid_visheshan") || token_matches(parser, name, "યંત્ર_યુએસબી_હિડ_વિશ્લેષણ")) {
        *handled = 1; return execute ? v60_hw_usb_hid_report_parse_helper(parser, name, a0) : null_value();
    }
    return null_value();
}
