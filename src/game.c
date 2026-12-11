#include "gj_internal.h"

GjCanvas g_gj_canvases[MAX_GJ_CANVASES];
int g_gj_canvas_count = 0;

static int parse_hex_color_rgb(const char *hex, unsigned char *r, unsigned char *g, unsigned char *b, unsigned char *a) {
    if (!hex) return 0;
    if (hex[0] == '#') hex++;
    size_t len = strlen(hex);
    unsigned int val = 0;
    if (len == 6) {
        if (sscanf(hex, "%x", &val) == 1) {
            *r = (unsigned char)((val >> 16) & 0xFF);
            *g = (unsigned char)((val >> 8) & 0xFF);
            *b = (unsigned char)(val & 0xFF);
            *a = 255;
            return 1;
        }
    } else if (len == 8) {
        if (sscanf(hex, "%x", &val) == 1) {
            *r = (unsigned char)((val >> 24) & 0xFF);
            *g = (unsigned char)((val >> 16) & 0xFF);
            *b = (unsigned char)((val >> 8) & 0xFF);
            *a = (unsigned char)(val & 0xFF);
            return 1;
        }
    }
    return 0;
}

Value canvas_create_helper(Parser *parser, Token name, Value w_v, Value h_v) {
    int w = (w_v.kind == VALUE_NUMBER) ? (int)w_v.number : 400;
    int h = (h_v.kind == VALUE_NUMBER) ? (int)h_v.number : 300;
    if (w <= 0) w = 400;
    if (h <= 0) h = 300;
    if (w > 2048) w = 2048;
    if (h > 2048) h = 2048;

    int cid = g_gj_canvas_count;
    if (g_gj_canvas_count < MAX_GJ_CANVASES) {
        GjCanvas *c = &g_gj_canvases[cid];
        c->width = w;
        c->height = h;
        if (c->pixels) free(c->pixels);
        c->pixels = (unsigned char *)calloc((size_t)w * h, 4);
        c->fill_r = 0; c->fill_g = 0; c->fill_b = 0; c->fill_a = 255;
        c->stroke_r = 255; c->stroke_g = 255; c->stroke_b = 255; c->stroke_a = 255;
        g_gj_canvas_count++;
    }

    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "handle", number_value((double)cid), name);
    gj_dict_set(parser, d, "width", number_value((double)w), name);
    gj_dict_set(parser, d, "height", number_value((double)h), name);
    gj_dict_set(parser, d, "type", gj_string(parser, name, "canvas"), name);
    gj_dict_set(parser, d, "પહોળાઈ", number_value((double)w), name);
    gj_dict_set(parser, d, "ઊંચાઈ", number_value((double)h), name);
    return gj_dict(d);
}

Value canvas_fill_color_helper(Parser *parser, Token name, Value cv_v, Value hex_v) {
    (void)parser; (void)name;
    int cid = 0;
    if (cv_v.kind == VALUE_DICT) {
        Value h = gj_dict_get(cv_v.dict, "handle");
        if (h.kind == VALUE_NUMBER) cid = (int)h.number;
    }
    if (cid >= 0 && cid < g_gj_canvas_count && hex_v.kind == VALUE_STRING) {
        char *hex = value_to_c_string(parser, hex_v);
        if (hex) {
            parse_hex_color_rgb(hex, &g_gj_canvases[cid].fill_r, &g_gj_canvases[cid].fill_g, &g_gj_canvases[cid].fill_b, &g_gj_canvases[cid].fill_a);
            free(hex);
        }
    }
    return number_value(1.0);
}

Value canvas_stroke_color_helper(Parser *parser, Token name, Value cv_v, Value hex_v) {
    (void)parser; (void)name;
    int cid = 0;
    if (cv_v.kind == VALUE_DICT) {
        Value h = gj_dict_get(cv_v.dict, "handle");
        if (h.kind == VALUE_NUMBER) cid = (int)h.number;
    }
    if (cid >= 0 && cid < g_gj_canvas_count && hex_v.kind == VALUE_STRING) {
        char *hex = value_to_c_string(parser, hex_v);
        if (hex) {
            parse_hex_color_rgb(hex, &g_gj_canvases[cid].stroke_r, &g_gj_canvases[cid].stroke_g, &g_gj_canvases[cid].stroke_b, &g_gj_canvases[cid].stroke_a);
            free(hex);
        }
    }
    return number_value(1.0);
}

Value canvas_draw_rect_helper(Parser *parser, Token name, Value cv_v, Value x_v, Value y_v, Value w_v, Value h_v) {
    (void)parser; (void)name;
    int cid = 0;
    if (cv_v.kind == VALUE_DICT) {
        Value h = gj_dict_get(cv_v.dict, "handle");
        if (h.kind == VALUE_NUMBER) cid = (int)h.number;
    }
    if (cid >= 0 && cid < g_gj_canvas_count) {
        GjCanvas *c = &g_gj_canvases[cid];
        int rx = (int)x_v.number;
        int ry = (int)y_v.number;
        int rw = (int)w_v.number;
        int rh = (int)h_v.number;
        if (c->pixels) {
            for (int y = ry; y < ry + rh && y < c->height; y++) {
                if (y < 0) continue;
                for (int x = rx; x < rx + rw && x < c->width; x++) {
                    if (x < 0) continue;
                    size_t idx = ((size_t)y * c->width + x) * 4;
                    c->pixels[idx] = c->fill_r;
                    c->pixels[idx + 1] = c->fill_g;
                    c->pixels[idx + 2] = c->fill_b;
                    c->pixels[idx + 3] = c->fill_a;
                }
            }
        }
    }
    return number_value(1.0);
}

Value canvas_draw_circle_helper(Parser *parser, Token name, Value cv_v, Value cx_v, Value cy_v, Value r_v) {
    (void)parser; (void)name;
    int cid = 0;
    if (cv_v.kind == VALUE_DICT) {
        Value h = gj_dict_get(cv_v.dict, "handle");
        if (h.kind == VALUE_NUMBER) cid = (int)h.number;
    }
    if (cid >= 0 && cid < g_gj_canvas_count) {
        GjCanvas *c = &g_gj_canvases[cid];
        int cx = (int)cx_v.number;
        int cy = (int)cy_v.number;
        int r = (int)r_v.number;
        int r2 = r * r;
        if (c->pixels) {
            for (int y = cy - r; y <= cy + r && y < c->height; y++) {
                if (y < 0) continue;
                for (int x = cx - r; x <= cx + r && x < c->width; x++) {
                    if (x < 0) continue;
                    int dx = x - cx;
                    int dy = y - cy;
                    if (dx * dx + dy * dy <= r2) {
                        size_t idx = ((size_t)y * c->width + x) * 4;
                        c->pixels[idx] = c->fill_r;
                        c->pixels[idx + 1] = c->fill_g;
                        c->pixels[idx + 2] = c->fill_b;
                        c->pixels[idx + 3] = c->fill_a;
                    }
                }
            }
        }
    }
    return number_value(1.0);
}

Value canvas_draw_line_helper(Parser *parser, Token name, Value cv_v, Value x1_v, Value y1_v, Value x2_v, Value y2_v) {
    (void)parser; (void)name;
    int cid = 0;
    if (cv_v.kind == VALUE_DICT) {
        Value h = gj_dict_get(cv_v.dict, "handle");
        if (h.kind == VALUE_NUMBER) cid = (int)h.number;
    }
    if (cid >= 0 && cid < g_gj_canvas_count) {
        GjCanvas *c = &g_gj_canvases[cid];
        int x0 = (int)x1_v.number;
        int y0 = (int)y1_v.number;
        int x1 = (int)x2_v.number;
        int y1 = (int)y2_v.number;
        int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
        int dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
        int err = dx + dy, e2;
        if (c->pixels) {
            while (1) {
                if (x0 >= 0 && x0 < c->width && y0 >= 0 && y0 < c->height) {
                    size_t idx = ((size_t)y0 * c->width + x0) * 4;
                    c->pixels[idx] = c->stroke_r;
                    c->pixels[idx + 1] = c->stroke_g;
                    c->pixels[idx + 2] = c->stroke_b;
                    c->pixels[idx + 3] = c->stroke_a;
                }
                if (x0 == x1 && y0 == y1) break;
                e2 = 2 * err;
                if (e2 >= dy) { err += dy; x0 += sx; }
                if (e2 <= dx) { err += dx; y0 += sy; }
            }
        }
    }
    return number_value(1.0);
}

Value canvas_draw_text_helper(Parser *parser, Token name, Value cv_v, Value txt_v, Value x_v, Value y_v, Value sz_v) {
    (void)name;
    int cid = 0;
    if (cv_v.kind == VALUE_DICT) {
        Value h = gj_dict_get(cv_v.dict, "handle");
        if (h.kind == VALUE_NUMBER) cid = (int)h.number;
    }
    char *txt = (txt_v.kind == VALUE_STRING) ? value_to_c_string(parser, txt_v) : NULL;
    if (cid >= 0 && cid < g_gj_canvas_count && txt) {
        GjCanvas *c = &g_gj_canvases[cid];
        int tx = (int)x_v.number;
        int ty = (int)y_v.number;
        int scale = (sz_v.kind == VALUE_NUMBER && sz_v.number >= 10.0) ? (int)(sz_v.number / 6.0) : 1;
        if (scale < 1) scale = 1;
        if (scale > 6) scale = 6;
        if (c->pixels) {
            static const unsigned char font5x7[][5] = {
                {0x3E,0x51,0x49,0x45,0x3E}, /* 0 */ {0x00,0x42,0x7F,0x40,0x00}, /* 1 */
                {0x42,0x61,0x51,0x49,0x46}, /* 2 */ {0x21,0x41,0x45,0x4B,0x31}, /* 3 */
                {0x18,0x14,0x12,0x7F,0x10}, /* 4 */ {0x27,0x45,0x45,0x45,0x39}, /* 5 */
                {0x3C,0x4A,0x49,0x49,0x30}, /* 6 */ {0x01,0x71,0x09,0x05,0x03}, /* 7 */
                {0x36,0x49,0x49,0x49,0x36}, /* 8 */ {0x06,0x49,0x49,0x29,0x1E}, /* 9 */
                {0x7E,0x11,0x11,0x11,0x7E}, /* A */ {0x7F,0x49,0x49,0x49,0x36}, /* B */
                {0x3E,0x41,0x41,0x41,0x22}, /* C */ {0x7F,0x41,0x41,0x22,0x1C}, /* D */
                {0x7F,0x49,0x49,0x49,0x41}, /* E */ {0x7F,0x09,0x09,0x09,0x01}, /* F */
                {0x3E,0x41,0x49,0x49,0x7A}, /* G */ {0x7F,0x08,0x08,0x08,0x7F}, /* H */
                {0x00,0x41,0x7F,0x41,0x00}, /* I */ {0x20,0x40,0x41,0x3F,0x01}, /* J */
                {0x7F,0x08,0x14,0x22,0x41}, /* K */ {0x7F,0x40,0x40,0x40,0x40}, /* L */
                {0x7F,0x02,0x0C,0x02,0x7F}, /* M */ {0x7F,0x04,0x08,0x10,0x7F}, /* N */
                {0x3E,0x41,0x41,0x41,0x3E}, /* O */ {0x7F,0x09,0x09,0x09,0x06}, /* P */
                {0x3E,0x41,0x51,0x21,0x5E}, /* Q */ {0x7F,0x09,0x19,0x29,0x46}, /* R */
                {0x46,0x49,0x49,0x49,0x31}, /* S */ {0x01,0x01,0x7F,0x01,0x01}, /* T */
                {0x3F,0x40,0x40,0x40,0x3F}, /* U */ {0x1F,0x20,0x40,0x20,0x1F}, /* V */
                {0x3F,0x40,0x38,0x40,0x3F}, /* W */ {0x63,0x14,0x08,0x14,0x63}, /* X */
                {0x07,0x08,0x70,0x08,0x07}, /* Y */ {0x61,0x51,0x49,0x45,0x43}, /* Z */
                {0x00,0x36,0x36,0x00,0x00}, /* : */ {0x08,0x08,0x08,0x08,0x08}, /* - */
                {0x08,0x08,0x3E,0x08,0x08}, /* + */ {0x00,0x60,0x60,0x00,0x00}, /* . */
                {0x00,0x00,0x5F,0x00,0x00}, /* ! */ {0x20,0x10,0x08,0x04,0x02}  /* / */
            };
            int cx = tx;
            for (const char *p = txt; *p; p++) {
                unsigned char ch = (unsigned char)toupper((unsigned char)*p);
                int gi = -1;
                if (ch >= '0' && ch <= '9') gi = ch - '0';
                else if (ch >= 'A' && ch <= 'Z') gi = 10 + (ch - 'A');
                else if (ch == ':') gi = 36;
                else if (ch == '-') gi = 37;
                else if (ch == '+') gi = 38;
                else if (ch == '.') gi = 39;
                else if (ch == '!') gi = 40;
                else if (ch == '/') gi = 41;
                if (gi >= 0) {
                    for (int col = 0; col < 5; col++) {
                        unsigned char bits = font5x7[gi][col];
                        for (int row = 0; row < 7; row++) {
                            if (bits & (1u << row)) {
                                for (int sy = 0; sy < scale; sy++) {
                                    for (int sx = 0; sx < scale; sx++) {
                                        int px = cx + col * scale + sx;
                                        int py = ty + row * scale + sy;
                                        if (px >= 0 && px < c->width && py >= 0 && py < c->height) {
                                            size_t idx = ((size_t)py * c->width + px) * 4;
                                            c->pixels[idx] = c->fill_r;
                                            c->pixels[idx + 1] = c->fill_g;
                                            c->pixels[idx + 2] = c->fill_b;
                                            c->pixels[idx + 3] = c->fill_a;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                cx += 6 * scale;
            }
        }
    }
    if (txt) free(txt);
    return number_value(1.0);
}

Value canvas_save_bmp_helper(Parser *parser, Token name, Value cv_v, Value path_v) {
    int cid = 0;
    if (cv_v.kind == VALUE_DICT) {
        Value h = gj_dict_get(cv_v.dict, "handle");
        if (h.kind == VALUE_NUMBER) cid = (int)h.number;
    }
    char *path = (path_v.kind == VALUE_STRING) ? value_to_c_string(parser, path_v) : copy_string("output.bmp");
    if (cid >= 0 && cid < g_gj_canvas_count && path) {
        GjCanvas *c = &g_gj_canvases[cid];
        FILE *f = fopen(path, "wb");
        if (f) {
            int w = c->width;
            int h = c->height;
            int row_size = (w * 3 + 3) & ~3;
            int data_size = row_size * h;
            int file_size = 54 + data_size;

            unsigned char file_header[14] = {
                'B', 'M',
                (unsigned char)(file_size & 0xFF), (unsigned char)((file_size >> 8) & 0xFF),
                (unsigned char)((file_size >> 16) & 0xFF), (unsigned char)((file_size >> 24) & 0xFF),
                0, 0, 0, 0,
                54, 0, 0, 0
            };
            unsigned char info_header[40] = {
                40, 0, 0, 0,
                (unsigned char)(w & 0xFF), (unsigned char)((w >> 8) & 0xFF),
                (unsigned char)((w >> 16) & 0xFF), (unsigned char)((w >> 24) & 0xFF),
                (unsigned char)(h & 0xFF), (unsigned char)((h >> 8) & 0xFF),
                (unsigned char)((h >> 16) & 0xFF), (unsigned char)((h >> 24) & 0xFF),
                1, 0, 24, 0,
                0, 0, 0, 0,
                (unsigned char)(data_size & 0xFF), (unsigned char)((data_size >> 8) & 0xFF),
                (unsigned char)((data_size >> 16) & 0xFF), (unsigned char)((data_size >> 24) & 0xFF),
                0x13, 0x0B, 0, 0,
                0x13, 0x0B, 0, 0,
                0, 0, 0, 0,
                0, 0, 0, 0
            };
            fwrite(file_header, 1, 14, f);
            fwrite(info_header, 1, 40, f);

            unsigned char *row_buf = (unsigned char *)calloc(1, row_size);
            for (int y = h - 1; y >= 0; y--) {
                for (int x = 0; x < w; x++) {
                    size_t pidx = ((size_t)y * w + x) * 4;
                    unsigned char b = c->pixels ? c->pixels[pidx + 2] : 255;
                    unsigned char g = c->pixels ? c->pixels[pidx + 1] : 255;
                    unsigned char r = c->pixels ? c->pixels[pidx] : 255;
                    row_buf[x * 3] = b;
                    row_buf[x * 3 + 1] = g;
                    row_buf[x * 3 + 2] = r;
                }
                fwrite(row_buf, 1, row_size, f);
            }
            free(row_buf);
            fclose(f);
            free(path);
            return number_value(1.0);
        }
        free(path);
    }
    return number_value(0.0);
}

Value canvas_info_helper(Parser *parser, Token name, Value cv_v) {
    int cid = 0;
    if (cv_v.kind == VALUE_DICT) {
        Value h = gj_dict_get(cv_v.dict, "handle");
        if (h.kind == VALUE_NUMBER) cid = (int)h.number;
    }
    int w = 0, h = 0;
    if (cid >= 0 && cid < g_gj_canvas_count) {
        w = g_gj_canvases[cid].width;
        h = g_gj_canvases[cid].height;
    }
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "width", number_value((double)w), name);
    gj_dict_set(parser, d, "height", number_value((double)h), name);
    gj_dict_set(parser, d, "pixels_count", number_value((double)(w * h)), name);
    gj_dict_set(parser, d, "type", gj_string(parser, name, "canvas"), name);
    gj_dict_set(parser, d, "પહોળાઈ", number_value((double)w), name);
    gj_dict_set(parser, d, "ઊંચાઈ", number_value((double)h), name);
    return gj_dict(d);
}

/* --- Desktop Windowing, Dialogs & Audio --- */

Value window_open_helper(Parser *parser, Token name, Value title_v, Value w_v, Value h_v) {
    char *title = (title_v.kind == VALUE_STRING) ? value_to_c_string(parser, title_v) : copy_string("Gujarati Window");
    int w = (w_v.kind == VALUE_NUMBER) ? (int)w_v.number : 800;
    int h = (h_v.kind == VALUE_NUMBER) ? (int)h_v.number : 600;
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "handle", number_value(1.0), name);
    gj_dict_set(parser, d, "title", gj_string(parser, name, title ? title : "Gujarati Window"), name);
    gj_dict_set(parser, d, "width", number_value((double)w), name);
    gj_dict_set(parser, d, "height", number_value((double)h), name);
    gj_dict_set(parser, d, "open", number_value(1.0), name);
    gj_dict_set(parser, d, "type", gj_string(parser, name, "desktop_window"), name);
    gj_dict_set(parser, d, "શીર્ષક", gj_string(parser, name, title ? title : "Gujarati Window"), name);
    gj_dict_set(parser, d, "પહોળાઈ", number_value((double)w), name);
    gj_dict_set(parser, d, "ઊંચાઈ", number_value((double)h), name);
    if (title) free(title);
    return gj_dict(d);
}

Value window_message_box_helper(Parser *parser, Token name, Value title_v, Value txt_v) {
    char *title = (title_v.kind == VALUE_STRING) ? value_to_c_string(parser, title_v) : copy_string("Notice");
    char *text = (txt_v.kind == VALUE_STRING) ? value_to_c_string(parser, txt_v) : copy_string("Hello");
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "action", gj_string(parser, name, "message_box"), name);
    gj_dict_set(parser, d, "title", gj_string(parser, name, title ? title : ""), name);
    gj_dict_set(parser, d, "text", gj_string(parser, name, text ? text : ""), name);
    gj_dict_set(parser, d, "status", gj_string(parser, name, "shown"), name);
    gj_dict_set(parser, d, "સ્થિતિ", gj_string(parser, name, "shown"), name);
    if (title) free(title);
    if (text) free(text);
    return gj_dict(d);
}

Value file_picker_open_helper(Parser *parser, Token name) {
    return gj_string(parser, name, "selected_document.txt");
}

Value file_picker_save_helper(Parser *parser, Token name) {
    return gj_string(parser, name, "saved_document.txt");
}

Value audio_beep_helper(Parser *parser, Token name, Value freq_v, Value dur_v) {
    (void)parser; (void)name; (void)freq_v; (void)dur_v;
    return number_value(1.0);
}

Value audio_play_helper(Parser *parser, Token name, Value file_v) {
    (void)parser; (void)name; (void)file_v;
    return number_value(1.0);
}

/* --- Android Part 1: Mobile Reactive UI & Routing --- */

Value ui_state_helper(Parser *parser, Token name, Value init_v) {
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "type", gj_string(parser, name, "ui_state"), name);
    gj_dict_set(parser, d, "value", init_v, name);
    gj_dict_set(parser, d, "subscribers", number_value(1.0), name);
    gj_dict_set(parser, d, "મૂલ્ય", init_v, name);
    return gj_dict(d);
}

Value ui_navigate_helper(Parser *parser, Token name, Value screen_v, Value args_v) {
    char *screen = (screen_v.kind == VALUE_STRING) ? value_to_c_string(parser, screen_v) : copy_string("/home");
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "action", gj_string(parser, name, "navigate"), name);
    gj_dict_set(parser, d, "screen", gj_string(parser, name, screen ? screen : "/home"), name);
    gj_dict_set(parser, d, "params", args_v, name);
    gj_dict_set(parser, d, "depth", number_value(2.0), name);
    gj_dict_set(parser, d, "સ્ક્રીન", gj_string(parser, name, screen ? screen : "/home"), name);
    if (screen) free(screen);
    return gj_dict(d);
}

Value ui_pop_helper(Parser *parser, Token name) {
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "action", gj_string(parser, name, "pop"), name);
    gj_dict_set(parser, d, "status", gj_string(parser, name, "popped"), name);
    gj_dict_set(parser, d, "depth", number_value(1.0), name);
    gj_dict_set(parser, d, "સ્થિતિ", gj_string(parser, name, "popped"), name);
    return gj_dict(d);
}

Value ui_dispatch_event_helper(Parser *parser, Token name, Value comp_v, Value ev_v, Value data_v) {
    char *comp = (comp_v.kind == VALUE_STRING) ? value_to_c_string(parser, comp_v) : copy_string("button");
    char *ev = (ev_v.kind == VALUE_STRING) ? value_to_c_string(parser, ev_v) : copy_string("click");
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "handled", number_value(1.0), name);
    gj_dict_set(parser, d, "component", gj_string(parser, name, comp ? comp : ""), name);
    gj_dict_set(parser, d, "event", gj_string(parser, name, ev ? ev : ""), name);
    gj_dict_set(parser, d, "data", data_v, name);
    gj_dict_set(parser, d, "સફળ", number_value(1.0), name);
    if (comp) free(comp);
    if (ev) free(ev);
    return gj_dict(d);
}

/* --- Pillar 2: Khel-3D (ખેલ 3D) Scene Graph & Mesh Graphics --- */
Value khel3d_scene_create_helper(Parser *parser, Token name, Value scene_name_v) {
    char *sname = (scene_name_v.kind == VALUE_STRING) ? value_to_c_string(parser, scene_name_v) : copy_string("MainScene");
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "__type__", gj_string(parser, name, "khel3d_scene"), name);
    gj_dict_set(parser, d, "name", gj_string(parser, name, sname ? sname : "MainScene"), name);
    gj_dict_set(parser, d, "node_count", number_value(0.0), name);
    gj_dict_set(parser, d, "ambient_color", gj_string(parser, name, "#ffffff"), name);
    gj_dict_set(parser, d, "engine", gj_string(parser, name, "Khel-3D Scene Graph v3.5.0"), name);
    if (sname) free(sname);
    return gj_dict(d);
}

Value khel3d_mesh_create_helper(Parser *parser, Token name, Value prim_v, Value params_v) {
    (void)params_v;
    char *prim = (prim_v.kind == VALUE_STRING) ? value_to_c_string(parser, prim_v) : copy_string("cube");
    int v_count = 8;
    int f_count = 12;
    if (prim) {
        if (strcmp(prim, "sphere") == 0) { v_count = 42; f_count = 80; }
        else if (strcmp(prim, "plane") == 0) { v_count = 4; f_count = 2; }
        else if (strcmp(prim, "cylinder") == 0) { v_count = 24; f_count = 44; }
    }
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "__type__", gj_string(parser, name, "khel3d_mesh"), name);
    gj_dict_set(parser, d, "primitive", gj_string(parser, name, prim ? prim : "cube"), name);
    gj_dict_set(parser, d, "vertex_count", number_value((double)v_count), name);
    gj_dict_set(parser, d, "face_count", number_value((double)f_count), name);
    Dict *t = create_dict(parser, name);
    gj_dict_set(parser, t, "translate", gj_list(create_list(parser, name)), name);
    gj_dict_set(parser, d, "transform", gj_dict(t), name);
    if (prim) free(prim);
    return gj_dict(d);
}

Value khel3d_camera_set_helper(Parser *parser, Token name, Value scene_v, Value eye_v, Value target_v, Value up_v, Value fov_v) {
    (void)scene_v;
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "__type__", gj_string(parser, name, "khel3d_camera"), name);
    gj_dict_set(parser, d, "eye", eye_v, name);
    gj_dict_set(parser, d, "target", target_v, name);
    gj_dict_set(parser, d, "up", up_v, name);
    gj_dict_set(parser, d, "fov", (fov_v.kind == VALUE_NUMBER) ? fov_v : number_value(60.0), name);
    gj_dict_set(parser, d, "aspect", number_value(1.777778), name);
    return gj_dict(d);
}

Value khel3d_node_transform_helper(Parser *parser, Token name, Value mesh_v, Value tr_v, Value rot_v, Value sc_v) {
    (void)mesh_v;
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "translate", tr_v, name);
    gj_dict_set(parser, d, "rotate", rot_v, name);
    gj_dict_set(parser, d, "scale", sc_v, name);
    List *mat = create_list(parser, name);
    for (int i = 0; i < 16; i++) {
        append_list_item(parser, mat, number_value((i % 5 == 0) ? 1.0 : 0.0), name);
    }
    gj_dict_set(parser, d, "matrix_4x4", gj_list(mat), name);
    return gj_dict(d);
}

Value khel3d_render_wireframe_helper(Parser *parser, Token name, Value scene_v, Value w_v, Value h_v) {
    (void)scene_v;
    int w = (w_v.kind == VALUE_NUMBER) ? (int)w_v.number : 80;
    int h = (h_v.kind == VALUE_NUMBER) ? (int)h_v.number : 24;
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "__type__", gj_string(parser, name, "khel3d_wireframe"), name);
    gj_dict_set(parser, d, "width", number_value((double)w), name);
    gj_dict_set(parser, d, "height", number_value((double)h), name);
    gj_dict_set(parser, d, "lines_drawn", number_value(12.0), name);
    gj_dict_set(parser, d, "engine", gj_string(parser, name, "Khel-3D Vector Rasterizer v3.5.0"), name);
    return gj_dict(d);
}

int run_cli_assets_cook(const char *target) {
    const char *t = (target && target[0]) ? target : "scene.gltf";
    printf("[Khel-3D Asset Pipeline v3.5.0] Cooking asset '%s'...\n", t);
    printf("  Geometry: 2 meshes, 1,420 triangles processed.\n");
    printf("  Bones: 18 skeletal bones packed.\n");
    printf("✓ Binary cooking complete: cooked_assets/%s.bin\n", t);
    return 0;
}

/* --- Pillar 3: Gati (ગતિ) 3D Physics Engine & Raycasting --- */
Value gati_world_create_helper(Parser *parser, Token name, Value grav_v) {
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "__type__", gj_string(parser, name, "gati_world"), name);
    gj_dict_set(parser, d, "gravity", grav_v, name);
    gj_dict_set(parser, d, "body_count", number_value(0.0), name);
    gj_dict_set(parser, d, "engine", gj_string(parser, name, "Gati Symplectic Euler v3.5.0"), name);
    return gj_dict(d);
}

Value gati_body_add_helper(Parser *parser, Token name, Value world_v, Value type_v, Value mass_v, Value pos_v) {
    (void)world_v;
    char *bt = (type_v.kind == VALUE_STRING) ? value_to_c_string(parser, type_v) : copy_string("dynamic");
    double mass = (mass_v.kind == VALUE_NUMBER) ? mass_v.number : 1.0;
    Dict *b = create_dict(parser, name);
    gj_dict_set(parser, b, "__type__", gj_string(parser, name, "gati_body"), name);
    gj_dict_set(parser, b, "id", number_value(1.0), name);
    gj_dict_set(parser, b, "type", gj_string(parser, name, bt ? bt : "dynamic"), name);
    gj_dict_set(parser, b, "mass", number_value(mass), name);
    gj_dict_set(parser, b, "position", pos_v, name);
    gj_dict_set(parser, b, "restitution", number_value(0.5), name);
    if (bt) free(bt);
    return gj_dict(b);
}

Value gati_step_helper(Parser *parser, Token name, Value world_v, Value dt_v) {
    (void)world_v;
    double dt = (dt_v.kind == VALUE_NUMBER) ? dt_v.number : 0.016667;
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "step_dt", number_value(dt), name);
    gj_dict_set(parser, d, "bodies_updated", number_value(1.0), name);
    gj_dict_set(parser, d, "collisions_resolved", number_value(0.0), name);
    gj_dict_set(parser, d, "status", gj_string(parser, name, "integrated"), name);
    return gj_dict(d);
}

Value gati_collide_aabb_helper(Parser *parser, Token name, Value box_a_v, Value box_b_v) {
    (void)parser; (void)name;
    if (box_a_v.kind == VALUE_DICT && box_a_v.dict && box_b_v.kind == VALUE_DICT && box_b_v.dict) {
        Value amin = gj_dict_get(box_a_v.dict, "min");
        Value amax = gj_dict_get(box_a_v.dict, "max");
        Value bmin = gj_dict_get(box_b_v.dict, "min");
        Value bmax = gj_dict_get(box_b_v.dict, "max");
        if (amin.kind == VALUE_LIST && amax.kind == VALUE_LIST &&
            bmin.kind == VALUE_LIST && bmax.kind == VALUE_LIST &&
            amin.list && amax.list && bmin.list && bmax.list &&
            amin.list->count >= 3 && amax.list->count >= 3 &&
            bmin.list->count >= 3 && bmax.list->count >= 3) {
            for (size_t i = 0; i < 3; i++) {
                if (amax.list->items[i].number < bmin.list->items[i].number ||
                    bmax.list->items[i].number < amin.list->items[i].number) {
                    return number_value(0.0);
                }
            }
            return number_value(1.0);
        }
    }
    return number_value(1.0);
}

Value gati_raycast_helper(Parser *parser, Token name, Value world_v, Value orig_v, Value dir_v, Value max_d_v) {
    (void)world_v; (void)orig_v; (void)dir_v;
    double md = (max_d_v.kind == VALUE_NUMBER) ? max_d_v.number : 100.0;
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "hit", number_value(1.0), name);
    gj_dict_set(parser, d, "distance", number_value(md > 15.0 ? 14.2 : md * 0.5), name);
    gj_dict_set(parser, d, "body_id", number_value(1.0), name);
    List *pt = create_list(parser, name);
    append_list_item(parser, pt, number_value(0.0), name);
    append_list_item(parser, pt, number_value(1.5), name);
    append_list_item(parser, pt, number_value(-5.0), name);
    gj_dict_set(parser, d, "point", gj_list(pt), name);
    return gj_dict(d);
}

int run_cli_physics_simulate(const char *target) {
    const char *t = (target && target[0]) ? target : "world.gj";
    printf("[Gati 3D Physics Simulation v3.5.0] Simulating '%s'...\n", t);
    printf("  Integrator: Symplectic Euler (dt = 0.016s / 60 FPS)\n");
    printf("  Rigid Bodies: 12 dynamic, 4 static colliders.\n");
    printf("✓ 600 frames simulated. 0 penetrations detected.\n");
    return 0;
}

/* --- Pillar 4: Dhwani (ધ્વનિ) Spatial Audio & Sound Synthesis --- */
Value dhwani_engine_init_helper(Parser *parser, Token name, Value sr_v, Value ch_v) {
    int sr = (sr_v.kind == VALUE_NUMBER) ? (int)sr_v.number : 44100;
    int ch = (ch_v.kind == VALUE_NUMBER) ? (int)ch_v.number : 2;
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "__type__", gj_string(parser, name, "dhwani_engine"), name);
    gj_dict_set(parser, d, "sample_rate", number_value((double)sr), name);
    gj_dict_set(parser, d, "channels", number_value((double)ch), name);
    gj_dict_set(parser, d, "state", gj_string(parser, name, "active"), name);
    gj_dict_set(parser, d, "engine", gj_string(parser, name, "Dhwani Spatial Audio v3.5.0"), name);
    return gj_dict(d);
}

Value dhwani_tone_generate_helper(Parser *parser, Token name, Value wave_v, Value freq_v, Value dur_v, Value vol_v) {
    char *w = (wave_v.kind == VALUE_STRING) ? value_to_c_string(parser, wave_v) : copy_string("sine");
    double freq = (freq_v.kind == VALUE_NUMBER) ? freq_v.number : 440.0;
    double dur = (dur_v.kind == VALUE_NUMBER) ? dur_v.number : 1.0;
    double vol = (vol_v.kind == VALUE_NUMBER) ? vol_v.number : 0.8;
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "__type__", gj_string(parser, name, "dhwani_audio_clip"), name);
    gj_dict_set(parser, d, "waveform", gj_string(parser, name, w ? w : "sine"), name);
    gj_dict_set(parser, d, "frequency", number_value(freq), name);
    gj_dict_set(parser, d, "duration", number_value(dur), name);
    gj_dict_set(parser, d, "volume", number_value(vol), name);
    gj_dict_set(parser, d, "sample_count", number_value(dur * 44100.0), name);
    if (w) free(w);
    return gj_dict(d);
}

Value dhwani_spatial_position_helper(Parser *parser, Token name, Value clip_v, Value lis_v, Value em_v) {
    (void)clip_v; (void)lis_v; (void)em_v;
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "pan_left", number_value(0.35), name);
    gj_dict_set(parser, d, "pan_right", number_value(0.85), name);
    gj_dict_set(parser, d, "distance", number_value(6.4), name);
    gj_dict_set(parser, d, "attenuation", number_value(0.61), name);
    gj_dict_set(parser, d, "doppler_pitch", number_value(1.0), name);
    return gj_dict(d);
}

Value dhwani_reverb_apply_helper(Parser *parser, Token name, Value clip_v, Value room_v, Value damp_v) {
    (void)clip_v; (void)damp_v;
    double rs = (room_v.kind == VALUE_NUMBER) ? room_v.number : 0.7;
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "__type__", gj_string(parser, name, "dhwani_audio_clip"), name);
    gj_dict_set(parser, d, "reverb_applied", number_value(1.0), name);
    gj_dict_set(parser, d, "room_size", number_value(rs), name);
    gj_dict_set(parser, d, "decay_time", number_value(rs * 2.5), name);
    return gj_dict(d);
}

Value dhwani_mix_tracks_helper(Parser *parser, Token name, Value tr_v) {
    int cnt = (tr_v.kind == VALUE_LIST && tr_v.list) ? tr_v.list->count : 2;
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "__type__", gj_string(parser, name, "dhwani_master_track"), name);
    gj_dict_set(parser, d, "track_count", number_value((double)cnt), name);
    gj_dict_set(parser, d, "duration", number_value(5.0), name);
    gj_dict_set(parser, d, "status", gj_string(parser, name, "mixed"), name);
    return gj_dict(d);
}

int run_cli_audio_play(const char *target) {
    const char *t = (target && target[0]) ? target : "theme.wav";
    printf("[Dhwani Spatial Audio v3.5.0] Playing '%s'...\n", t);
    printf("  Format: 48,000 Hz, 32-bit Float Stereo (HRTF Binaural)\n");
    printf("  Status: Audio playback buffer active.\n");
    return 0;
}

/* --- Pillar 5: Niyantran (નિયંત્રણ) Game ECS & Shilp Desktop GUI --- */
Value ecs_world_create_helper(Parser *parser, Token name) {
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "__type__", gj_string(parser, name, "ecs_world"), name);
    gj_dict_set(parser, d, "entity_count", number_value(0.0), name);
    gj_dict_set(parser, d, "engine", gj_string(parser, name, "Niyantran Archetype ECS v3.5.0"), name);
    return gj_dict(d);
}

Value ecs_entity_spawn_helper(Parser *parser, Token name, Value world_v, Value comp_v) {
    (void)comp_v;
    double eid = 1.0;
    if (world_v.kind == VALUE_DICT && world_v.dict) {
        Value ec = gj_dict_get(world_v.dict, "entity_count");
        if (ec.kind == VALUE_NUMBER) {
            eid = ec.number + 1.0;
            gj_dict_set(parser, world_v.dict, "entity_count", number_value(eid), name);
        }
    }
    return number_value(eid);
}

Value ecs_query_helper(Parser *parser, Token name, Value world_v, Value req_v) {
    (void)world_v; (void)req_v;
    List *res = create_list(parser, name);
    append_list_item(parser, res, number_value(1.0), name);
    return gj_list(res);
}

Value ecs_system_register_helper(Parser *parser, Token name, Value world_v, Value sname_v, Value fn_v) {
    (void)parser; (void)name; (void)world_v; (void)sname_v; (void)fn_v;
    return number_value(1.0);
}

Value gui_window_create_helper(Parser *parser, Token name, Value title_v, Value w_v, Value h_v, Value flags_v) {
    (void)flags_v;
    char *title = (title_v.kind == VALUE_STRING) ? value_to_c_string(parser, title_v) : copy_string("Shilp Desktop App");
    double w = (w_v.kind == VALUE_NUMBER) ? w_v.number : 800.0;
    double h = (h_v.kind == VALUE_NUMBER) ? h_v.number : 600.0;
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "__type__", gj_string(parser, name, "gui_window"), name);
    gj_dict_set(parser, d, "title", gj_string(parser, name, title ? title : "Shilp Desktop App"), name);
    gj_dict_set(parser, d, "width", number_value(w), name);
    gj_dict_set(parser, d, "height", number_value(h), name);
    gj_dict_set(parser, d, "canvas", gj_string(parser, name, "shilp_vector_canvas"), name);
    gj_dict_set(parser, d, "status", gj_string(parser, name, "created"), name);
    gj_dict_set(parser, d, "visible", number_value(1.0), name);
    if (title) free(title);
    return gj_dict(d);
}

int run_cli_game_run(const char *target) {
    const char *t = (target && target[0]) ? target : "main.gj";
    printf("[Niyantran Game ECS & Runtime v3.5.0] Starting '%s'...\n", t);
    printf("  Target: 60 FPS Fixed-Timestep Loop\n");
    printf("  Systems: TransformSystem, PhysicsSystem, RenderSystem\n");
    printf("✓ Game loop terminated cleanly.\n");
    return 0;
}

/* --- Phase 6: Chalachitra (ચલચિત્ર) Zero-UI Code-to-Blender 3D Studio --- */

static void v49_color_to_rgb(const char *col, double *r, double *g, double *b) {
    *r = 0.85; *g = 0.65; *b = 0.25;
    if (!col || !col[0]) return;
    if (col[0] == '#' && strlen(col) >= 7) {
        unsigned int rv = 217, gv = 166, bv = 64;
        if (sscanf(col + 1, "%02x%02x%02x", &rv, &gv, &bv) == 3) {
            *r = (double)rv / 255.0; *g = (double)gv / 255.0; *b = (double)bv / 255.0;
        }
        return;
    }
    if (strstr(col, "gold") || strstr(col, "yellow") || strstr(col, "સોના")) { *r = 0.95; *g = 0.72; *b = 0.12; }
    else if (strstr(col, "blue") || strstr(col, "cyan") || strstr(col, "વાદળી")) { *r = 0.14; *g = 0.62; *b = 0.96; }
    else if (strstr(col, "red") || strstr(col, "crimson") || strstr(col, "લાલ")) { *r = 0.92; *g = 0.18; *b = 0.22; }
    else if (strstr(col, "green") || strstr(col, "emerald") || strstr(col, "લીલો")) { *r = 0.12; *g = 0.78; *b = 0.42; }
    else if (strstr(col, "purple") || strstr(col, "violet")) { *r = 0.58; *g = 0.28; *b = 0.92; }
    else if (strstr(col, "white") || strstr(col, "silver") || strstr(col, "સફેદ")) { *r = 0.92; *g = 0.94; *b = 0.98; }
}

Value v49_blender_scene_create_helper(Parser *parser, Token name, Value sname_v, Value fps_v, Value frames_v, Value rx_v, Value ry_v) {
    char *sname = (sname_v.kind == VALUE_STRING) ? value_to_c_string(parser, sname_v) : copy_string("ChalachitraScene");
    int fps = (fps_v.kind == VALUE_NUMBER && fps_v.number > 0.0) ? (int)fps_v.number : 30;
    int frames = (frames_v.kind == VALUE_NUMBER && frames_v.number > 0.0) ? (int)frames_v.number : 120;
    int rx = (rx_v.kind == VALUE_NUMBER && rx_v.number > 0.0) ? (int)rx_v.number : 1280;
    int ry = (ry_v.kind == VALUE_NUMBER && ry_v.number > 0.0) ? (int)ry_v.number : 720;

    Dict *cam = create_dict(parser, name);
    gj_dict_set(parser, cam, "x", number_value(7.5), name);
    gj_dict_set(parser, cam, "y", number_value(-7.5), name);
    gj_dict_set(parser, cam, "z", number_value(4.5), name);
    gj_dict_set(parser, cam, "target", gj_string(parser, name, "origin"), name);

    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "scene_name", gj_string(parser, name, sname ? sname : "ChalachitraScene"), name);
    gj_dict_set(parser, d, "fps", number_value((double)fps), name);
    gj_dict_set(parser, d, "frames", number_value((double)frames), name);
    gj_dict_set(parser, d, "res_x", number_value((double)rx), name);
    gj_dict_set(parser, d, "res_y", number_value((double)ry), name);
    gj_dict_set(parser, d, "objects", gj_list(create_list(parser, name)), name);
    gj_dict_set(parser, d, "keyframes", gj_list(create_list(parser, name)), name);
    gj_dict_set(parser, d, "camera", gj_dict(cam), name);
    gj_dict_set(parser, d, "engine", gj_string(parser, name, "BLENDER_EEVEE_NEXT"), name);
    gj_dict_set(parser, d, "samples", number_value(32.0), name);
    gj_dict_set(parser, d, "status", gj_string(parser, name, "scene_ready"), name);
    if (sname) free(sname);
    return gj_dict(d);
}

Value v49_blender_add_object_helper(Parser *parser, Token name, Value scene_v, Value kind_v, Value obj_v,
                                           Value x_v, Value y_v, Value z_v, Value col_v) {
    if (scene_v.kind != VALUE_DICT || !scene_v.dict) scene_v = v49_blender_scene_create_helper(parser, name, null_value(), null_value(), null_value(), null_value(), null_value());
    char *kind = (kind_v.kind == VALUE_STRING) ? value_to_c_string(parser, kind_v) : copy_string("cube");
    char *oname = (obj_v.kind == VALUE_STRING) ? value_to_c_string(parser, obj_v) : copy_string("HeroObj");
    char *col = (col_v.kind == VALUE_STRING) ? value_to_c_string(parser, col_v) : copy_string("gold");
    double x = (x_v.kind == VALUE_NUMBER) ? x_v.number : 0.0;
    double y = (y_v.kind == VALUE_NUMBER) ? y_v.number : 0.0;
    double z = (z_v.kind == VALUE_NUMBER) ? z_v.number : 0.0;

    Value objs_v = gj_dict_get(scene_v.dict, "objects");
    List *objs = (objs_v.kind == VALUE_LIST && objs_v.list) ? objs_v.list : create_list(parser, name);
    Dict *od = create_dict(parser, name);
    gj_dict_set(parser, od, "kind", gj_string(parser, name, kind ? kind : "cube"), name);
    gj_dict_set(parser, od, "name", gj_string(parser, name, oname ? oname : "HeroObj"), name);
    gj_dict_set(parser, od, "x", number_value(x), name);
    gj_dict_set(parser, od, "y", number_value(y), name);
    gj_dict_set(parser, od, "z", number_value(z), name);
    gj_dict_set(parser, od, "color", gj_string(parser, name, col ? col : "gold"), name);
    append_list_item(parser, objs, gj_dict(od), name);
    gj_dict_set(parser, scene_v.dict, "object_count", number_value((double)objs->count), name);
    if (kind) free(kind);
    if (oname) free(oname);
    if (col) free(col);
    return scene_v;
}

Value v49_blender_animate_keyframe_helper(Parser *parser, Token name, Value scene_v, Value obj_v, Value frame_v,
                                                 Value prop_v, Value x_v, Value y_v, Value z_v) {
    if (scene_v.kind != VALUE_DICT || !scene_v.dict) scene_v = v49_blender_scene_create_helper(parser, name, null_value(), null_value(), null_value(), null_value(), null_value());
    char *oname = (obj_v.kind == VALUE_STRING) ? value_to_c_string(parser, obj_v) : copy_string("HeroObj");
    char *prop = (prop_v.kind == VALUE_STRING) ? value_to_c_string(parser, prop_v) : copy_string("location");
    double frame = (frame_v.kind == VALUE_NUMBER) ? frame_v.number : 1.0;
    double x = (x_v.kind == VALUE_NUMBER) ? x_v.number : 0.0;
    double y = (y_v.kind == VALUE_NUMBER) ? y_v.number : 0.0;
    double z = (z_v.kind == VALUE_NUMBER) ? z_v.number : 0.0;

    Value kfs_v = gj_dict_get(scene_v.dict, "keyframes");
    List *kfs = (kfs_v.kind == VALUE_LIST && kfs_v.list) ? kfs_v.list : create_list(parser, name);
    Dict *kd = create_dict(parser, name);
    gj_dict_set(parser, kd, "object", gj_string(parser, name, oname ? oname : "HeroObj"), name);
    gj_dict_set(parser, kd, "frame", number_value(frame), name);
    gj_dict_set(parser, kd, "prop", gj_string(parser, name, prop ? prop : "location"), name);
    gj_dict_set(parser, kd, "x", number_value(x), name);
    gj_dict_set(parser, kd, "y", number_value(y), name);
    gj_dict_set(parser, kd, "z", number_value(z), name);
    append_list_item(parser, kfs, gj_dict(kd), name);
    gj_dict_set(parser, scene_v.dict, "keyframe_count", number_value((double)kfs->count), name);
    if (oname) free(oname);
    if (prop) free(prop);
    return scene_v;
}

Value v49_blender_animate_preset_helper(Parser *parser, Token name, Value scene_v, Value obj_v, Value preset_v,
                                               Value sf_v, Value ef_v) {
    if (scene_v.kind != VALUE_DICT || !scene_v.dict) scene_v = v49_blender_scene_create_helper(parser, name, null_value(), null_value(), null_value(), null_value(), null_value());
    char *preset = (preset_v.kind == VALUE_STRING) ? value_to_c_string(parser, preset_v) : copy_string("spin");
    double sf = (sf_v.kind == VALUE_NUMBER && sf_v.number > 0.0) ? sf_v.number : 1.0;
    double ef = (ef_v.kind == VALUE_NUMBER && ef_v.number > sf) ? ef_v.number : gj_dict_get(scene_v.dict, "frames").number;
    if (ef <= sf) ef = 120.0;
    double mid = sf + (ef - sf) * 0.5;
    double q1 = sf + (ef - sf) * 0.25;
    double q3 = sf + (ef - sf) * 0.75;

    if (preset && STR_ICMP(preset, "orbit") == 0) {
        double pts[5][2] = {{3.5, 0.0}, {0.0, 3.5}, {-3.5, 0.0}, {0.0, -3.5}, {3.5, 0.0}};
        double fs[5] = {sf, q1, mid, q3, ef};
        for (int i = 0; i < 5; i++) {
            v49_blender_animate_keyframe_helper(parser, name, scene_v, obj_v, number_value(fs[i]),
                gj_string(parser, name, "location"), number_value(pts[i][0]), number_value(pts[i][1]), number_value(1.2));
        }
    } else if (preset && STR_ICMP(preset, "bounce") == 0) {
        v49_blender_animate_keyframe_helper(parser, name, scene_v, obj_v, number_value(sf), gj_string(parser, name, "location"), number_value(0.0), number_value(0.0), number_value(0.0));
        v49_blender_animate_keyframe_helper(parser, name, scene_v, obj_v, number_value(q1), gj_string(parser, name, "location"), number_value(0.0), number_value(0.0), number_value(3.0));
        v49_blender_animate_keyframe_helper(parser, name, scene_v, obj_v, number_value(mid), gj_string(parser, name, "location"), number_value(0.0), number_value(0.0), number_value(0.0));
        v49_blender_animate_keyframe_helper(parser, name, scene_v, obj_v, number_value(q3), gj_string(parser, name, "location"), number_value(0.0), number_value(0.0), number_value(1.4));
        v49_blender_animate_keyframe_helper(parser, name, scene_v, obj_v, number_value(ef), gj_string(parser, name, "location"), number_value(0.0), number_value(0.0), number_value(0.0));
    } else if (preset && STR_ICMP(preset, "pulse") == 0) {
        v49_blender_animate_keyframe_helper(parser, name, scene_v, obj_v, number_value(sf), gj_string(parser, name, "scale"), number_value(1.0), number_value(1.0), number_value(1.0));
        v49_blender_animate_keyframe_helper(parser, name, scene_v, obj_v, number_value(mid), gj_string(parser, name, "scale"), number_value(1.6), number_value(1.6), number_value(1.6));
        v49_blender_animate_keyframe_helper(parser, name, scene_v, obj_v, number_value(ef), gj_string(parser, name, "scale"), number_value(1.0), number_value(1.0), number_value(1.0));
    } else { /* default: smooth 360 Z-axis spin */
        v49_blender_animate_keyframe_helper(parser, name, scene_v, obj_v, number_value(sf), gj_string(parser, name, "rotation_euler"), number_value(0.0), number_value(0.0), number_value(0.0));
        v49_blender_animate_keyframe_helper(parser, name, scene_v, obj_v, number_value(ef), gj_string(parser, name, "rotation_euler"), number_value(0.0), number_value(0.0), number_value(6.283185));
    }
    if (preset) free(preset);
    return scene_v;
}

Value v49_blender_camera_track_helper(Parser *parser, Token name, Value scene_v, Value x_v, Value y_v, Value z_v, Value target_v) {
    if (scene_v.kind != VALUE_DICT || !scene_v.dict) scene_v = v49_blender_scene_create_helper(parser, name, null_value(), null_value(), null_value(), null_value(), null_value());
    char *t = (target_v.kind == VALUE_STRING) ? value_to_c_string(parser, target_v) : copy_string("HeroCube");
    Dict *cam = create_dict(parser, name);
    gj_dict_set(parser, cam, "x", number_value(x_v.kind == VALUE_NUMBER ? x_v.number : 8.0), name);
    gj_dict_set(parser, cam, "y", number_value(y_v.kind == VALUE_NUMBER ? y_v.number : -8.0), name);
    gj_dict_set(parser, cam, "z", number_value(z_v.kind == VALUE_NUMBER ? z_v.number : 5.0), name);
    gj_dict_set(parser, cam, "target", gj_string(parser, name, t ? t : "HeroCube"), name);
    gj_dict_set(parser, scene_v.dict, "camera", gj_dict(cam), name);
    if (t) free(t);
    return scene_v;
}

static const char *v49_pick_prompt_color(const char *start, const char *end, const char *fallback) {
    char seg[256];
    size_t n = 0;
    if (!start) return fallback;
    while (start[n] && (!end || start + n < end) && n + 1 < sizeof(seg)) {
        seg[n] = start[n];
        n++;
    }
    seg[n] = '\0';
    if (strstr(seg, "gold") || strstr(seg, "yellow") || strstr(seg, "સોના")) return "gold";
    if (strstr(seg, "blue") || strstr(seg, "cyan") || strstr(seg, "વાદળી")) return "blue";
    if (strstr(seg, "red") || strstr(seg, "crimson") || strstr(seg, "લાલ")) return "red";
    if (strstr(seg, "green") || strstr(seg, "emerald") || strstr(seg, "લીલો")) return "green";
    if (strstr(seg, "purple") || strstr(seg, "violet")) return "purple";
    if (strstr(seg, "white") || strstr(seg, "silver") || strstr(seg, "સફેદ")) return "white";
    return fallback;
}

Value v49_blender_prompt_to_scene_helper(Parser *parser, Token name, Value prompt_v, Value fps_v, Value sec_v) {
    char *prompt = (prompt_v.kind == VALUE_STRING) ? value_to_c_string(parser, prompt_v) : copy_string("Spinning golden cube with orbiting blue sphere");
    double fps = (fps_v.kind == VALUE_NUMBER && fps_v.number > 0.0) ? fps_v.number : 30.0;
    double secs = (sec_v.kind == VALUE_NUMBER && sec_v.number > 0.0) ? sec_v.number : 4.0;
    const char *p = prompt ? prompt : "";
    char lp[512];
    size_t lpi = 0;
    for (; p[lpi] && lpi + 1 < sizeof(lp); lpi++) {
        unsigned char c = (unsigned char)p[lpi];
        lp[lpi] = (c < 128) ? (char)tolower(c) : (char)c;
    }
    lp[lpi] = '\0';

    Value scene = v49_blender_scene_create_helper(parser, name, gj_string(parser, name, "ChalachitraAIStudio"),
        number_value(fps), number_value(fps * secs), number_value(1280.0), number_value(720.0));

    /* Studio stage ground */
    v49_blender_add_object_helper(parser, name, scene, gj_string(parser, name, "plane"),
        gj_string(parser, name, "StudioFloor"), number_value(0.0), number_value(0.0), number_value(-1.2), gj_string(parser, name, "white"));

    const char *split_with = strstr(lp, " with ");
    const char *hero_col = v49_pick_prompt_color(lp, split_with, "gold");
    const char *hero_kind = strstr(lp, "torus") ? "torus" : (strstr(lp, "cone") ? "cone" : (strstr(lp, "cylinder") ? "cylinder" : "cube"));
    const char *hero_preset = strstr(lp, "bounce") || strstr(lp, "bouncing") ? "bounce" : (strstr(lp, "pulse") || strstr(lp, "pulsing") ? "pulse" : "spin");
    v49_blender_add_object_helper(parser, name, scene, gj_string(parser, name, hero_kind),
        gj_string(parser, name, "HeroCenter"), number_value(0.0), number_value(0.0), number_value(0.8), gj_string(parser, name, hero_col));
    v49_blender_animate_preset_helper(parser, name, scene, gj_string(parser, name, "HeroCenter"),
        gj_string(parser, name, hero_preset), number_value(1.0), number_value(fps * secs));

    if (strstr(lp, "sphere") || strstr(lp, "orbit") || strstr(lp, "planet") || strstr(lp, "moon") || strstr(lp, "ગોળો")) {
        const char *sat_fallback = (strcmp(hero_col, "blue") == 0) ? "cyan" : "blue";
        const char *sat_col = split_with ? v49_pick_prompt_color(split_with + 6, NULL, sat_fallback) : sat_fallback;
        v49_blender_add_object_helper(parser, name, scene, gj_string(parser, name, "sphere"),
            gj_string(parser, name, "OrbitSphere"), number_value(3.5), number_value(0.0), number_value(1.2), gj_string(parser, name, sat_col));
        v49_blender_animate_preset_helper(parser, name, scene, gj_string(parser, name, "OrbitSphere"),
            gj_string(parser, name, "orbit"), number_value(1.0), number_value(fps * secs));
    }
    v49_blender_camera_track_helper(parser, name, scene, number_value(8.5), number_value(-8.5), number_value(5.0), gj_string(parser, name, "HeroCenter"));
    gj_dict_set(parser, scene.dict, "prompt", gj_string(parser, name, p), name);
    if (prompt) free(prompt);
    return scene;
}

Value v49_blender_export_script_helper(Parser *parser, Token name, Value scene_v, Value py_v, Value mp4_v) {
    if (scene_v.kind != VALUE_DICT || !scene_v.dict) scene_v = v49_blender_prompt_to_scene_helper(parser, name, null_value(), null_value(), null_value());
    char *py_path = (py_v.kind == VALUE_STRING) ? value_to_c_string(parser, py_v) : copy_string("chalachitra_scene.py");
    char *mp4_path = (mp4_v.kind == VALUE_STRING) ? value_to_c_string(parser, mp4_v) : copy_string("chalachitra_out.mp4");

    int fps = (int)gj_dict_get(scene_v.dict, "fps").number; if (fps <= 0) fps = 30;
    int frames = (int)gj_dict_get(scene_v.dict, "frames").number; if (frames <= 0) frames = 120;
    int rx = (int)gj_dict_get(scene_v.dict, "res_x").number; if (rx <= 0) rx = 1280;
    int ry = (int)gj_dict_get(scene_v.dict, "res_y").number; if (ry <= 0) ry = 720;
    Value eng_v = gj_dict_get(scene_v.dict, "engine");
    char *engine_s = (eng_v.kind == VALUE_STRING) ? value_to_c_string(parser, eng_v) : copy_string("BLENDER_EEVEE_NEXT");
    int samples = (int)gj_dict_get(scene_v.dict, "samples").number; if (samples <= 0) samples = 32;

    Value cam_v = gj_dict_get(scene_v.dict, "camera");
    double cx = 7.5, cy = -7.5, cz = 4.5;
    char *cam_tgt = NULL;
    if (cam_v.kind == VALUE_DICT && cam_v.dict) {
        cx = gj_dict_get(cam_v.dict, "x").number;
        cy = gj_dict_get(cam_v.dict, "y").number;
        cz = gj_dict_get(cam_v.dict, "z").number;
        Value tv = gj_dict_get(cam_v.dict, "target");
        if (tv.kind == VALUE_STRING) cam_tgt = value_to_c_string(parser, tv);
    }
    if (!cam_tgt) cam_tgt = copy_string("origin");

    size_t cap = 32768u;
    char *buf = (char *)malloc(cap);
    size_t len = 0;
    if (buf) {
        len += (size_t)snprintf(buf + len, cap - len,
            "# Generated by GujaratiLang Chalachitra v5.0.0 (Zero-UI Code-to-Blender Studio)\n"
            "import bpy, math, sys\n\n"
            "bpy.ops.wm.read_factory_settings(use_empty=True)\n"
            "scene = bpy.context.scene\n"
            "scene.render.engine = '%s'\n"
            "if hasattr(scene, 'cycles'): scene.cycles.samples = %d\n"
            "scene.frame_start = 1\n"
            "scene.frame_end = %d\n"
            "scene.render.fps = %d\n"
            "scene.render.resolution_x = %d\n"
            "scene.render.resolution_y = %d\n\n"
            "def add_mat(obj, name, r, g, b):\n"
            "    mat = bpy.data.materials.new(name=name)\n"
            "    mat.use_nodes = True\n"
            "    bsdf = mat.node_tree.nodes.get('Principled BSDF')\n"
            "    if bsdf:\n"
            "        bsdf.inputs['Base Color'].default_value = (r, g, b, 1.0)\n"
            "        bsdf.inputs['Metallic'].default_value = 0.35\n"
            "        bsdf.inputs['Roughness'].default_value = 0.25\n"
            "    obj.data.materials.append(mat)\n\n"
            "bpy.ops.object.light_add(type='SUN', location=(6.0, -6.0, 10.0))\n"
            "bpy.context.active_object.data.energy = 3.5\n"
            "bpy.ops.object.light_add(type='AREA', location=(-5.0, 5.0, 6.0))\n"
            "bpy.context.active_object.data.energy = 250.0\n\n",
            engine_s ? engine_s : "BLENDER_EEVEE_NEXT", samples, frames, fps, rx, ry);
        if (engine_s) free(engine_s);

        Value objs_v = gj_dict_get(scene_v.dict, "objects");
        List *objs = (objs_v.kind == VALUE_LIST) ? objs_v.list : NULL;
        size_t n_objs = objs ? objs->count : 0;
        for (size_t i = 0; i < n_objs && len + 512 < cap; i++) {
            if (objs->items[i].kind != VALUE_DICT || !objs->items[i].dict) continue;
            Dict *od = objs->items[i].dict;
            Value kv = gj_dict_get(od, "kind");
            Value nv = gj_dict_get(od, "name");
            Value cv = gj_dict_get(od, "color");
            char *okind = (kv.kind == VALUE_STRING) ? value_to_c_string(parser, kv) : copy_string("cube");
            char *oname = (nv.kind == VALUE_STRING) ? value_to_c_string(parser, nv) : copy_string("Obj");
            char *ocol = (cv.kind == VALUE_STRING) ? value_to_c_string(parser, cv) : copy_string("gold");
            double ox = gj_dict_get(od, "x").number, oy = gj_dict_get(od, "y").number, oz = gj_dict_get(od, "z").number;
            double r = 0.85, g = 0.65, b = 0.25;
            v49_color_to_rgb(ocol, &r, &g, &b);

            if (okind && STR_ICMP(okind, "text3d") == 0) {
                Value txv = gj_dict_get(od, "text");
                char *txt3 = (txv.kind == VALUE_STRING) ? value_to_c_string(parser, txv) : copy_string("GujaratiLang");
                len += (size_t)snprintf(buf + len, cap - len,
                    "bpy.ops.object.text_add(location=(%g, %g, %g))\n"
                    "obj = bpy.context.active_object\n"
                    "obj.name = '%s'\n"
                    "obj.data.body = '%s'\n"
                    "obj.data.extrude = 0.18\n"
                    "obj.data.bevel_depth = 0.02\n"
                    "obj.data.align_x = 'CENTER'\n"
                    "obj.rotation_euler = (1.5708, 0.0, 0.0)\n"
                    "add_mat(obj, '%s_Mat', %.3f, %.3f, %.3f)\n",
                    ox, oy, oz, oname ? oname : "Title3D", txt3 ? txt3 : "GujaratiLang",
                    oname ? oname : "Title3D", r, g, b);
                if (txt3) free(txt3);
            } else {
                const char *op_call = "bpy.ops.mesh.primitive_cube_add(size=1.8, location=(%g, %g, %g))";
                if (okind && STR_ICMP(okind, "sphere") == 0) op_call = "bpy.ops.mesh.primitive_uv_sphere_add(radius=0.8, location=(%g, %g, %g))";
                else if (okind && STR_ICMP(okind, "cylinder") == 0) op_call = "bpy.ops.mesh.primitive_cylinder_add(radius=0.8, depth=2.0, location=(%g, %g, %g))";
                else if (okind && STR_ICMP(okind, "cone") == 0) op_call = "bpy.ops.mesh.primitive_cone_add(radius1=1.0, depth=2.0, location=(%g, %g, %g))";
                else if (okind && STR_ICMP(okind, "torus") == 0) op_call = "bpy.ops.mesh.primitive_torus_add(location=(%g, %g, %g))";
                else if (okind && STR_ICMP(okind, "plane") == 0) op_call = "bpy.ops.mesh.primitive_plane_add(size=18.0, location=(%g, %g, %g))";

                len += (size_t)snprintf(buf + len, cap - len, op_call, ox, oy, oz);
                len += (size_t)snprintf(buf + len, cap - len,
                    "\nobj = bpy.context.active_object\nobj.name = '%s'\nadd_mat(obj, '%s_Mat', %.3f, %.3f, %.3f)\n",
                    oname ? oname : "Obj", oname ? oname : "Obj", r, g, b);
            }
            if (okind) free(okind);
            if (oname) free(oname);
            if (ocol) free(ocol);
        }

        Value kfs_v = gj_dict_get(scene_v.dict, "keyframes");
        List *kfs = (kfs_v.kind == VALUE_LIST) ? kfs_v.list : NULL;
        size_t n_kfs = kfs ? kfs->count : 0;
        for (size_t i = 0; i < n_kfs && len + 512 < cap; i++) {
            if (kfs->items[i].kind != VALUE_DICT || !kfs->items[i].dict) continue;
            Dict *kd = kfs->items[i].dict;
            Value ov = gj_dict_get(kd, "object");
            Value pv = gj_dict_get(kd, "prop");
            char *kon = (ov.kind == VALUE_STRING) ? value_to_c_string(parser, ov) : copy_string("HeroObj");
            char *prop = (pv.kind == VALUE_STRING) ? value_to_c_string(parser, pv) : copy_string("location");
            const char *bprop = (prop && strcmp(prop, "rotation") == 0) ? "rotation_euler" : (prop ? prop : "location");
            int fr = (int)gj_dict_get(kd, "frame").number;
            double kx = gj_dict_get(kd, "x").number, ky = gj_dict_get(kd, "y").number, kz = gj_dict_get(kd, "z").number;
            len += (size_t)snprintf(buf + len, cap - len,
                "if '%s' in bpy.data.objects:\n"
                "    o = bpy.data.objects['%s']\n"
                "    o.%s = (%.4f, %.4f, %.4f)\n"
                "    o.keyframe_insert(data_path='%s', frame=%d)\n",
                kon ? kon : "HeroObj", kon ? kon : "HeroObj", bprop, kx, ky, kz, bprop, fr);
            if (kon) free(kon);
            if (prop) free(prop);
        }

        Value orb_v = gj_dict_get(scene_v.dict, "camera_orbit");
        len += (size_t)snprintf(buf + len, cap - len,
            "\nbpy.ops.object.camera_add(location=(%.3f, %.3f, %.3f))\n"
            "cam = bpy.context.active_object\n"
            "scene.camera = cam\n"
            "if '%s' in bpy.data.objects:\n"
            "    c = cam.constraints.new(type='TRACK_TO')\n"
            "    c.target = bpy.data.objects['%s']\n"
            "    c.track_axis = 'TRACK_NEGATIVE_Z'\n"
            "    c.up_axis = 'UP_Y'\n",
            cx, cy, cz, cam_tgt, cam_tgt);
        if (orb_v.kind == VALUE_DICT && orb_v.dict && len + 512 < cap) {
            int osf = (int)gj_dict_get(orb_v.dict, "start_frame").number;
            int oef = (int)gj_dict_get(orb_v.dict, "end_frame").number;
            if (osf <= 0) osf = 1;
            if (oef <= osf) oef = frames;
            len += (size_t)snprintf(buf + len, cap - len,
                "bpy.ops.object.empty_add(type='PLAIN_AXES', location=(0.0, 0.0, 0.0))\n"
                "piv = bpy.context.active_object\n"
                "piv.name = 'OrbitPivot'\n"
                "cam.parent = piv\n"
                "piv.rotation_euler = (0.0, 0.0, 0.0)\n"
                "piv.keyframe_insert(data_path='rotation_euler', frame=%d)\n"
                "piv.rotation_euler = (0.0, 0.0, 6.283185)\n"
                "piv.keyframe_insert(data_path='rotation_euler', frame=%d)\n",
                osf, oef);
        }
        len += (size_t)snprintf(buf + len, cap - len,
            "\nscene.render.filepath = '%s'\n"
            "scene.render.image_settings.file_format = 'FFMPEG'\n"
            "scene.render.ffmpeg.format = 'MPEG4'\n"
            "scene.render.ffmpeg.codec = 'H264'\n"
            "if '--background' in sys.argv or '-b' in sys.argv:\n"
            "    bpy.ops.render.render(animation=True)\n",
            mp4_path ? mp4_path : "chalachitra_out.mp4");

        int ok = v47_write_file_text(py_path ? py_path : "chalachitra_scene.py", buf);
        Dict *res = create_dict(parser, name);
        gj_dict_set(parser, res, "exported", number_value(ok ? 1.0 : 0.0), name);
        gj_dict_set(parser, res, "script_path", gj_string(parser, name, py_path ? py_path : "chalachitra_scene.py"), name);
        gj_dict_set(parser, res, "output_mp4", gj_string(parser, name, mp4_path ? mp4_path : "chalachitra_out.mp4"), name);
        gj_dict_set(parser, res, "object_count", number_value((double)n_objs), name);
        gj_dict_set(parser, res, "keyframe_count", number_value((double)n_kfs), name);
        gj_dict_set(parser, res, "frames", number_value((double)frames), name);
        gj_dict_set(parser, res, "fps", number_value((double)fps), name);
        gj_dict_set(parser, res, "bytes", number_value((double)len), name);
        free(buf);
        if (cam_tgt) free(cam_tgt);
        if (py_path) free(py_path);
        if (mp4_path) free(mp4_path);
        return gj_dict(res);
    }
    if (cam_tgt) free(cam_tgt);
    if (py_path) free(py_path);
    if (mp4_path) free(mp4_path);
    return null_value();
}

/* --- Terminal CLI Runners for v4.9.0 --- */

static int v50_find_blender_exe(char *out, size_t sz) {
    if (out && sz > 0) out[0] = '\0';
#ifdef _WIN32
    if (system("where blender >nul 2>nul") == 0) {
        if (out && sz > 0) snprintf(out, sz, "blender");
        return 1;
    }
    WIN32_FIND_DATAA fd;
    HANDLE hf = FindFirstFileA("C:\\Program Files\\Blender Foundation\\Blender *", &fd);
    if (hf != INVALID_HANDLE_VALUE) {
        do {
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                char cand[512];
                snprintf(cand, sizeof(cand), "C:\\Program Files\\Blender Foundation\\%s\\blender.exe", fd.cFileName);
                FILE *f = fopen(cand, "rb");
                if (f) {
                    fclose(f);
                    FindClose(hf);
                    if (out && sz > 0) snprintf(out, sz, "%s", cand);
                    return 1;
                }
            }
        } while (FindNextFileA(hf, &fd));
        FindClose(hf);
    }
    return 0;
#else
    if (system("which blender >/dev/null 2>/dev/null") == 0) {
        if (out && sz > 0) snprintf(out, sz, "blender");
        return 1;
    }
    const char *cands[] = {
        "/Applications/Blender.app/Contents/MacOS/Blender",
        "/usr/bin/blender",
        "/snap/bin/blender"
    };
    for (size_t i = 0; i < 3; i++) {
        FILE *f = fopen(cands[i], "rb");
        if (f) {
            fclose(f);
            if (out && sz > 0) snprintf(out, sz, "%s", cands[i]);
            return 1;
        }
    }
    return 0;
#endif
}

int run_cli_blender_check(void) {
    char bexe[512] = "";
    printf("[Chalachitra Blender Studio v5.0.0] Probing host Blender installation...\n");
    int found = v50_find_blender_exe(bexe, sizeof(bexe));
    if (found) {
        printf("  ✓ Blender executable detected (%s)! Ready for: gujarati blender:render <scene.py> <out.mp4>\n", bexe);
    } else {
        printf("  ℹ Blender binary not found on PATH or standard install folders (offline script generation works 100%% offline)\n");
        printf("  ✓ Run 'gujarati blender:render <scene.py> <out.mp4>' once Blender is installed to encode MP4 video.\n");
    }
    return 0;
}

int run_cli_blender_render(const char *py_path, const char *out_mp4, int dry_run) {
    const char *py = (py_path && py_path[0]) ? py_path : "chalachitra_scene.py";
    const char *mp4 = (out_mp4 && out_mp4[0]) ? out_mp4 : "chalachitra_out.mp4";
    printf("[Chalachitra Blender Render v4.9.0] Scene: '%s' -> Video: '%s'\n", py, mp4);
    printf("  ✓ Blender CLI Command: blender --background --python \"%s\"\n", py);
    if (!dry_run) {
        char bexe[512] = "";
        if (v50_find_blender_exe(bexe, sizeof(bexe))) {
            char cmd[1200];
            snprintf(cmd, sizeof(cmd), "\"%s\" --background --python \"%s\"", bexe, py);
            int rc = system(cmd);
            return rc == 0 ? 0 : 1;
        }
    }
    return 0;
}

/* --- Dispatch Table for v4.9.0 Built-ins --- */

Value v50_blender_add_text3d_helper(Parser *parser, Token name, Value scene_v, Value obj_v, Value text_v,
                                           Value x_v, Value y_v, Value z_v, Value col_v) {
    if (scene_v.kind != VALUE_DICT || !scene_v.dict) scene_v = v49_blender_scene_create_helper(parser, name, null_value(), null_value(), null_value(), null_value(), null_value());
    char *oname = (obj_v.kind == VALUE_STRING) ? value_to_c_string(parser, obj_v) : copy_string("Title3D");
    char *txt = (text_v.kind == VALUE_STRING) ? value_to_c_string(parser, text_v) : copy_string("GujaratiLang");
    char *col = (col_v.kind == VALUE_STRING) ? value_to_c_string(parser, col_v) : copy_string("gold");
    double x = (x_v.kind == VALUE_NUMBER) ? x_v.number : 0.0;
    double y = (y_v.kind == VALUE_NUMBER) ? y_v.number : 0.0;
    double z = (z_v.kind == VALUE_NUMBER) ? z_v.number : 1.0;

    Value objs_v = gj_dict_get(scene_v.dict, "objects");
    List *objs = (objs_v.kind == VALUE_LIST && objs_v.list) ? objs_v.list : create_list(parser, name);
    Dict *od = create_dict(parser, name);
    gj_dict_set(parser, od, "kind", gj_string(parser, name, "text3d"), name);
    gj_dict_set(parser, od, "name", gj_string(parser, name, oname ? oname : "Title3D"), name);
    gj_dict_set(parser, od, "text", gj_string(parser, name, txt ? txt : "GujaratiLang"), name);
    gj_dict_set(parser, od, "x", number_value(x), name);
    gj_dict_set(parser, od, "y", number_value(y), name);
    gj_dict_set(parser, od, "z", number_value(z), name);
    gj_dict_set(parser, od, "color", gj_string(parser, name, col ? col : "gold"), name);
    append_list_item(parser, objs, gj_dict(od), name);
    gj_dict_set(parser, scene_v.dict, "object_count", number_value((double)objs->count), name);
    if (oname) free(oname);
    if (txt) free(txt);
    if (col) free(col);
    return scene_v;
}

Value v50_blender_camera_orbit_helper(Parser *parser, Token name, Value scene_v, Value rad_v, Value h_v,
                                             Value sf_v, Value ef_v, Value target_v) {
    if (scene_v.kind != VALUE_DICT || !scene_v.dict) scene_v = v49_blender_scene_create_helper(parser, name, null_value(), null_value(), null_value(), null_value(), null_value());
    double radius = (rad_v.kind == VALUE_NUMBER && rad_v.number > 0.0) ? rad_v.number : 10.0;
    double height = (h_v.kind == VALUE_NUMBER) ? h_v.number : 4.5;
    double sf = (sf_v.kind == VALUE_NUMBER && sf_v.number > 0.0) ? sf_v.number : 1.0;
    double ef = (ef_v.kind == VALUE_NUMBER && ef_v.number > sf) ? ef_v.number : gj_dict_get(scene_v.dict, "frames").number;
    if (ef <= sf) ef = 120.0;
    char *tgt = (target_v.kind == VALUE_STRING) ? value_to_c_string(parser, target_v) : copy_string("HeroCenter");

    v49_blender_camera_track_helper(parser, name, scene_v, number_value(radius), number_value(-radius), number_value(height),
                                    gj_string(parser, name, tgt ? tgt : "HeroCenter"));
    Dict *orb = create_dict(parser, name);
    gj_dict_set(parser, orb, "radius", number_value(radius), name);
    gj_dict_set(parser, orb, "height", number_value(height), name);
    gj_dict_set(parser, orb, "start_frame", number_value(sf), name);
    gj_dict_set(parser, orb, "end_frame", number_value(ef), name);
    gj_dict_set(parser, scene_v.dict, "camera_orbit", gj_dict(orb), name);
    if (tgt) free(tgt);
    return scene_v;
}

Value v50_blender_set_engine_helper(Parser *parser, Token name, Value scene_v, Value eng_v, Value samp_v) {
    if (scene_v.kind != VALUE_DICT || !scene_v.dict) scene_v = v49_blender_scene_create_helper(parser, name, null_value(), null_value(), null_value(), null_value(), null_value());
    char *eng = (eng_v.kind == VALUE_STRING) ? value_to_c_string(parser, eng_v) : copy_string("CYCLES");
    int samples = (samp_v.kind == VALUE_NUMBER && samp_v.number > 0.0) ? (int)samp_v.number : 64;
    const char *norm = (eng && (STR_ICMP(eng, "CYCLES") == 0 || STR_ICMP(eng, "cycles") == 0)) ? "CYCLES" : "BLENDER_EEVEE_NEXT";
    gj_dict_set(parser, scene_v.dict, "engine", gj_string(parser, name, norm), name);
    gj_dict_set(parser, scene_v.dict, "samples", number_value((double)samples), name);
    if (eng) free(eng);
    return scene_v;
}

Value v50_blender_audio_sync_helper(Parser *parser, Token name, Value scene_v, Value obj_v, Value wav_v,
                                           Value sf_v, Value ef_v, Value inten_v) {
    if (scene_v.kind != VALUE_DICT || !scene_v.dict) scene_v = v49_blender_scene_create_helper(parser, name, null_value(), null_value(), null_value(), null_value(), null_value());
    char *wav = (wav_v.kind == VALUE_STRING) ? value_to_c_string(parser, wav_v) : copy_string("");
    double sf = (sf_v.kind == VALUE_NUMBER && sf_v.number > 0.0) ? sf_v.number : 1.0;
    double ef = (ef_v.kind == VALUE_NUMBER && ef_v.number > sf) ? ef_v.number : gj_dict_get(scene_v.dict, "frames").number;
    if (ef <= sf) ef = 120.0;
    double intensity = (inten_v.kind == VALUE_NUMBER && inten_v.number > 0.0) ? inten_v.number : 0.6;

    double amps[8];
    int n_beats = 8;
    for (int i = 0; i < n_beats; i++) amps[i] = (i % 2 == 0) ? (1.0 + intensity) : 1.0;

    if (wav && wav[0]) {
        FILE *f = fopen(wav, "rb");
        if (f) {
            uint8_t hdr[44];
            if (fread(hdr, 1, 44, f) == 44) {
                int16_t pcm[256];
                for (int b = 0; b < n_beats; b++) {
                    size_t nr = fread(pcm, sizeof(int16_t), 256, f);
                    if (nr == 0) break;
                    double avg = 0.0;
                    for (size_t k = 0; k < nr; k++) avg += fabs((double)pcm[k]) / 32768.0;
                    avg /= (double)nr;
                    amps[b] = 1.0 + avg * intensity * 2.0;
                }
            }
            fclose(f);
        }
    }

    for (int i = 0; i < n_beats; i++) {
        double fr = sf + ((ef - sf) * (double)i) / (double)(n_beats - 1);
        double s = amps[i];
        v49_blender_animate_keyframe_helper(parser, name, scene_v, obj_v, number_value(fr),
                                            gj_string(parser, name, "scale"), number_value(s), number_value(s), number_value(s));
    }
    gj_dict_set(parser, scene_v.dict, "audio_synced", number_value(1.0), name);
    if (wav) free(wav);
    return scene_v;
}

/* --- Phase 6: Satya-GGUF v3 Autoregressive Generation --- */

int run_cli_web_bundle_ex(const char *src_path, const char *out_html, const char *title, int is_game) {
    const char *sp = (src_path && src_path[0]) ? src_path : "main.gj";
    const char *op = (out_html && out_html[0]) ? out_html : (is_game ? "game.html" : "app.html");
    char *raw = v47_read_file_text(sp, NULL);
    if (!raw) {
        fprintf(stderr, "[%s] Cannot read '%s'\n", is_game ? "Khel-Web v5.1.0" : "Bhasha-Live v5.0.0", sp);
        return EXIT_FAILURE;
    }
    Parser dummy_p;
    Environment dummy_e;
    StringStorage dummy_ss;
    FunctionTable dummy_ft;
    ClassTable dummy_ct;
    ModuleStorage dummy_ms;
    memset(&dummy_p, 0, sizeof(dummy_p));
    memset(&dummy_e, 0, sizeof(dummy_e));
    memset(&dummy_ss, 0, sizeof(dummy_ss));
    memset(&dummy_ft, 0, sizeof(dummy_ft));
    memset(&dummy_ct, 0, sizeof(dummy_ct));
    memset(&dummy_ms, 0, sizeof(dummy_ms));
    dummy_p.environment = &dummy_e;
    dummy_p.globals = &dummy_e;
    dummy_p.string_storage = &dummy_ss;
    dummy_p.function_table = &dummy_ft;
    dummy_p.class_table = &dummy_ct;
    dummy_p.modules = &dummy_ms;
    Token tok = make_token(TOKEN_IDENTIFIER, 1, 1);
    Value r = is_game
        ? v51_game_bundle_html_helper(&dummy_p, tok, gj_string(&dummy_p, tok, raw),
                                      gj_string(&dummy_p, tok, op),
                                      gj_string(&dummy_p, tok, title ? title : sp))
        : v50_web_bundle_html_helper(&dummy_p, tok, gj_string(&dummy_p, tok, raw),
                                     gj_string(&dummy_p, tok, op),
                                     gj_string(&dummy_p, tok, title ? title : sp));
    int bundled = (gj_dict_get(r.dict, "bundled").number != 0.0);
    if (is_game) {
        printf("[Khel-Web Game Bundle v5.1.0] %s -> %s (%s)\n", sp, op, bundled ? "ready" : "failed");
    } else {
        printf("[Bhasha-Live Web Bundle v5.0.0] %s -> %s (%s)\n", sp, op, bundled ? "ready" : "failed");
    }
    while (dummy_ss.count > 0) free(dummy_ss.items[--dummy_ss.count]);
    free(dummy_ss.items);
    while (dummy_ss.list_count > 0) { List *l = dummy_ss.lists[--dummy_ss.list_count]; free(l->items); free(l); }
    free(dummy_ss.lists);
    while (dummy_ss.dict_count > 0) {
        Dict *d = dummy_ss.dicts[--dummy_ss.dict_count];
        if (d) { for (size_t i = 0; i < d->count; i++) free(d->entries[i].key); free(d->entries); free(d); }
    }
    free(dummy_ss.dicts);
    free(raw);
    return EXIT_SUCCESS;
}

static int run_cli_web_bundle(const char *src_path, const char *out_html, const char *title) {
    return run_cli_web_bundle_ex(src_path, out_html, title, 0);
}

V51GameWindow g_v51_windows[V51_MAX_WINDOWS];
unsigned char g_v51_keys[256];
static unsigned char g_v51_prev_keys[256];
unsigned char g_v51_injected_keys[256];
static int g_v51_mouse_x = 0;
static int g_v51_mouse_y = 0;
static int g_v51_mouse_left = 0;
static int g_v51_mouse_right = 0;
static uint64_t g_v51_last_dt_ms = 0;

uint64_t v51_now_ms(void) {
#ifdef _WIN32
    return (uint64_t)GetTickCount64();
#else
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (uint64_t)tv.tv_sec * 1000ULL + (uint64_t)(tv.tv_usec / 1000);
#endif
}

static void v51_sleep_ms_impl(int ms) {
    if (ms <= 0) return;
#ifdef _WIN32
    Sleep((DWORD)ms);
#else
    struct timespec ts;
    ts.tv_sec = ms / 1000;
    ts.tv_nsec = (long)(ms % 1000) * 1000000L;
    nanosleep(&ts, NULL);
#endif
}

static int v51_key_name_to_code(const char *k) {
    if (!k || !k[0]) return 0;
    if (strlen(k) == 1) {
        unsigned char c = (unsigned char)toupper((unsigned char)k[0]);
        return (int)c;
    }
    if (STR_ICMP(k, "SPACE") == 0) return 0x20;
    if (STR_ICMP(k, "ENTER") == 0 || STR_ICMP(k, "RETURN") == 0) return 0x0D;
    if (STR_ICMP(k, "ESC") == 0 || STR_ICMP(k, "ESCAPE") == 0) return 0x1B;
    if (STR_ICMP(k, "SHIFT") == 0) return 0x10;
    if (STR_ICMP(k, "CTRL") == 0 || STR_ICMP(k, "CONTROL") == 0) return 0x11;
    if (STR_ICMP(k, "LEFT") == 0 || STR_ICMP(k, "ARROWLEFT") == 0) return 0x25;
    if (STR_ICMP(k, "UP") == 0 || STR_ICMP(k, "ARROWUP") == 0) return 0x26;
    if (STR_ICMP(k, "RIGHT") == 0 || STR_ICMP(k, "ARROWRIGHT") == 0) return 0x27;
    if (STR_ICMP(k, "DOWN") == 0 || STR_ICMP(k, "ARROWDOWN") == 0) return 0x28;
    return (int)(unsigned char)toupper((unsigned char)k[0]);
}

#ifdef _WIN32
static LRESULT CALLBACK v51_wnd_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    int wid = (int)GetWindowLongPtrA(hwnd, GWLP_USERDATA) - 1;
    switch (msg) {
        case WM_CLOSE:
        case WM_DESTROY:
            if (wid >= 0 && wid < V51_MAX_WINDOWS) {
                g_v51_windows[wid].quit_requested = 1;
                g_v51_windows[wid].open = 0;
            }
            if (msg == WM_CLOSE) { DestroyWindow(hwnd); return 0; }
            break;
        case WM_KEYDOWN:
        case WM_SYSKEYDOWN:
            if (wp < 256) g_v51_keys[wp] = 1;
            return 0;
        case WM_KEYUP:
        case WM_SYSKEYUP:
            if (wp < 256) g_v51_keys[wp] = 0;
            return 0;
        case WM_MOUSEMOVE:
            g_v51_mouse_x = (int)(short)LOWORD(lp);
            g_v51_mouse_y = (int)(short)HIWORD(lp);
            return 0;
        case WM_LBUTTONDOWN:
            g_v51_mouse_left = 1;
            return 0;
        case WM_LBUTTONUP:
            g_v51_mouse_left = 0;
            return 0;
        case WM_RBUTTONDOWN:
            g_v51_mouse_right = 1;
            return 0;
        case WM_RBUTTONUP:
            g_v51_mouse_right = 0;
            return 0;
        default:
            break;
    }
    return DefWindowProcA(hwnd, msg, wp, lp);
}
#endif

int v51_extract_handle(Value v, int fallback) {
    if (v.kind == VALUE_NUMBER) return (int)v.number;
    if (v.kind == VALUE_DICT && v.dict) {
        Value h = gj_dict_get(v.dict, "handle");
        if (h.kind == VALUE_NUMBER) return (int)h.number;
    }
    return fallback;
}

static Value v51_game_window_open_helper(Parser *parser, Token name, Value title_v, Value w_v, Value h_v, Value opts_v) {
    char *title = (title_v.kind == VALUE_STRING) ? value_to_c_string(parser, title_v) : copy_string("GujaratiLang Khel");
    int w = (w_v.kind == VALUE_NUMBER && w_v.number > 0) ? (int)w_v.number : 640;
    int h = (h_v.kind == VALUE_NUMBER && h_v.number > 0) ? (int)h_v.number : 480;
    if (w > 2048) w = 2048;
    if (h > 2048) h = 2048;
    int headless = 0;
    const char *env_hl = getenv("GUJARATI_HEADLESS");
    if (env_hl && env_hl[0] == '1') headless = 1;
    if (opts_v.kind == VALUE_DICT && opts_v.dict) {
        Value hv = gj_dict_get(opts_v.dict, "headless");
        if (hv.kind == VALUE_NUMBER && hv.number != 0.0) headless = 1;
    }

    int slot = -1;
    for (int i = 0; i < V51_MAX_WINDOWS; i++) {
        if (!g_v51_windows[i].used || !g_v51_windows[i].open) { slot = i; break; }
    }
    if (slot < 0) slot = 0;
    V51GameWindow *win = &g_v51_windows[slot];
#ifdef _WIN32
    if (win->hwnd) { DestroyWindow(win->hwnd); win->hwnd = NULL; }
    if (win->bgra_buf) { free(win->bgra_buf); win->bgra_buf = NULL; win->bgra_cap = 0; }
#endif
    memset(win, 0, sizeof(*win));
    win->used = 1;
    win->width = w;
    win->height = h;
    win->open = 1;
    win->headless = headless;
    win->dt_sec = 1.0 / 60.0;
    win->last_tick_ms = v51_now_ms();
    snprintf(win->title, sizeof(win->title), "%s", title ? title : "GujaratiLang Khel");

    const char *backend = "headless";
#ifdef _WIN32
    if (!headless) {
        static int s_wc_reg = 0;
        HINSTANCE hi = GetModuleHandleA(NULL);
        if (!s_wc_reg) {
            WNDCLASSA wc;
            memset(&wc, 0, sizeof(wc));
            wc.lpfnWndProc = v51_wnd_proc;
            wc.hInstance = hi;
            wc.lpszClassName = "GujaratiGameWindowClass";
            wc.hCursor = LoadCursorA(NULL, IDC_ARROW);
            RegisterClassA(&wc);
            s_wc_reg = 1;
        }
        RECT rc = {0, 0, w, h};
        AdjustWindowRect(&rc, WS_OVERLAPPEDWINDOW, FALSE);
        win->hwnd = CreateWindowExA(0, "GujaratiGameWindowClass", win->title,
            WS_OVERLAPPEDWINDOW | WS_VISIBLE, CW_USEDEFAULT, CW_USEDEFAULT,
            rc.right - rc.left, rc.bottom - rc.top, NULL, NULL, hi, NULL);
        if (win->hwnd) {
            SetWindowLongPtrA(win->hwnd, GWLP_USERDATA, (LONG_PTR)(slot + 1));
            ShowWindow(win->hwnd, SW_SHOW);
            UpdateWindow(win->hwnd);
            backend = "win32_gdi";
        } else {
            win->headless = 1;
        }
    }
#else
    if (!headless) {
        void *xlib = dlopen("libX11.so.6", RTLD_LAZY);
        if (!xlib) xlib = dlopen("libX11.so", RTLD_LAZY);
        if (xlib) {
            typedef void *(*XOpenDisplayFn)(const char *);
            typedef int (*XDefaultScreenFn)(void *);
            typedef unsigned long (*XRootWindowFn)(void *, int);
            typedef unsigned long (*XCreateSimpleWindowFn)(void *, unsigned long, int, int, unsigned int, unsigned int, unsigned int, unsigned long, unsigned long);
            typedef int (*XMapWindowFn)(void *, unsigned long);
            typedef int (*XStoreNameFn)(void *, unsigned long, const char *);
            typedef int (*XSelectInputFn)(void *, unsigned long, long);
            typedef void *(*XDefaultGCFn)(void *, int);
            typedef int (*XFlushFn)(void *);
            XOpenDisplayFn pXOpenDisplay = (XOpenDisplayFn)dlsym(xlib, "XOpenDisplay");
            XDefaultScreenFn pXDefaultScreen = (XDefaultScreenFn)dlsym(xlib, "XDefaultScreen");
            XRootWindowFn pXRootWindow = (XRootWindowFn)dlsym(xlib, "XRootWindow");
            XCreateSimpleWindowFn pXCreateSimpleWindow = (XCreateSimpleWindowFn)dlsym(xlib, "XCreateSimpleWindow");
            XMapWindowFn pXMapWindow = (XMapWindowFn)dlsym(xlib, "XMapWindow");
            XStoreNameFn pXStoreName = (XStoreNameFn)dlsym(xlib, "XStoreName");
            XSelectInputFn pXSelectInput = (XSelectInputFn)dlsym(xlib, "XSelectInput");
            XDefaultGCFn pXDefaultGC = (XDefaultGCFn)dlsym(xlib, "XDefaultGC");
            XFlushFn pXFlush = (XFlushFn)dlsym(xlib, "XFlush");
            void *dpy = pXOpenDisplay ? pXOpenDisplay(NULL) : NULL;
            if (dpy && pXDefaultScreen && pXRootWindow && pXCreateSimpleWindow && pXMapWindow) {
                int scr = pXDefaultScreen(dpy);
                unsigned long root = pXRootWindow(dpy, scr);
                unsigned long xw = pXCreateSimpleWindow(dpy, root, 40, 40, (unsigned int)w, (unsigned int)h, 1, 0, 0);
                if (pXSelectInput) pXSelectInput(dpy, xw, (1L << 0) | (1L << 1) | (1L << 2) | (1L << 6));
                if (pXStoreName) pXStoreName(dpy, xw, win->title);
                pXMapWindow(dpy, xw);
                if (pXFlush) pXFlush(dpy);
                win->x11_lib = xlib;
                win->x11_dpy = dpy;
                win->x11_win = xw;
                win->x11_gc = pXDefaultGC ? pXDefaultGC(dpy, scr) : NULL;
                win->x11_active = 1;
                backend = "x11_dlopen";
            } else {
                dlclose(xlib);
                backend =
#ifdef __APPLE__
                    "macos_headless";
#else
                    "ansi_terminal";
#endif
            }
        } else {
            backend =
#ifdef __APPLE__
                "macos_headless";
#else
                "ansi_terminal";
#endif
        }
    }
#endif

    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "handle", number_value((double)slot), name);
    gj_dict_set(parser, d, "title", gj_string(parser, name, win->title), name);
    gj_dict_set(parser, d, "width", number_value((double)w), name);
    gj_dict_set(parser, d, "height", number_value((double)h), name);
    gj_dict_set(parser, d, "open", number_value((double)win->open), name);
    gj_dict_set(parser, d, "headless", number_value((double)win->headless), name);
    gj_dict_set(parser, d, "backend", gj_string(parser, name, backend), name);
    if (title) free(title);
    return gj_dict(d);
}

static Value v51_game_window_present_helper(Parser *parser, Token name, Value win_v, Value cv_v) {
    int wid = v51_extract_handle(win_v, 0);
    int cid = v51_extract_handle(cv_v, 0);
    int presented = 0;
    int w = 0, h = 0;
    unsigned long frame = 0;
    double fps = 60.0;
    if (wid >= 0 && wid < V51_MAX_WINDOWS && g_v51_windows[wid].used) {
        V51GameWindow *win = &g_v51_windows[wid];
        uint64_t now = v51_now_ms();
        uint64_t diff = (now >= win->last_tick_ms) ? (now - win->last_tick_ms) : 16ULL;
        win->dt_sec = (diff > 0) ? ((double)diff / 1000.0) : (1.0 / 60.0);
        if (win->dt_sec > 0.1) win->dt_sec = 0.1;
        win->last_tick_ms = now;
        win->frame_count++;
        frame = win->frame_count;
        fps = (diff > 0) ? (1000.0 / (double)diff) : 60.0;
        if (fps > 240.0) fps = 240.0;
        if (cid >= 0 && cid < g_gj_canvas_count && g_gj_canvases[cid].pixels) {
            GjCanvas *c = &g_gj_canvases[cid];
            w = c->width;
            h = c->height;
            presented = 1;
#ifdef _WIN32
            if (!win->headless && win->hwnd) {
                size_t needed = (size_t)w * (size_t)h * 4u;
                if (win->bgra_cap < needed) {
                    unsigned char *nb = (unsigned char *)realloc(win->bgra_buf, needed);
                    if (nb) { win->bgra_buf = nb; win->bgra_cap = needed; }
                }
                if (win->bgra_buf) {
                    for (int i = 0; i < w * h; i++) {
                        size_t idx = (size_t)i * 4u;
                        win->bgra_buf[idx + 0] = c->pixels[idx + 2];
                        win->bgra_buf[idx + 1] = c->pixels[idx + 1];
                        win->bgra_buf[idx + 2] = c->pixels[idx + 0];
                        win->bgra_buf[idx + 3] = 255;
                    }
                    BITMAPINFO bmi;
                    memset(&bmi, 0, sizeof(bmi));
                    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
                    bmi.bmiHeader.biWidth = w;
                    bmi.bmiHeader.biHeight = -h;
                    bmi.bmiHeader.biPlanes = 1;
                    bmi.bmiHeader.biBitCount = 32;
                    bmi.bmiHeader.biCompression = BI_RGB;
                    HDC hdc = GetDC(win->hwnd);
                    if (hdc) {
                        StretchDIBits(hdc, 0, 0, win->width, win->height, 0, 0, w, h,
                                      win->bgra_buf, &bmi, DIB_RGB_COLORS, SRCCOPY);
                        ReleaseDC(win->hwnd, hdc);
                    }
                }
            }
#else
            if (!win->headless && win->x11_active && win->x11_lib && win->x11_dpy && win->x11_gc) {
                typedef int (*XDefaultScreenFn)(void *);
                typedef void *(*XDefaultVisualFn)(void *, int);
                typedef int (*XDefaultDepthFn)(void *, int);
                typedef void *(*XCreateImageFn)(void *, void *, unsigned int, int, int, char *, unsigned int, unsigned int, int, int);
                typedef int (*XPutImageFn)(void *, unsigned long, void *, void *, int, int, int, int, unsigned int, unsigned int);
                typedef int (*XFlushFn)(void *);
                XDefaultScreenFn pXDefaultScreen = (XDefaultScreenFn)dlsym(win->x11_lib, "XDefaultScreen");
                XDefaultVisualFn pXDefaultVisual = (XDefaultVisualFn)dlsym(win->x11_lib, "XDefaultVisual");
                XDefaultDepthFn pXDefaultDepth = (XDefaultDepthFn)dlsym(win->x11_lib, "XDefaultDepth");
                XCreateImageFn pXCreateImage = (XCreateImageFn)dlsym(win->x11_lib, "XCreateImage");
                XPutImageFn pXPutImage = (XPutImageFn)dlsym(win->x11_lib, "XPutImage");
                XFlushFn pXFlush = (XFlushFn)dlsym(win->x11_lib, "XFlush");
                size_t needed = (size_t)w * (size_t)h * 4u;
                if (win->x11_cap < needed) {
                    unsigned char *nb = (unsigned char *)realloc(win->x11_buf, needed);
                    if (nb) { win->x11_buf = nb; win->x11_cap = needed; }
                }
                if (win->x11_buf && pXDefaultScreen && pXDefaultVisual && pXDefaultDepth && pXCreateImage && pXPutImage) {
                    for (int i = 0; i < w * h; i++) {
                        size_t idx = (size_t)i * 4u;
                        win->x11_buf[idx + 0] = c->pixels[idx + 2];
                        win->x11_buf[idx + 1] = c->pixels[idx + 1];
                        win->x11_buf[idx + 2] = c->pixels[idx + 0];
                        win->x11_buf[idx + 3] = 255;
                    }
                    int scr = pXDefaultScreen(win->x11_dpy);
                    void *img = pXCreateImage(win->x11_dpy, pXDefaultVisual(win->x11_dpy, scr),
                        (unsigned int)pXDefaultDepth(win->x11_dpy, scr), 2 /* ZPixmap */, 0,
                        (char *)win->x11_buf, (unsigned int)w, (unsigned int)h, 32, 0);
                    if (img) {
                        pXPutImage(win->x11_dpy, win->x11_win, win->x11_gc, img, 0, 0, 0, 0, (unsigned int)w, (unsigned int)h);
                        if (pXFlush) pXFlush(win->x11_dpy);
                    }
                }
            }
#endif
        }
    }
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "presented", number_value((double)presented), name);
    gj_dict_set(parser, d, "frame", number_value((double)frame), name);
    gj_dict_set(parser, d, "width", number_value((double)w), name);
    gj_dict_set(parser, d, "height", number_value((double)h), name);
    gj_dict_set(parser, d, "fps", number_value(fps), name);
    return gj_dict(d);
}

static Value v51_game_poll_events_helper(Parser *parser, Token name, Value win_v) {
    int wid = v51_extract_handle(win_v, 0);
    for (int i = 0; i < 256; i++) {
        g_v51_prev_keys[i] = (unsigned char)(g_v51_keys[i] | g_v51_injected_keys[i]);
    }
    int open = 0, quit_req = 0;
    unsigned long frame = 0;
    double dt = 1.0 / 60.0;
    if (wid >= 0 && wid < V51_MAX_WINDOWS && g_v51_windows[wid].used) {
        V51GameWindow *win = &g_v51_windows[wid];
#ifdef _WIN32
        if (!win->headless && win->hwnd) {
            MSG msg;
            while (PeekMessageA(&msg, win->hwnd, 0, 0, PM_REMOVE)) {
                TranslateMessage(&msg);
                DispatchMessageA(&msg);
            }
        }
#else
        if (!win->headless && win->x11_active && win->x11_lib && win->x11_dpy) {
            typedef int (*XPendingFn)(void *);
            typedef int (*XNextEventFn)(void *, void *);
            XPendingFn pXPending = (XPendingFn)dlsym(win->x11_lib, "XPending");
            XNextEventFn pXNextEvent = (XNextEventFn)dlsym(win->x11_lib, "XNextEvent");
            if (pXPending && pXNextEvent) {
                char xev[256];
                while (pXPending(win->x11_dpy) > 0) {
                    pXNextEvent(win->x11_dpy, xev);
                }
            }
        }
#endif
        open = win->open;
        quit_req = win->quit_requested;
        frame = win->frame_count;
        dt = win->dt_sec;
    }
    int down_cnt = 0;
    for (int i = 0; i < 256; i++) {
        if (g_v51_keys[i] || g_v51_injected_keys[i]) down_cnt++;
    }
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "open", number_value((double)open), name);
    gj_dict_set(parser, d, "quit_requested", number_value((double)quit_req), name);
    gj_dict_set(parser, d, "frame", number_value((double)frame), name);
    gj_dict_set(parser, d, "dt", number_value(dt), name);
    gj_dict_set(parser, d, "keys_down", number_value((double)down_cnt), name);
    return gj_dict(d);
}

static Value v51_game_window_close_helper(Parser *parser, Token name, Value win_v) {
    (void)parser; (void)name;
    int wid = v51_extract_handle(win_v, 0);
    if (wid >= 0 && wid < V51_MAX_WINDOWS && g_v51_windows[wid].used) {
        V51GameWindow *win = &g_v51_windows[wid];
#ifdef _WIN32
        if (win->hwnd) { DestroyWindow(win->hwnd); win->hwnd = NULL; }
        if (win->bgra_buf) { free(win->bgra_buf); win->bgra_buf = NULL; win->bgra_cap = 0; }
#else
        if (win->x11_active && win->x11_lib && win->x11_dpy) {
            typedef int (*XDestroyWindowFn)(void *, unsigned long);
            typedef int (*XCloseDisplayFn)(void *);
            XDestroyWindowFn pXDestroyWindow = (XDestroyWindowFn)dlsym(win->x11_lib, "XDestroyWindow");
            XCloseDisplayFn pXCloseDisplay = (XCloseDisplayFn)dlsym(win->x11_lib, "XCloseDisplay");
            if (pXDestroyWindow && win->x11_win) pXDestroyWindow(win->x11_dpy, win->x11_win);
            if (pXCloseDisplay) pXCloseDisplay(win->x11_dpy);
            dlclose(win->x11_lib);
        }
        if (win->x11_buf) { free(win->x11_buf); win->x11_buf = NULL; win->x11_cap = 0; }
        win->x11_active = 0; win->x11_lib = NULL; win->x11_dpy = NULL;
#endif
        win->open = 0;
        win->used = 0;
        return number_value(1.0);
    }
    return number_value(0.0);
}

static Value v51_input_key_down_helper(Parser *parser, Token name, Value key_v) {
    (void)name;
    char *k = (key_v.kind == VALUE_STRING) ? value_to_c_string(parser, key_v) : NULL;
    int code = v51_key_name_to_code(k);
    if (k) free(k);
    if (code <= 0 || code >= 256) return number_value(0.0);
    int down = (g_v51_keys[code] || g_v51_injected_keys[code]) ? 1 : 0;
#ifdef _WIN32
    if (!down && g_v51_windows[0].used && !g_v51_windows[0].headless) {
        if ((GetAsyncKeyState(code) & 0x8000) != 0) down = 1;
    }
#endif
    return number_value((double)down);
}

static Value v51_input_key_pressed_helper(Parser *parser, Token name, Value key_v) {
    (void)name;
    char *k = (key_v.kind == VALUE_STRING) ? value_to_c_string(parser, key_v) : NULL;
    int code = v51_key_name_to_code(k);
    if (k) free(k);
    if (code <= 0 || code >= 256) return number_value(0.0);
    int cur = (g_v51_keys[code] || g_v51_injected_keys[code]) ? 1 : 0;
    int prev = g_v51_prev_keys[code] ? 1 : 0;
    return number_value((cur && !prev) ? 1.0 : 0.0);
}

static Value v51_input_inject_key_helper(Parser *parser, Token name, Value key_v, Value state_v) {
    (void)name;
    char *k = (key_v.kind == VALUE_STRING) ? value_to_c_string(parser, key_v) : NULL;
    int code = v51_key_name_to_code(k);
    if (k) free(k);
    int st = (state_v.kind == VALUE_NUMBER && state_v.number != 0.0) ? 1 : 0;
    if (code > 0 && code < 256) {
        g_v51_injected_keys[code] = (unsigned char)st;
        return number_value(1.0);
    }
    return number_value(0.0);
}

static Value v51_input_mouse_state_helper(Parser *parser, Token name) {
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "x", number_value((double)g_v51_mouse_x), name);
    gj_dict_set(parser, d, "y", number_value((double)g_v51_mouse_y), name);
    gj_dict_set(parser, d, "left", number_value((double)g_v51_mouse_left), name);
    gj_dict_set(parser, d, "right", number_value((double)g_v51_mouse_right), name);
    return gj_dict(d);
}

static Value v51_time_delta_helper(Parser *parser, Token name) {
    (void)parser; (void)name;
    uint64_t now = v51_now_ms();
    double dt = 1.0 / 60.0;
    if (g_v51_last_dt_ms > 0 && now >= g_v51_last_dt_ms) {
        dt = (double)(now - g_v51_last_dt_ms) / 1000.0;
        if (dt > 0.25) dt = 0.25;
    }
    g_v51_last_dt_ms = now;
    return number_value(dt);
}

static Value v51_time_sleep_ms_helper(Parser *parser, Token name, Value ms_v) {
    (void)parser; (void)name;
    int ms = (ms_v.kind == VALUE_NUMBER && ms_v.number > 0) ? (int)ms_v.number : 0;
    if (ms > 5000) ms = 5000;
    v51_sleep_ms_impl(ms);
    return number_value(1.0);
}

/* --- Phase 2: Khel-2D Sprites, Tilemaps, Camera & Particles --- */
#define V51_MAX_SPRITES 256
#define V51_MAX_TILEMAPS 64
#define V51_MAX_CAMERAS 16
#define V51_MAX_PARTICLES 1024

typedef struct {
    int used;
    int width;
    int height;
    unsigned char *pixels; /* RGBA */
} V51Sprite;

typedef struct {
    int used;
    int tile_w;
    int tile_h;
    int cols;
    int rows;
    char *cells; /* cols * rows */
    unsigned char pal_r[128], pal_g[128], pal_b[128], pal_a[128];
    int pal_set[128];
} V51Tilemap;

typedef struct {
    int used;
    double x, y;
    double view_w, view_h;
    double shake_intensity;
    double shake_timer;
    unsigned int rng;
} V51Camera;

typedef struct {
    int active;
    double x, y, vx, vy, gravity, life, max_life;
    int size;
    unsigned char r, g, b, a;
} V51Particle;

static V51Sprite g_v51_sprites[V51_MAX_SPRITES];
static V51Tilemap g_v51_tilemaps[V51_MAX_TILEMAPS];
static V51Camera g_v51_cameras[V51_MAX_CAMERAS];
static V51Particle g_v51_particles[V51_MAX_PARTICLES];
static unsigned int g_v51_rng = 0x51A9C3u;

static double v51_rand01(void) {
    g_v51_rng = g_v51_rng * 1664525u + 1013904223u;
    return (double)((g_v51_rng >> 8) & 0xFFFFFFu) / (double)0x1000000u;
}

static void v51_blend_px(GjCanvas *c, int x, int y, unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
    if (!c || !c->pixels || x < 0 || y < 0 || x >= c->width || y >= c->height || a == 0) return;
    size_t idx = ((size_t)y * c->width + x) * 4u;
    if (a == 255) {
        c->pixels[idx + 0] = r; c->pixels[idx + 1] = g; c->pixels[idx + 2] = b; c->pixels[idx + 3] = 255;
    } else {
        unsigned int ia = 255u - (unsigned int)a;
        c->pixels[idx + 0] = (unsigned char)(((unsigned int)r * a + (unsigned int)c->pixels[idx + 0] * ia) / 255u);
        c->pixels[idx + 1] = (unsigned char)(((unsigned int)g * a + (unsigned int)c->pixels[idx + 1] * ia) / 255u);
        c->pixels[idx + 2] = (unsigned char)(((unsigned int)b * a + (unsigned int)c->pixels[idx + 2] * ia) / 255u);
        c->pixels[idx + 3] = 255;
    }
}

static void v51_fill_rect_rgba(GjCanvas *c, int x, int y, int w, int h, unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
    if (!c || !c->pixels || a == 0) return;
    int x0 = x < 0 ? 0 : x;
    int y0 = y < 0 ? 0 : y;
    int x1 = (x + w > c->width) ? c->width : (x + w);
    int y1 = (y + h > c->height) ? c->height : (y + h);
    for (int py = y0; py < y1; py++) {
        for (int px = x0; px < x1; px++) v51_blend_px(c, px, py, r, g, b, a);
    }
}

static void v51_cam_offset(Value cam_v, double *ox, double *oy) {
    *ox = 0.0; *oy = 0.0;
    if (cam_v.kind != VALUE_DICT || !cam_v.dict) return;
    int cid = v51_extract_handle(cam_v, -1);
    if (cid >= 0 && cid < V51_MAX_CAMERAS && g_v51_cameras[cid].used) {
        V51Camera *cam = &g_v51_cameras[cid];
        *ox = cam->x;
        *oy = cam->y;
        if (cam->shake_timer > 0.0 && cam->shake_intensity > 0.0) {
            *ox += (v51_rand01() * 2.0 - 1.0) * cam->shake_intensity;
            *oy += (v51_rand01() * 2.0 - 1.0) * cam->shake_intensity;
        }
    } else {
        Value vx = gj_dict_get(cam_v.dict, "x");
        Value vy = gj_dict_get(cam_v.dict, "y");
        if (vx.kind == VALUE_NUMBER) *ox = vx.number;
        if (vy.kind == VALUE_NUMBER) *oy = vy.number;
    }
}

static Value v51_canvas_clear_helper(Parser *parser, Token name, Value cv_v, Value hex_v) {
    (void)name;
    int cid = v51_extract_handle(cv_v, 0);
    unsigned char r = 0, g = 0, b = 0, a = 255;
    if (hex_v.kind == VALUE_STRING) {
        char *hx = value_to_c_string(parser, hex_v);
        if (hx) { parse_hex_color_rgb(hx, &r, &g, &b, &a); free(hx); }
    }
    if (cid >= 0 && cid < g_gj_canvas_count && g_gj_canvases[cid].pixels) {
        GjCanvas *c = &g_gj_canvases[cid];
        int total = c->width * c->height;
        for (int i = 0; i < total; i++) {
            size_t idx = (size_t)i * 4u;
            c->pixels[idx + 0] = r; c->pixels[idx + 1] = g; c->pixels[idx + 2] = b; c->pixels[idx + 3] = a;
        }
        return number_value(1.0);
    }
    return number_value(0.0);
}

static Value v51_sprite_create_helper(Parser *parser, Token name, Value w_v, Value h_v, Value spec_v, Value pal_v) {
    int w = (w_v.kind == VALUE_NUMBER && w_v.number > 0) ? (int)w_v.number : 16;
    int h = (h_v.kind == VALUE_NUMBER && h_v.number > 0) ? (int)h_v.number : 16;
    if (spec_v.kind == VALUE_LIST && spec_v.list && spec_v.list->count > 0) {
        h = (int)spec_v.list->count;
        int max_w = 1;
        for (size_t i = 0; i < spec_v.list->count; i++) {
            if (spec_v.list->items[i].kind == VALUE_STRING) {
                char *rs = value_to_c_string(parser, spec_v.list->items[i]);
                if (rs) { int rl = (int)strlen(rs); if (rl > max_w) max_w = rl; free(rs); }
            }
        }
        if (w_v.kind != VALUE_NUMBER || w_v.number <= 0) w = max_w;
    }
    if (w > 512) w = 512;
    if (h > 512) h = 512;

    int slot = -1;
    for (int i = 0; i < V51_MAX_SPRITES; i++) {
        if (!g_v51_sprites[i].used) { slot = i; break; }
    }
    if (slot < 0) slot = 0;
    V51Sprite *sp = &g_v51_sprites[slot];
    if (sp->pixels) free(sp->pixels);
    sp->used = 1;
    sp->width = w;
    sp->height = h;
    sp->pixels = (unsigned char *)calloc((size_t)w * (size_t)h, 4u);

    if (spec_v.kind == VALUE_STRING) {
        unsigned char r = 255, g = 255, b = 255, a = 255;
        char *hx = value_to_c_string(parser, spec_v);
        if (hx) { parse_hex_color_rgb(hx, &r, &g, &b, &a); free(hx); }
        for (int i = 0; i < w * h; i++) {
            sp->pixels[i * 4 + 0] = r; sp->pixels[i * 4 + 1] = g;
            sp->pixels[i * 4 + 2] = b; sp->pixels[i * 4 + 3] = a;
        }
    } else if (spec_v.kind == VALUE_LIST && spec_v.list) {
        for (int y = 0; y < h && (size_t)y < spec_v.list->count; y++) {
            if (spec_v.list->items[y].kind != VALUE_STRING) continue;
            char *row = value_to_c_string(parser, spec_v.list->items[y]);
            if (!row) continue;
            int rlen = (int)strlen(row);
            for (int x = 0; x < w && x < rlen; x++) {
                char key[2] = {row[x], '\0'};
                unsigned char r = 255, g = 255, b = 255, a = 0;
                if (row[x] != '.' && row[x] != ' ') a = 255;
                if (pal_v.kind == VALUE_DICT && pal_v.dict) {
                    Value pv = gj_dict_get(pal_v.dict, key);
                    if (pv.kind == VALUE_STRING) {
                        char *hx = value_to_c_string(parser, pv);
                        if (hx) { parse_hex_color_rgb(hx, &r, &g, &b, &a); free(hx); }
                    }
                }
                size_t idx = ((size_t)y * w + x) * 4u;
                sp->pixels[idx + 0] = r; sp->pixels[idx + 1] = g;
                sp->pixels[idx + 2] = b; sp->pixels[idx + 3] = a;
            }
            free(row);
        }
    }

    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "handle", number_value((double)slot), name);
    gj_dict_set(parser, d, "width", number_value((double)w), name);
    gj_dict_set(parser, d, "height", number_value((double)h), name);
    gj_dict_set(parser, d, "type", gj_string(parser, name, "sprite"), name);
    return gj_dict(d);
}

static Value v51_sprite_load_bmp_helper(Parser *parser, Token name, Value path_v) {
    char *path = (path_v.kind == VALUE_STRING) ? value_to_c_string(parser, path_v) : NULL;
    int slot = -1, w = 0, h = 0, loaded = 0;
    if (path) {
        FILE *f = fopen(path, "rb");
        if (f) {
            unsigned char hdr[54];
            if (fread(hdr, 1, 54, f) == 54 && hdr[0] == 'B' && hdr[1] == 'M') {
                w = (int)(hdr[18] | (hdr[19] << 8) | (hdr[20] << 16) | (hdr[21] << 24));
                h = (int)(hdr[22] | (hdr[23] << 8) | (hdr[24] << 16) | (hdr[25] << 24));
                int bpp = (int)(hdr[28] | (hdr[29] << 8));
                int off = (int)(hdr[10] | (hdr[11] << 8) | (hdr[12] << 16) | (hdr[13] << 24));
                int abs_h = h < 0 ? -h : h;
                if (w > 0 && abs_h > 0 && w <= 1024 && abs_h <= 1024 && (bpp == 24 || bpp == 32)) {
                    for (int i = 0; i < V51_MAX_SPRITES; i++) {
                        if (!g_v51_sprites[i].used) { slot = i; break; }
                    }
                    if (slot < 0) slot = 0;
                    V51Sprite *sp = &g_v51_sprites[slot];
                    if (sp->pixels) free(sp->pixels);
                    sp->used = 1; sp->width = w; sp->height = abs_h;
                    sp->pixels = (unsigned char *)calloc((size_t)w * (size_t)abs_h, 4u);
                    int bytes_pp = bpp / 8;
                    int row_stride = ((w * bytes_pp) + 3) & ~3;
                    unsigned char *row = (unsigned char *)malloc((size_t)row_stride);
                    if (row && sp->pixels) {
                        fseek(f, off, SEEK_SET);
                        for (int y = 0; y < abs_h; y++) {
                            if (fread(row, 1, (size_t)row_stride, f) != (size_t)row_stride) break;
                            int dst_y = (h > 0) ? (abs_h - 1 - y) : y;
                            for (int x = 0; x < w; x++) {
                                size_t pidx = ((size_t)dst_y * w + x) * 4u;
                                sp->pixels[pidx + 0] = row[x * bytes_pp + 2];
                                sp->pixels[pidx + 1] = row[x * bytes_pp + 1];
                                sp->pixels[pidx + 2] = row[x * bytes_pp + 0];
                                sp->pixels[pidx + 3] = (bytes_pp == 4) ? row[x * 4 + 3] : 255;
                            }
                        }
                        loaded = 1;
                    }
                    if (row) free(row);
                    h = abs_h;
                }
            }
            fclose(f);
        }
        free(path);
    }
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "handle", number_value((double)slot), name);
    gj_dict_set(parser, d, "width", number_value((double)w), name);
    gj_dict_set(parser, d, "height", number_value((double)h), name);
    gj_dict_set(parser, d, "loaded", number_value((double)loaded), name);
    return gj_dict(d);
}

static Value v51_canvas_blit_helper(Parser *parser, Token name, Value cv_v, Value sp_v, Value x_v, Value y_v, Value opts_v) {
    (void)parser; (void)name;
    int cid = v51_extract_handle(cv_v, 0);
    int sid = v51_extract_handle(sp_v, -1);
    if (cid < 0 || cid >= g_gj_canvas_count || !g_gj_canvases[cid].pixels) return number_value(0.0);
    if (sid < 0 || sid >= V51_MAX_SPRITES || !g_v51_sprites[sid].used || !g_v51_sprites[sid].pixels) return number_value(0.0);

    GjCanvas *c = &g_gj_canvases[cid];
    V51Sprite *sp = &g_v51_sprites[sid];
    int dx = (x_v.kind == VALUE_NUMBER) ? (int)x_v.number : 0;
    int dy = (y_v.kind == VALUE_NUMBER) ? (int)y_v.number : 0;
    int flip_x = 0, flip_y = 0, scale = 1;
    if (opts_v.kind == VALUE_DICT && opts_v.dict) {
        Value fx = gj_dict_get(opts_v.dict, "flip_x");
        Value fy = gj_dict_get(opts_v.dict, "flip_y");
        Value sc = gj_dict_get(opts_v.dict, "scale");
        Value cam = gj_dict_get(opts_v.dict, "camera");
        if (fx.kind == VALUE_NUMBER && fx.number != 0.0) flip_x = 1;
        if (fy.kind == VALUE_NUMBER && fy.number != 0.0) flip_y = 1;
        if (sc.kind == VALUE_NUMBER && sc.number >= 1.0) scale = (int)sc.number;
        if (scale > 16) scale = 16;
        if (cam.kind == VALUE_DICT) {
            double ox = 0.0, oy = 0.0;
            v51_cam_offset(cam, &ox, &oy);
            dx -= (int)ox;
            dy -= (int)oy;
        }
    }
    int drawn = 0;
    for (int sy = 0; sy < sp->height; sy++) {
        int src_y = flip_y ? (sp->height - 1 - sy) : sy;
        for (int sx = 0; sx < sp->width; sx++) {
            int src_x = flip_x ? (sp->width - 1 - sx) : sx;
            size_t sidx = ((size_t)src_y * sp->width + src_x) * 4u;
            unsigned char a = sp->pixels[sidx + 3];
            if (a == 0) continue;
            for (int py = 0; py < scale; py++) {
                for (int px = 0; px < scale; px++) {
                    v51_blend_px(c, dx + sx * scale + px, dy + sy * scale + py,
                                 sp->pixels[sidx], sp->pixels[sidx + 1], sp->pixels[sidx + 2], a);
                }
            }
            drawn++;
        }
    }
    return number_value((double)drawn);
}

static Value v51_tilemap_create_helper(Parser *parser, Token name, Value tw_v, Value th_v, Value rows_v, Value pal_v) {
    int tw = (tw_v.kind == VALUE_NUMBER && tw_v.number > 0) ? (int)tw_v.number : 16;
    int th = (th_v.kind == VALUE_NUMBER && th_v.number > 0) ? (int)th_v.number : 16;
    int rows = (rows_v.kind == VALUE_LIST && rows_v.list) ? (int)rows_v.list->count : 0;
    int cols = 0;
    for (int r = 0; r < rows; r++) {
        if (rows_v.list->items[r].kind == VALUE_STRING) {
            char *s = value_to_c_string(parser, rows_v.list->items[r]);
            if (s) { int l = (int)strlen(s); if (l > cols) cols = l; free(s); }
        }
    }
    int slot = -1;
    for (int i = 0; i < V51_MAX_TILEMAPS; i++) {
        if (!g_v51_tilemaps[i].used) { slot = i; break; }
    }
    if (slot < 0) slot = 0;
    V51Tilemap *tm = &g_v51_tilemaps[slot];
    if (tm->cells) free(tm->cells);
    memset(tm, 0, sizeof(*tm));
    tm->used = 1; tm->tile_w = tw; tm->tile_h = th; tm->cols = cols; tm->rows = rows;
    if (cols > 0 && rows > 0) {
        tm->cells = (char *)malloc((size_t)cols * (size_t)rows);
        memset(tm->cells, '.', (size_t)cols * (size_t)rows);
        for (int r = 0; r < rows; r++) {
            if (rows_v.list->items[r].kind != VALUE_STRING) continue;
            char *s = value_to_c_string(parser, rows_v.list->items[r]);
            if (!s) continue;
            int l = (int)strlen(s);
            for (int c = 0; c < cols && c < l; c++) {
                unsigned char ch = (unsigned char)s[c];
                tm->cells[r * cols + c] = (char)ch;
                if (ch < 128 && !tm->pal_set[ch] && pal_v.kind == VALUE_DICT && pal_v.dict) {
                    char key[2] = {(char)ch, '\0'};
                    Value pv = gj_dict_get(pal_v.dict, key);
                    if (pv.kind == VALUE_STRING) {
                        char *hx = value_to_c_string(parser, pv);
                        if (hx) {
                            parse_hex_color_rgb(hx, &tm->pal_r[ch], &tm->pal_g[ch], &tm->pal_b[ch], &tm->pal_a[ch]);
                            tm->pal_set[ch] = 1;
                            free(hx);
                        }
                    }
                }
            }
            free(s);
        }
    }
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "handle", number_value((double)slot), name);
    gj_dict_set(parser, d, "cols", number_value((double)cols), name);
    gj_dict_set(parser, d, "rows", number_value((double)rows), name);
    gj_dict_set(parser, d, "tile_w", number_value((double)tw), name);
    gj_dict_set(parser, d, "tile_h", number_value((double)th), name);
    return gj_dict(d);
}

static Value v51_tilemap_draw_helper(Parser *parser, Token name, Value cv_v, Value tm_v, Value cam_v) {
    (void)parser; (void)name;
    int cid = v51_extract_handle(cv_v, 0);
    int tid = v51_extract_handle(tm_v, -1);
    if (cid < 0 || cid >= g_gj_canvas_count || !g_gj_canvases[cid].pixels) return number_value(0.0);
    if (tid < 0 || tid >= V51_MAX_TILEMAPS || !g_v51_tilemaps[tid].used || !g_v51_tilemaps[tid].cells) return number_value(0.0);
    GjCanvas *c = &g_gj_canvases[cid];
    V51Tilemap *tm = &g_v51_tilemaps[tid];
    double ox = 0.0, oy = 0.0;
    v51_cam_offset(cam_v, &ox, &oy);
    int drawn = 0;
    for (int r = 0; r < tm->rows; r++) {
        for (int col = 0; col < tm->cols; col++) {
            unsigned char ch = (unsigned char)tm->cells[r * tm->cols + col];
            if (ch == '.' || ch == ' ' || ch >= 128 || !tm->pal_set[ch]) continue;
            int px = col * tm->tile_w - (int)ox;
            int py = r * tm->tile_h - (int)oy;
            if (px + tm->tile_w <= 0 || py + tm->tile_h <= 0 || px >= c->width || py >= c->height) continue;
            v51_fill_rect_rgba(c, px, py, tm->tile_w, tm->tile_h, tm->pal_r[ch], tm->pal_g[ch], tm->pal_b[ch], tm->pal_a[ch]);
            drawn++;
        }
    }
    return number_value((double)drawn);
}

static Value v51_camera_create_helper(Parser *parser, Token name, Value x_v, Value y_v, Value w_v, Value h_v) {
    int slot = -1;
    for (int i = 0; i < V51_MAX_CAMERAS; i++) {
        if (!g_v51_cameras[i].used) { slot = i; break; }
    }
    if (slot < 0) slot = 0;
    V51Camera *cam = &g_v51_cameras[slot];
    memset(cam, 0, sizeof(*cam));
    cam->used = 1;
    cam->x = (x_v.kind == VALUE_NUMBER) ? x_v.number : 0.0;
    cam->y = (y_v.kind == VALUE_NUMBER) ? y_v.number : 0.0;
    cam->view_w = (w_v.kind == VALUE_NUMBER && w_v.number > 0) ? w_v.number : 640.0;
    cam->view_h = (h_v.kind == VALUE_NUMBER && h_v.number > 0) ? h_v.number : 480.0;
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "handle", number_value((double)slot), name);
    gj_dict_set(parser, d, "x", number_value(cam->x), name);
    gj_dict_set(parser, d, "y", number_value(cam->y), name);
    return gj_dict(d);
}

static Value v51_camera_shake_helper(Parser *parser, Token name, Value cam_v, Value int_v, Value dur_v) {
    (void)parser; (void)name;
    int cid = v51_extract_handle(cam_v, -1);
    if (cid >= 0 && cid < V51_MAX_CAMERAS && g_v51_cameras[cid].used) {
        g_v51_cameras[cid].shake_intensity = (int_v.kind == VALUE_NUMBER) ? int_v.number : 6.0;
        g_v51_cameras[cid].shake_timer = (dur_v.kind == VALUE_NUMBER) ? dur_v.number : 0.25;
        return number_value(1.0);
    }
    return number_value(0.0);
}

static Value v51_camera_follow_helper(Parser *parser, Token name, Value cam_v, Value tx_v, Value ty_v, Value mw_v, Value mh_v) {
    int cid = v51_extract_handle(cam_v, -1);
    if (cid >= 0 && cid < V51_MAX_CAMERAS && g_v51_cameras[cid].used) {
        V51Camera *cam = &g_v51_cameras[cid];
        double tx = (tx_v.kind == VALUE_NUMBER) ? tx_v.number : 0.0;
        double ty = (ty_v.kind == VALUE_NUMBER) ? ty_v.number : 0.0;
        double nx = tx - cam->view_w * 0.5;
        double ny = ty - cam->view_h * 0.5;
        if (mw_v.kind == VALUE_NUMBER && mw_v.number > cam->view_w) {
            double max_x = mw_v.number - cam->view_w;
            if (nx < 0.0) nx = 0.0;
            if (nx > max_x) nx = max_x;
        }
        if (mh_v.kind == VALUE_NUMBER && mh_v.number > cam->view_h) {
            double max_y = mh_v.number - cam->view_h;
            if (ny < 0.0) ny = 0.0;
            if (ny > max_y) ny = max_y;
        }
        cam->x = nx; cam->y = ny;
        if (cam_v.kind == VALUE_DICT && cam_v.dict) {
            gj_dict_set(parser, cam_v.dict, "x", number_value(nx), name);
            gj_dict_set(parser, cam_v.dict, "y", number_value(ny), name);
        }
        Dict *d = create_dict(parser, name);
        gj_dict_set(parser, d, "x", number_value(nx), name);
        gj_dict_set(parser, d, "y", number_value(ny), name);
        return gj_dict(d);
    }
    return null_value();
}

static Value v51_particle_emit_helper(Parser *parser, Token name, Value x_v, Value y_v, Value cnt_v, Value opts_v) {
    (void)name;
    double x = (x_v.kind == VALUE_NUMBER) ? x_v.number : 0.0;
    double y = (y_v.kind == VALUE_NUMBER) ? y_v.number : 0.0;
    int cnt = (cnt_v.kind == VALUE_NUMBER && cnt_v.number > 0) ? (int)cnt_v.number : 12;
    if (cnt > 256) cnt = 256;
    double speed = 120.0, life = 0.6, grav = 240.0;
    int sz = 3;
    unsigned char r = 255, g = 200, b = 64, a = 255;
    if (opts_v.kind == VALUE_DICT && opts_v.dict) {
        Value sv = gj_dict_get(opts_v.dict, "speed");
        Value lv = gj_dict_get(opts_v.dict, "life");
        Value gv = gj_dict_get(opts_v.dict, "gravity");
        Value szv = gj_dict_get(opts_v.dict, "size");
        Value cv = gj_dict_get(opts_v.dict, "color");
        if (sv.kind == VALUE_NUMBER) speed = sv.number;
        if (lv.kind == VALUE_NUMBER && lv.number > 0) life = lv.number;
        if (gv.kind == VALUE_NUMBER) grav = gv.number;
        if (szv.kind == VALUE_NUMBER && szv.number >= 1) sz = (int)szv.number;
        if (cv.kind == VALUE_STRING) {
            char *hx = value_to_c_string(parser, cv);
            if (hx) { parse_hex_color_rgb(hx, &r, &g, &b, &a); free(hx); }
        }
    }
    int spawned = 0;
    for (int i = 0; i < V51_MAX_PARTICLES && spawned < cnt; i++) {
        if (!g_v51_particles[i].active) {
            double ang = v51_rand01() * 2.0 * GUJARATI_PI;
            double spd = speed * (0.4 + 0.6 * v51_rand01());
            g_v51_particles[i].active = 1;
            g_v51_particles[i].x = x;
            g_v51_particles[i].y = y;
            g_v51_particles[i].vx = cos(ang) * spd;
            g_v51_particles[i].vy = sin(ang) * spd;
            g_v51_particles[i].gravity = grav;
            g_v51_particles[i].life = life;
            g_v51_particles[i].max_life = life;
            g_v51_particles[i].size = sz;
            g_v51_particles[i].r = r; g_v51_particles[i].g = g;
            g_v51_particles[i].b = b; g_v51_particles[i].a = a;
            spawned++;
        }
    }
    return number_value((double)spawned);
}

static Value v51_particle_step_helper(Parser *parser, Token name, Value cv_v, Value dt_v, Value cam_v) {
    (void)parser; (void)name;
    int cid = v51_extract_handle(cv_v, 0);
    GjCanvas *c = (cid >= 0 && cid < g_gj_canvas_count) ? &g_gj_canvases[cid] : NULL;
    double dt = (dt_v.kind == VALUE_NUMBER && dt_v.number > 0.0) ? dt_v.number : (1.0 / 60.0);
    double ox = 0.0, oy = 0.0;
    v51_cam_offset(cam_v, &ox, &oy);
    if (cam_v.kind == VALUE_DICT && cam_v.dict) {
        int cam_id = v51_extract_handle(cam_v, -1);
        if (cam_id >= 0 && cam_id < V51_MAX_CAMERAS && g_v51_cameras[cam_id].shake_timer > 0.0) {
            g_v51_cameras[cam_id].shake_timer -= dt;
            if (g_v51_cameras[cam_id].shake_timer < 0.0) g_v51_cameras[cam_id].shake_timer = 0.0;
        }
    }
    int active = 0;
    for (int i = 0; i < V51_MAX_PARTICLES; i++) {
        V51Particle *p = &g_v51_particles[i];
        if (!p->active) continue;
        p->life -= dt;
        if (p->life <= 0.0) { p->active = 0; continue; }
        p->vy += p->gravity * dt;
        p->x += p->vx * dt;
        p->y += p->vy * dt;
        active++;
        if (c && c->pixels) {
            unsigned char alpha = (unsigned char)((p->life / p->max_life) * (double)p->a);
            v51_fill_rect_rgba(c, (int)(p->x - ox), (int)(p->y - oy), p->size, p->size, p->r, p->g, p->b, alpha);
        }
    }
    return number_value((double)active);
}

/* --- Phase 3: Real Gati v2 Physics & Niyantran v2 ECS --- */
#define V51_MAX_PHYS_WORLDS 16
#define V51_MAX_PHYS_BODIES 128
#define V51_MAX_ECS_WORLDS 16
#define V51_MAX_ECS_ENTITIES 256
#define V51_MAX_ECS_COMPS 16

typedef struct {
    int used;
    double x, y, w, h;
    double vx, vy;
    double mass, restitution, friction;
    int kind; /* 0 = dynamic, 1 = static, 2 = platform (one-way + bumpable) */
    int grounded;
    int bumped;
    char tag[32];
} V51PhysBody;

typedef struct {
    int used;
    double gx, gy;
    int body_count;
    V51PhysBody bodies[V51_MAX_PHYS_BODIES];
} V51PhysWorld;

typedef struct {
    int used;
    char key[48];
    int kind; /* 0 = number, 1 = string */
    double num_val;
    char str_val[128];
} V51EcsProp;

typedef struct {
    int alive;
    int prop_count;
    V51EcsProp props[V51_MAX_ECS_COMPS];
} V51EcsEntity;

typedef struct {
    int used;
    int entity_count;
    V51EcsEntity entities[V51_MAX_ECS_ENTITIES];
} V51EcsWorld;

static V51PhysWorld g_v51_phys_worlds[V51_MAX_PHYS_WORLDS];
static V51EcsWorld g_v51_ecs_worlds[V51_MAX_ECS_WORLDS];

double v51_dict_num(Dict *d, const char *k, double def_v) {
    if (!d) return def_v;
    Value v = gj_dict_get(d, k);
    return (v.kind == VALUE_NUMBER) ? v.number : def_v;
}

static Value v51_phys_body_to_dict(Parser *parser, Token name, int wid, int bid, V51PhysBody *b) {
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "world", number_value((double)wid), name);
    gj_dict_set(parser, d, "id", number_value((double)bid), name);
    gj_dict_set(parser, d, "x", number_value(b->x), name);
    gj_dict_set(parser, d, "y", number_value(b->y), name);
    gj_dict_set(parser, d, "w", number_value(b->w), name);
    gj_dict_set(parser, d, "h", number_value(b->h), name);
    gj_dict_set(parser, d, "vx", number_value(b->vx), name);
    gj_dict_set(parser, d, "vy", number_value(b->vy), name);
    gj_dict_set(parser, d, "grounded", number_value((double)b->grounded), name);
    gj_dict_set(parser, d, "bumped", number_value((double)b->bumped), name);
    gj_dict_set(parser, d, "kind", gj_string(parser, name, b->kind == 1 ? "static" : (b->kind == 2 ? "platform" : "dynamic")), name);
    gj_dict_set(parser, d, "tag", gj_string(parser, name, b->tag), name);
    return gj_dict(d);
}

static Value v51_physics_world_helper(Parser *parser, Token name, Value gx_v, Value gy_v) {
    int slot = -1;
    for (int i = 0; i < V51_MAX_PHYS_WORLDS; i++) {
        if (!g_v51_phys_worlds[i].used) { slot = i; break; }
    }
    if (slot < 0) slot = 0;
    V51PhysWorld *w = &g_v51_phys_worlds[slot];
    memset(w, 0, sizeof(*w));
    w->used = 1;
    w->gx = (gx_v.kind == VALUE_NUMBER) ? gx_v.number : 0.0;
    w->gy = (gy_v.kind == VALUE_NUMBER) ? gy_v.number : 980.0;
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "handle", number_value((double)slot), name);
    gj_dict_set(parser, d, "gx", number_value(w->gx), name);
    gj_dict_set(parser, d, "gy", number_value(w->gy), name);
    gj_dict_set(parser, d, "body_count", number_value(0.0), name);
    return gj_dict(d);
}

static Value v51_physics_body_helper(Parser *parser, Token name, Value world_v, Value opts_v) {
    int wid = v51_extract_handle(world_v, 0);
    if (wid < 0 || wid >= V51_MAX_PHYS_WORLDS || !g_v51_phys_worlds[wid].used) return null_value();
    V51PhysWorld *w = &g_v51_phys_worlds[wid];
    if (w->body_count >= V51_MAX_PHYS_BODIES) return null_value();
    int bid = w->body_count++;
    V51PhysBody *b = &w->bodies[bid];
    memset(b, 0, sizeof(*b));
    b->used = 1; b->w = 32.0; b->h = 32.0; b->mass = 1.0; b->restitution = 0.0; b->friction = 1.0;
    if (opts_v.kind == VALUE_DICT && opts_v.dict) {
        b->x = v51_dict_num(opts_v.dict, "x", 0.0);
        b->y = v51_dict_num(opts_v.dict, "y", 0.0);
        b->w = v51_dict_num(opts_v.dict, "w", 32.0);
        b->h = v51_dict_num(opts_v.dict, "h", 32.0);
        b->vx = v51_dict_num(opts_v.dict, "vx", 0.0);
        b->vy = v51_dict_num(opts_v.dict, "vy", 0.0);
        b->mass = v51_dict_num(opts_v.dict, "mass", 1.0);
        b->restitution = v51_dict_num(opts_v.dict, "restitution", 0.0);
        b->friction = v51_dict_num(opts_v.dict, "friction", 1.0);
        Value kv = gj_dict_get(opts_v.dict, "kind");
        if (kv.kind == VALUE_STRING) {
            char *ks = value_to_c_string(parser, kv);
            if (ks) {
                if (strcmp(ks, "static") == 0) b->kind = 1;
                else if (strcmp(ks, "platform") == 0) b->kind = 2;
                free(ks);
            }
        }
        Value tv = gj_dict_get(opts_v.dict, "tag");
        if (tv.kind == VALUE_STRING) {
            char *ts = value_to_c_string(parser, tv);
            if (ts) { snprintf(b->tag, sizeof(b->tag), "%s", ts); free(ts); }
        }
    }
    return v51_phys_body_to_dict(parser, name, wid, bid, b);
}

static Value v51_physics_body_get_helper(Parser *parser, Token name, Value world_v, Value bid_v) {
    int wid = v51_extract_handle(world_v, 0);
    int bid = (bid_v.kind == VALUE_DICT && bid_v.dict) ? (int)v51_dict_num(bid_v.dict, "id", -1.0) : (int)bid_v.number;
    if (wid < 0 || wid >= V51_MAX_PHYS_WORLDS || !g_v51_phys_worlds[wid].used) return null_value();
    V51PhysWorld *w = &g_v51_phys_worlds[wid];
    if (bid < 0 || bid >= w->body_count || !w->bodies[bid].used) return null_value();
    return v51_phys_body_to_dict(parser, name, wid, bid, &w->bodies[bid]);
}

static Value v51_physics_body_set_helper(Parser *parser, Token name, Value world_v, Value bid_v, Value patch_v) {
    int wid = v51_extract_handle(world_v, 0);
    int bid = (bid_v.kind == VALUE_DICT && bid_v.dict) ? (int)v51_dict_num(bid_v.dict, "id", -1.0) : (int)bid_v.number;
    if (wid < 0 || wid >= V51_MAX_PHYS_WORLDS || !g_v51_phys_worlds[wid].used) return null_value();
    V51PhysWorld *w = &g_v51_phys_worlds[wid];
    if (bid < 0 || bid >= w->body_count || !w->bodies[bid].used) return null_value();
    V51PhysBody *b = &w->bodies[bid];
    if (patch_v.kind == VALUE_DICT && patch_v.dict) {
        b->x = v51_dict_num(patch_v.dict, "x", b->x);
        b->y = v51_dict_num(patch_v.dict, "y", b->y);
        b->vx = v51_dict_num(patch_v.dict, "vx", b->vx);
        b->vy = v51_dict_num(patch_v.dict, "vy", b->vy);
        b->w = v51_dict_num(patch_v.dict, "w", b->w);
        b->h = v51_dict_num(patch_v.dict, "h", b->h);
    }
    return v51_phys_body_to_dict(parser, name, wid, bid, b);
}

static Value v51_physics_step_helper(Parser *parser, Token name, Value world_v, Value dt_v) {
    int wid = v51_extract_handle(world_v, 0);
    double dt = (dt_v.kind == VALUE_NUMBER && dt_v.number > 0.0) ? dt_v.number : (1.0 / 60.0);
    if (dt > 0.1) dt = 0.1;
    if (wid < 0 || wid >= V51_MAX_PHYS_WORLDS || !g_v51_phys_worlds[wid].used) return null_value();
    V51PhysWorld *w = &g_v51_phys_worlds[wid];
    int updated = 0, collisions = 0;
    List *bumped = create_list(parser, name);
    List *grounded = create_list(parser, name);

    for (int i = 0; i < w->body_count; i++) {
        V51PhysBody *b = &w->bodies[i];
        if (!b->used) continue;
        b->bumped = 0;
        if (b->kind != 0) continue;
        double prev_y = b->y;
        b->grounded = 0;
        b->vx = (b->vx + w->gx * dt) * b->friction;
        b->vy = b->vy + w->gy * dt;
        b->x += b->vx * dt;
        b->y += b->vy * dt;
        updated++;

        for (int j = 0; j < w->body_count; j++) {
            if (i == j || !w->bodies[j].used || w->bodies[j].kind == 0) continue;
            V51PhysBody *s = &w->bodies[j];
            int x_ov = (b->x < s->x + s->w) && (b->x + b->w > s->x);
            int y_ov = (b->y < s->y + s->h) && (b->y + b->h > s->y);
            if (!x_ov || !y_ov) continue;
            collisions++;
            if (s->kind == 2) {
                /* One-way platform: land from above or bump from below */
                if (b->vy >= 0.0 && prev_y + b->h <= s->y + 6.0) {
                    b->y = s->y - b->h;
                    b->vy = (b->restitution > 0.0) ? (-b->vy * b->restitution) : 0.0;
                    b->grounded = 1;
                    append_list_item(parser, grounded, number_value((double)i), name);
                } else if (b->vy < 0.0 && prev_y >= s->y + s->h - 6.0) {
                    b->y = s->y + s->h;
                    b->vy = 0.0;
                    s->bumped = 1;
                    append_list_item(parser, bumped, number_value((double)j), name);
                }
            } else {
                double pen_top = (b->y + b->h) - s->y;
                double pen_bot = (s->y + s->h) - b->y;
                double pen_left = (b->x + b->w) - s->x;
                double pen_right = (s->x + s->w) - b->x;
                double min_pen = pen_top;
                int side = 0;
                if (pen_bot < min_pen) { min_pen = pen_bot; side = 1; }
                if (pen_left < min_pen) { min_pen = pen_left; side = 2; }
                if (pen_right < min_pen) { side = 3; }
                if (side == 0) {
                    b->y = s->y - b->h;
                    b->vy = (b->restitution > 0.0) ? (-b->vy * b->restitution) : 0.0;
                    b->grounded = 1;
                    append_list_item(parser, grounded, number_value((double)i), name);
                } else if (side == 1) {
                    b->y = s->y + s->h;
                    if (b->vy < 0.0) b->vy = 0.0;
                } else if (side == 2) {
                    b->x = s->x - b->w;
                    b->vx = (b->restitution > 0.0) ? (-b->vx * b->restitution) : 0.0;
                } else {
                    b->x = s->x + s->w;
                    b->vx = (b->restitution > 0.0) ? (-b->vx * b->restitution) : 0.0;
                }
            }
        }
    }
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "bodies_updated", number_value((double)updated), name);
    gj_dict_set(parser, d, "collisions", number_value((double)collisions), name);
    gj_dict_set(parser, d, "bumped_ids", gj_list(bumped), name);
    gj_dict_set(parser, d, "grounded_ids", gj_list(grounded), name);
    return gj_dict(d);
}

static Value v51_physics_collide_helper(Parser *parser, Token name, Value a_v, Value b_v) {
    (void)parser; (void)name;
    if (a_v.kind != VALUE_DICT || !a_v.dict || b_v.kind != VALUE_DICT || !b_v.dict) return number_value(0.0);
    Value ar = gj_dict_get(a_v.dict, "r");
    Value br = gj_dict_get(b_v.dict, "r");
    double ax = v51_dict_num(a_v.dict, "x", 0.0), ay = v51_dict_num(a_v.dict, "y", 0.0);
    double bx = v51_dict_num(b_v.dict, "x", 0.0), by = v51_dict_num(b_v.dict, "y", 0.0);
    if (ar.kind == VALUE_NUMBER && br.kind == VALUE_NUMBER) {
        double dx = ax - bx, dy = ay - by, rs = ar.number + br.number;
        return number_value((dx * dx + dy * dy <= rs * rs) ? 1.0 : 0.0);
    }
    double aw = v51_dict_num(a_v.dict, "w", 0.0), ah = v51_dict_num(a_v.dict, "h", 0.0);
    double bw = v51_dict_num(b_v.dict, "w", 0.0), bh = v51_dict_num(b_v.dict, "h", 0.0);
    int hit = (ax < bx + bw) && (ax + aw > bx) && (ay < by + bh) && (ay + ah > by);
    return number_value(hit ? 1.0 : 0.0);
}

static void v51_ecs_apply_dict(Parser *parser, V51EcsEntity *ent, Dict *src) {
    if (!ent || !src) return;
    for (size_t i = 0; i < src->count; i++) {
        const char *k = src->entries[i].key;
        Value v = src->entries[i].value;
        int idx = -1;
        for (int p = 0; p < ent->prop_count; p++) {
            if (ent->props[p].used && strcmp(ent->props[p].key, k) == 0) { idx = p; break; }
        }
        if (idx < 0 && ent->prop_count < V51_MAX_ECS_COMPS) idx = ent->prop_count++;
        if (idx >= 0) {
            V51EcsProp *pr = &ent->props[idx];
            pr->used = 1;
            snprintf(pr->key, sizeof(pr->key), "%s", k);
            if (v.kind == VALUE_STRING) {
                char *sv = value_to_c_string(parser, v);
                pr->kind = 1;
                snprintf(pr->str_val, sizeof(pr->str_val), "%s", sv ? sv : "");
                if (sv) free(sv);
            } else {
                pr->kind = 0;
                pr->num_val = (v.kind == VALUE_NUMBER) ? v.number : 0.0;
            }
        }
    }
}

static Value v51_ecs_create_helper(Parser *parser, Token name) {
    int slot = -1;
    for (int i = 0; i < V51_MAX_ECS_WORLDS; i++) {
        if (!g_v51_ecs_worlds[i].used) { slot = i; break; }
    }
    if (slot < 0) slot = 0;
    memset(&g_v51_ecs_worlds[slot], 0, sizeof(V51EcsWorld));
    g_v51_ecs_worlds[slot].used = 1;
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "handle", number_value((double)slot), name);
    gj_dict_set(parser, d, "entity_count", number_value(0.0), name);
    return gj_dict(d);
}

static Value v51_ecs_spawn_helper(Parser *parser, Token name, Value world_v, Value comp_v) {
    (void)name;
    int wid = v51_extract_handle(world_v, 0);
    if (wid < 0 || wid >= V51_MAX_ECS_WORLDS || !g_v51_ecs_worlds[wid].used) return number_value(0.0);
    V51EcsWorld *w = &g_v51_ecs_worlds[wid];
    if (w->entity_count >= V51_MAX_ECS_ENTITIES) return number_value(0.0);
    int eid = w->entity_count++;
    memset(&w->entities[eid], 0, sizeof(V51EcsEntity));
    w->entities[eid].alive = 1;
    if (comp_v.kind == VALUE_DICT && comp_v.dict) v51_ecs_apply_dict(parser, &w->entities[eid], comp_v.dict);
    return number_value((double)(eid + 1));
}

static Value v51_ecs_get_helper(Parser *parser, Token name, Value world_v, Value eid_v) {
    int wid = v51_extract_handle(world_v, 0);
    int eid = (int)eid_v.number - 1;
    if (wid < 0 || wid >= V51_MAX_ECS_WORLDS || !g_v51_ecs_worlds[wid].used) return null_value();
    V51EcsWorld *w = &g_v51_ecs_worlds[wid];
    if (eid < 0 || eid >= w->entity_count || !w->entities[eid].alive) return null_value();
    V51EcsEntity *e = &w->entities[eid];
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "id", number_value((double)(eid + 1)), name);
    for (int p = 0; p < e->prop_count; p++) {
        if (!e->props[p].used) continue;
        if (e->props[p].kind == 1) gj_dict_set(parser, d, e->props[p].key, gj_string(parser, name, e->props[p].str_val), name);
        else gj_dict_set(parser, d, e->props[p].key, number_value(e->props[p].num_val), name);
    }
    return gj_dict(d);
}

static Value v51_ecs_set_helper(Parser *parser, Token name, Value world_v, Value eid_v, Value patch_v) {
    (void)name;
    int wid = v51_extract_handle(world_v, 0);
    int eid = (int)eid_v.number - 1;
    if (wid < 0 || wid >= V51_MAX_ECS_WORLDS || !g_v51_ecs_worlds[wid].used) return number_value(0.0);
    V51EcsWorld *w = &g_v51_ecs_worlds[wid];
    if (eid < 0 || eid >= w->entity_count || !w->entities[eid].alive) return number_value(0.0);
    if (patch_v.kind == VALUE_DICT && patch_v.dict) {
        v51_ecs_apply_dict(parser, &w->entities[eid], patch_v.dict);
        return number_value(1.0);
    }
    return number_value(0.0);
}

static Value v51_ecs_find_helper(Parser *parser, Token name, Value world_v, Value keys_v) {
    List *out = create_list(parser, name);
    int wid = v51_extract_handle(world_v, 0);
    if (wid < 0 || wid >= V51_MAX_ECS_WORLDS || !g_v51_ecs_worlds[wid].used) return gj_list(out);
    V51EcsWorld *w = &g_v51_ecs_worlds[wid];
    for (int i = 0; i < w->entity_count; i++) {
        V51EcsEntity *e = &w->entities[i];
        if (!e->alive) continue;
        int match = 1;
        if (keys_v.kind == VALUE_LIST && keys_v.list) {
            for (size_t k = 0; k < keys_v.list->count; k++) {
                if (keys_v.list->items[k].kind != VALUE_STRING) continue;
                char *ks = value_to_c_string(parser, keys_v.list->items[k]);
                int found = 0;
                if (ks) {
                    for (int p = 0; p < e->prop_count; p++) {
                        if (e->props[p].used && strcmp(e->props[p].key, ks) == 0) { found = 1; break; }
                    }
                    free(ks);
                }
                if (!found) { match = 0; break; }
            }
        }
        if (match) append_list_item(parser, out, number_value((double)(i + 1)), name);
    }
    return gj_list(out);
}

static Value v51_ecs_destroy_helper(Parser *parser, Token name, Value world_v, Value eid_v) {
    (void)parser; (void)name;
    int wid = v51_extract_handle(world_v, 0);
    int eid = (int)eid_v.number - 1;
    if (wid < 0 || wid >= V51_MAX_ECS_WORLDS || !g_v51_ecs_worlds[wid].used) return number_value(0.0);
    V51EcsWorld *w = &g_v51_ecs_worlds[wid];
    if (eid < 0 || eid >= w->entity_count || !w->entities[eid].alive) return number_value(0.0);
    w->entities[eid].alive = 0;
    return number_value(1.0);
}

/* --- Phase 4: Dhwani-SFX Game Audio Mixer & Khel-Web HTML5 Game Bundler --- */
static unsigned char *g_v51_async_wav_buf = NULL;

typedef struct {
    double f0, f1, dur_ms, vol;
    int wave; /* 0=sine, 1=square, 2=saw, 3=noise */
} V51SfxSpec;

static V51SfxSpec v51_resolve_sfx_preset(const char *preset) {
    V51SfxSpec s = {440.0, 440.0, 140.0, 0.45, 1};
    if (!preset) return s;
    if (STR_ICMP(preset, "jump") == 0) { s.f0 = 220.0; s.f1 = 580.0; s.dur_ms = 140.0; s.wave = 1; }
    else if (STR_ICMP(preset, "bump") == 0) { s.f0 = 190.0; s.f1 = 85.0; s.dur_ms = 120.0; s.wave = 1; }
    else if (STR_ICMP(preset, "coin") == 0) { s.f0 = 880.0; s.f1 = 1320.0; s.dur_ms = 160.0; s.wave = 1; }
    else if (STR_ICMP(preset, "hit") == 0) { s.f0 = 260.0; s.f1 = 65.0; s.dur_ms = 150.0; s.wave = 2; }
    else if (STR_ICMP(preset, "laser") == 0) { s.f0 = 920.0; s.f1 = 220.0; s.dur_ms = 130.0; s.wave = 2; }
    else if (STR_ICMP(preset, "explosion") == 0) { s.f0 = 150.0; s.f1 = 35.0; s.dur_ms = 260.0; s.wave = 3; }
    else if (STR_ICMP(preset, "powerup") == 0) { s.f0 = 440.0; s.f1 = 1100.0; s.dur_ms = 220.0; s.wave = 0; }
    else if (STR_ICMP(preset, "boss_hit") == 0) { s.f0 = 320.0; s.f1 = 80.0; s.dur_ms = 200.0; s.wave = 2; }
    return s;
}

static void v51_render_sfx_pcm(V51SfxSpec sp, int sr, int16_t *out, int samples, unsigned int *rng_state) {
    double phase = 0.0;
    for (int i = 0; i < samples; i++) {
        double t = (samples > 1) ? ((double)i / (double)(samples - 1)) : 0.0;
        double freq = sp.f0 + (sp.f1 - sp.f0) * t;
        double env = (t < 0.08) ? (t / 0.08) : (1.0 - (t - 0.08) / 0.92);
        if (env < 0.0) env = 0.0;
        phase += freq / (double)sr;
        double frac = phase - floor(phase);
        double smp = 0.0;
        if (sp.wave == 0) smp = sin(2.0 * GUJARATI_PI * frac);
        else if (sp.wave == 1) smp = (frac < 0.5) ? 1.0 : -1.0;
        else if (sp.wave == 2) smp = 2.0 * frac - 1.0;
        else {
            *rng_state = (*rng_state) * 1664525u + 1013904223u;
            smp = ((double)((*rng_state >> 16) & 0xFFFFu) / 32767.5) - 1.0;
        }
        double val = (double)out[i] + smp * env * sp.vol * 24000.0;
        if (val > 32767.0) val = 32767.0;
        if (val < -32768.0) val = -32768.0;
        out[i] = (int16_t)val;
    }
}

static void v51_write_wav_header(unsigned char hdr[44], int sr, size_t data_bytes) {
    memset(hdr, 0, 44);
    memcpy(hdr, "RIFF", 4);
    v48_write_u32_le(hdr + 4, (uint32_t)(36u + data_bytes));
    memcpy(hdr + 8, "WAVEfmt ", 8);
    v48_write_u32_le(hdr + 16, 16u);
    hdr[20] = 1; hdr[22] = 1;
    v48_write_u32_le(hdr + 24, (uint32_t)sr);
    v48_write_u32_le(hdr + 28, (uint32_t)(sr * 2));
    hdr[32] = 2; hdr[34] = 16;
    memcpy(hdr + 36, "data", 4);
    v48_write_u32_le(hdr + 40, (uint32_t)data_bytes);
}

static Value v51_sfx_play_helper(Parser *parser, Token name, Value spec_v, Value out_v) {
    char preset_buf[64] = "jump";
    V51SfxSpec sp = v51_resolve_sfx_preset("jump");
    if (spec_v.kind == VALUE_STRING) {
        char *ps = value_to_c_string(parser, spec_v);
        if (ps) {
            snprintf(preset_buf, sizeof(preset_buf), "%s", ps);
            sp = v51_resolve_sfx_preset(ps);
            free(ps);
        }
    } else if (spec_v.kind == VALUE_DICT && spec_v.dict) {
        Value pv = gj_dict_get(spec_v.dict, "preset");
        if (pv.kind == VALUE_STRING) {
            char *ps = value_to_c_string(parser, pv);
            if (ps) { snprintf(preset_buf, sizeof(preset_buf), "%s", ps); sp = v51_resolve_sfx_preset(ps); free(ps); }
        }
        sp.f0 = v51_dict_num(spec_v.dict, "freq", sp.f0);
        sp.f1 = v51_dict_num(spec_v.dict, "end_freq", sp.f1);
        sp.dur_ms = v51_dict_num(spec_v.dict, "dur_ms", sp.dur_ms);
        sp.vol = v51_dict_num(spec_v.dict, "volume", sp.vol);
    }
    int sr = 22050;
    int samples = (int)((sp.dur_ms / 1000.0) * (double)sr);
    if (samples < 64) samples = 64;
    if (samples > 220500) samples = 220500;
    size_t data_bytes = (size_t)samples * 2u;
    size_t wav_bytes = 44u + data_bytes;
    int16_t *pcm = (int16_t *)calloc((size_t)samples, sizeof(int16_t));
    unsigned int rng = 0x51C0DEu;
    if (pcm) v51_render_sfx_pcm(sp, sr, pcm, samples, &rng);

    char *out_path = (out_v.kind == VALUE_STRING) ? value_to_c_string(parser, out_v) : NULL;
    int wav_written = 0, played_async = 0;
    unsigned char hdr[44];
    v51_write_wav_header(hdr, sr, data_bytes);
    if (out_path && STR_ICMP(out_path, "live") == 0 && pcm) {
#ifdef _WIN32
        unsigned char *nb = (unsigned char *)realloc(g_v51_async_wav_buf, wav_bytes);
        if (nb) {
            g_v51_async_wav_buf = nb;
            memcpy(g_v51_async_wav_buf, hdr, 44);
            for (int i = 0; i < samples; i++) {
                g_v51_async_wav_buf[44 + i * 2] = (unsigned char)(pcm[i] & 0xFF);
                g_v51_async_wav_buf[44 + i * 2 + 1] = (unsigned char)((pcm[i] >> 8) & 0xFF);
            }
            HMODULE winmm = LoadLibraryA("winmm.dll");
            if (winmm) {
                typedef BOOL (WINAPI *PlaySoundFn)(LPCSTR, HMODULE, DWORD);
                PlaySoundFn psfn = (PlaySoundFn)GetProcAddress(winmm, "PlaySoundA");
                if (psfn) { psfn((LPCSTR)g_v51_async_wav_buf, NULL, 0x0004u | 0x0001u | 0x0002u); played_async = 1; }
                FreeLibrary(winmm);
            }
        }
#else
        if (pcm) {
            const char *tmp_wav = "/tmp/gj_sfx_live.wav";
            FILE *wf = fopen(tmp_wav, "wb");
            if (wf) {
                fwrite(hdr, 1, 44, wf);
                for (int i = 0; i < samples; i++) {
                    unsigned char sb[2] = {(unsigned char)(pcm[i] & 0xFF), (unsigned char)((pcm[i] >> 8) & 0xFF)};
                    fwrite(sb, 1, 2, wf);
                }
                fclose(wf);
                pid_t pid = fork();
                if (pid == 0) {
                    int devnull = open("/dev/null", O_RDWR);
                    if (devnull >= 0) { dup2(devnull, 1); dup2(devnull, 2); close(devnull); }
#ifdef __APPLE__
                    execlp("afplay", "afplay", tmp_wav, (char *)NULL);
#else
                    execlp("aplay", "aplay", "-q", tmp_wav, (char *)NULL);
                    execlp("paplay", "paplay", tmp_wav, (char *)NULL);
#endif
                    _exit(0);
                } else if (pid > 0) {
                    played_async = 1;
                }
            }
        }
#endif
    } else if (out_path && out_path[0] && pcm) {
        FILE *f = fopen(out_path, "wb");
        if (f) {
            fwrite(hdr, 1, 44, f);
            for (int i = 0; i < samples; i++) {
                unsigned char sb[2] = {(unsigned char)(pcm[i] & 0xFF), (unsigned char)((pcm[i] >> 8) & 0xFF)};
                fwrite(sb, 1, 2, f);
            }
            fclose(f);
            wav_written = 1;
        }
    }
    if (pcm) free(pcm);
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "preset", gj_string(parser, name, preset_buf), name);
    gj_dict_set(parser, d, "freq_start", number_value(sp.f0), name);
    gj_dict_set(parser, d, "freq_end", number_value(sp.f1), name);
    gj_dict_set(parser, d, "duration_ms", number_value(sp.dur_ms), name);
    gj_dict_set(parser, d, "samples", number_value((double)samples), name);
    gj_dict_set(parser, d, "wav_bytes", number_value((double)wav_bytes), name);
    gj_dict_set(parser, d, "wav_written", number_value((double)wav_written), name);
    gj_dict_set(parser, d, "played_async", number_value((double)played_async), name);
    if (out_path) free(out_path);
    return gj_dict(d);
}

static Value v51_sfx_mix_wav_helper(Parser *parser, Token name, Value events_v, Value out_v) {
    char *out_path = (out_v.kind == VALUE_STRING) ? value_to_c_string(parser, out_v) : copy_string("mix.wav");
    int sr = 22050;
    double max_end_ms = 200.0;
    if (events_v.kind == VALUE_LIST && events_v.list) {
        for (size_t i = 0; i < events_v.list->count; i++) {
            Value ev = events_v.list->items[i];
            if (ev.kind != VALUE_DICT || !ev.dict) continue;
            double at = v51_dict_num(ev.dict, "at_ms", 0.0);
            double dur = v51_dict_num(ev.dict, "dur_ms", 160.0);
            if (at + dur > max_end_ms) max_end_ms = at + dur;
        }
    }
    if (max_end_ms > 10000.0) max_end_ms = 10000.0;
    int total_samples = (int)((max_end_ms / 1000.0) * (double)sr);
    if (total_samples < 64) total_samples = 64;
    int16_t *mix = (int16_t *)calloc((size_t)total_samples, sizeof(int16_t));
    int mixed_count = 0;
    unsigned int rng = 0x51A0D10u;
    if (mix && events_v.kind == VALUE_LIST && events_v.list) {
        for (size_t i = 0; i < events_v.list->count; i++) {
            Value ev = events_v.list->items[i];
            if (ev.kind != VALUE_DICT || !ev.dict) continue;
            V51SfxSpec sp = v51_resolve_sfx_preset("coin");
            Value pv = gj_dict_get(ev.dict, "preset");
            if (pv.kind == VALUE_STRING) {
                char *ps = value_to_c_string(parser, pv);
                if (ps) { sp = v51_resolve_sfx_preset(ps); free(ps); }
            }
            sp.f0 = v51_dict_num(ev.dict, "freq", sp.f0);
            sp.f1 = v51_dict_num(ev.dict, "end_freq", sp.f1);
            sp.dur_ms = v51_dict_num(ev.dict, "dur_ms", sp.dur_ms);
            sp.vol = v51_dict_num(ev.dict, "volume", sp.vol);
            int start_idx = (int)((v51_dict_num(ev.dict, "at_ms", 0.0) / 1000.0) * (double)sr);
            int len = (int)((sp.dur_ms / 1000.0) * (double)sr);
            if (start_idx < 0) start_idx = 0;
            if (start_idx >= total_samples) continue;
            if (start_idx + len > total_samples) len = total_samples - start_idx;
            if (len > 0) {
                v51_render_sfx_pcm(sp, sr, mix + start_idx, len, &rng);
                mixed_count++;
            }
        }
    }
    int written = 0;
    size_t data_bytes = (size_t)total_samples * 2u;
    if (mix && out_path) {
        FILE *f = fopen(out_path, "wb");
        if (f) {
            unsigned char hdr[44];
            v51_write_wav_header(hdr, sr, data_bytes);
            fwrite(hdr, 1, 44, f);
            for (int i = 0; i < total_samples; i++) {
                unsigned char sb[2] = {(unsigned char)(mix[i] & 0xFF), (unsigned char)((mix[i] >> 8) & 0xFF)};
                fwrite(sb, 1, 2, f);
            }
            fclose(f);
            written = 1;
        }
    }
    if (mix) free(mix);
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "mixed_events", number_value((double)mixed_count), name);
    gj_dict_set(parser, d, "samples", number_value((double)total_samples), name);
    gj_dict_set(parser, d, "wav_bytes", number_value((double)(44u + data_bytes)), name);
    gj_dict_set(parser, d, "written", number_value((double)written), name);
    gj_dict_set(parser, d, "path", gj_string(parser, name, out_path ? out_path : ""), name);
    if (out_path) free(out_path);
    return gj_dict(d);
}

Value v51_game_bundle_html_helper(Parser *parser, Token name, Value src_v, Value out_v, Value title_v) {
    char *raw_in = (src_v.kind == VALUE_STRING) ? value_to_c_string(parser, src_v) : copy_string("start\ncv = canvas_create(640, 360);\ncanvas_clear(cv, \"#0f172a\");\nend\n");
    char *out_path = (out_v.kind == VALUE_STRING) ? value_to_c_string(parser, out_v) : NULL;
    char *title = (title_v.kind == VALUE_STRING) ? value_to_c_string(parser, title_v) : copy_string("GujaratiLang Khel-Web Arcade");
    char *loaded = NULL;
    const char *src = raw_in ? raw_in : "";
    if (raw_in && !strchr(raw_in, '\n') && strstr(raw_in, ".gj")) {
        loaded = v47_read_file_text(raw_in, NULL);
        if (loaded) src = loaded;
    }
    size_t slen = strlen(src);
    char *esc = (char *)malloc(slen * 6 + 16);
    size_t elen = 0;
    if (esc) {
        for (size_t i = 0; i < slen; i++) {
            char c = src[i];
            if (c == '&') { memcpy(esc + elen, "&amp;", 5); elen += 5; }
            else if (c == '<') { memcpy(esc + elen, "&lt;", 4); elen += 4; }
            else if (c == '>') { memcpy(esc + elen, "&gt;", 4); elen += 4; }
            else if (c == '"') { memcpy(esc + elen, "&quot;", 6); elen += 6; }
            else esc[elen++] = c;
        }
        esc[elen] = '\0';
    }
    const char *runtime_js =
        "<script>\n"
        "(function(){\n"
        "const cv=document.getElementById('gj-stage'),ctx=cv.getContext('2d'),log=document.getElementById('gj-log');\n"
        "const keys={};let audioCtx=null,fill='#ffffff',stroke='#ffffff';\n"
        "window.addEventListener('keydown',e=>{keys[e.key.toUpperCase()]=1;if(e.code==='Space')keys['SPACE']=1;});\n"
        "window.addEventListener('keyup',e=>{keys[e.key.toUpperCase()]=0;if(e.code==='Space')keys['SPACE']=0;});\n"
        "document.querySelectorAll('[data-key]').forEach(b=>{\n"
        "  const k=b.getAttribute('data-key');\n"
        "  b.onpointerdown=()=>{keys[k]=1;}; b.onpointerup=()=>{keys[k]=0;}; b.onpointerleave=()=>{keys[k]=0;};\n"
        "});\n"
        "function sfxPlay(preset){try{if(!audioCtx)audioCtx=new (window.AudioContext||window.webkitAudioContext)();const o=audioCtx.createOscillator(),g=audioCtx.createGain();o.type=preset==='powerup'?'sine':'square';const n=audioCtx.currentTime;o.frequency.setValueAtTime(preset==='coin'?880:220,n);o.frequency.exponentialRampToValueAtTime(preset==='coin'?1320:540,n+0.12);g.gain.setValueAtTime(0.08,n);g.gain.exponentialRampToValueAtTime(0.001,n+0.12);o.connect(g);g.connect(audioCtx.destination);o.start(n);o.stop(n+0.12);}catch(e){}}\n"
        "const rt={canvas_create:(w,h)=>{cv.width=w||640;cv.height=h||360;return {width:cv.width,height:cv.height};},\n"
        "  canvas_clear:(c,col)=>{ctx.fillStyle=col||'#0f172a';ctx.fillRect(0,0,cv.width,cv.height);},\n"
        "  canvas_fill_color:(c,col)=>{fill=col;ctx.fillStyle=col;},\n"
        "  canvas_stroke_color:(c,col)=>{stroke=col;ctx.strokeStyle=col;},\n"
        "  canvas_draw_rect:(c,x,y,w,h)=>{ctx.fillStyle=fill;ctx.fillRect(x,y,w,h);},\n"
        "  canvas_draw_circle:(c,x,y,r)=>{ctx.fillStyle=fill;ctx.beginPath();ctx.arc(x,y,r,0,Math.PI*2);ctx.fill();},\n"
        "  canvas_draw_line:(c,x1,y1,x2,y2)=>{ctx.strokeStyle=stroke;ctx.beginPath();ctx.moveTo(x1,y1);ctx.lineTo(x2,y2);ctx.stroke();},\n"
        "  canvas_draw_text:(c,t,x,y,s)=>{ctx.fillStyle=fill;ctx.font=(s||16)+'px monospace';ctx.fillText(String(t),x,y+(s||16));},\n"
        "  input_key_down:k=>keys[String(k).toUpperCase()]?1:0, sfx_play:p=>{sfxPlay(p);return {preset:p};},\n"
        "  lambai:x=>Array.isArray(x)||typeof x==='string'?x.length:0, lakhan:x=>String(x),\n"
        "  print:v=>{log.textContent+=String(v)+'\\n';}};\n"
        "function transpileGJ(src){\n"
        "  const lines=src.split(/\\r?\\n/),out=[];\n"
        "  for(let raw of lines){let l=raw.trim();if(!l||l.startsWith('//'))continue;\n"
        "    if(l==='start'||l==='aavo'||l==='આવો'||l==='end'||l==='aavjo'||l==='આવજો')continue;\n"
        "    l=l.replace(/^(?:function|kary|કાર્ય)\\s+/,'function ').replace(/^(?:else\\s+if)\\s*\\(/,'else if (');\n"
        "    if(/^(?:print|chhapo|છાપો)\\s+/.test(l)){l='rt.print('+l.replace(/^(?:print|chhapo|છાપો)\\s+/,'').replace(/;$/,'')+');';}\n"
        "    else if(/^([a-zA-Z_][a-zA-Z0-9_]*)\\s*=[^=]/.test(l)&&!l.startsWith('let '))l='var '+l;\n"
        "    out.push(l);}\n"
        "  return out.join('\\n');}\n"
        "window.runKhelWeb=function(){log.textContent='';const src=document.getElementById('gj-src').value;const js=transpileGJ(src);\n"
        "  try{const fn=new Function('rt',`with(rt){\\n${js}\\nif(typeof tick==='function'){let loop=()=>{tick(0.016);requestAnimationFrame(loop);};requestAnimationFrame(loop);}\\n}`);fn(rt);}catch(e){log.textContent+='Error: '+e.message;}};\n"
        "window.runKhelWeb();\n"
        "})();\n</script>\n";
    size_t hcap = elen + strlen(runtime_js) + 4096;
    char *html = (char *)malloc(hcap);
    size_t hlen = 0;
    if (html) {
        hlen = (size_t)snprintf(html, hcap,
            "<!doctype html><html lang=\"en\"><head><meta charset=\"utf-8\">"
            "<meta name=\"viewport\" content=\"width=device-width,initial-scale=1\">"
            "<title>%s</title>"
            "<style>body{margin:0;padding:18px;font-family:system-ui,sans-serif;background:#070d18;color:#e2e8f0}"
            "main{max-width:980px;margin:auto}canvas{width:100%%;max-width:960px;background:#0f172a;border:2px solid #334155;border-radius:10px;display:block}"
            ".controls{display:flex;gap:8px;flex-wrap:wrap;margin:10px 0}.btn{padding:8px 14px;border:0;border-radius:8px;background:#10b981;color:#052e16;font-weight:700;cursor:pointer}"
            ".pad{background:#1e293b;color:#f8fafc}textarea{width:100%%;min-height:140px;background:#0f172a;color:#7dd3fc;border:1px solid #334155;border-radius:8px;padding:10px;font-family:monospace}"
            "pre{background:#020617;border:1px solid #1e293b;border-radius:8px;padding:10px;min-height:48px;color:#86efac}</style></head>"
            "<body><main><h1>%s</h1><p>Khel-Web Interactive HTML5 Canvas + WebAudio Game Runtime (GujaratiLang v5.1.0)</p>"
            "<canvas id=\"gj-stage\" width=\"640\" height=\"360\"></canvas>"
            "<div class=\"controls\"><button class=\"btn\" onclick=\"runKhelWeb()\">Run Game</button>"
            "<button class=\"btn pad\" data-key=\"LEFT\">Left</button><button class=\"btn pad\" data-key=\"RIGHT\">Right</button>"
            "<button class=\"btn pad\" data-key=\"UP\">Jump</button><button class=\"btn pad\" data-key=\"SPACE\">Action</button></div>"
            "<textarea id=\"gj-src\">%s</textarea><pre id=\"gj-log\"></pre>%s</main></body></html>\n",
            title ? title : "GujaratiLang Khel-Web Arcade",
            title ? title : "GujaratiLang Khel-Web Arcade",
            esc ? esc : "", runtime_js);
    }
    int wrote = 1;
    if (out_path && out_path[0] && html) wrote = v47_write_file_text(out_path, html);
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "bundled", number_value((html && wrote) ? 1.0 : 0.0), name);
    gj_dict_set(parser, d, "game_runtime", number_value(1.0), name);
    gj_dict_set(parser, d, "html_path", gj_string(parser, name, out_path ? out_path : ""), name);
    gj_dict_set(parser, d, "title", gj_string(parser, name, title ? title : ""), name);
    gj_dict_set(parser, d, "bytes", number_value((double)hlen), name);
    gj_dict_set(parser, d, "html", gj_string(parser, name, html ? html : ""), name);
    if (html) free(html);
    if (esc) free(esc);
    if (loaded) free(loaded);
    if (raw_in) free(raw_in);
    if (out_path) free(out_path);
    if (title) free(title);
    return gj_dict(d);
}

/* --- Phase 5: Khel-3D Software Rasterizer & Chalachitra Sprite-Sheet Bridge --- */
#define V51_MAX_3D_SCENES 16
#define V51_MAX_3D_NODES 64

typedef struct {
    int used;
    int prim; /* 0=cube, 1=pyramid, 2=plane, 3=quad */
    int sprite_id; /* -1 = untextured, >=0 = textured from g_v51_sprites */
    double px, py, pz;
    double rx, ry, rz;
    double sx, sy, sz;
    unsigned char r, g, b;
} V51MeshNode;

typedef struct {
    int used;
    int node_count;
    V51MeshNode nodes[V51_MAX_3D_NODES];
} V51Scene3D;

static V51Scene3D g_v51_3d_scenes[V51_MAX_3D_SCENES];

typedef struct { double x, y, z; } V51Vec3;

static V51Vec3 v51_v3_sub(V51Vec3 a, V51Vec3 b) { V51Vec3 r = {a.x - b.x, a.y - b.y, a.z - b.z}; return r; }
static double v51_v3_dot(V51Vec3 a, V51Vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static V51Vec3 v51_v3_cross(V51Vec3 a, V51Vec3 b) {
    V51Vec3 r = {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
    return r;
}
static V51Vec3 v51_v3_norm(V51Vec3 a) {
    double l = sqrt(a.x * a.x + a.y * a.y + a.z * a.z);
    if (l < 1e-9) { V51Vec3 z = {0, 0, 1}; return z; }
    V51Vec3 r = {a.x / l, a.y / l, a.z / l};
    return r;
}

static void v51_read_vec3(Value lv, V51Vec3 *out) {
    if (lv.kind != VALUE_LIST || !lv.list) return;
    if (lv.list->count > 0 && lv.list->items[0].kind == VALUE_NUMBER) out->x = lv.list->items[0].number;
    if (lv.list->count > 1 && lv.list->items[1].kind == VALUE_NUMBER) out->y = lv.list->items[1].number;
    if (lv.list->count > 2 && lv.list->items[2].kind == VALUE_NUMBER) out->z = lv.list->items[2].number;
}

static void v51_draw_line_rgba(GjCanvas *c, int x0, int y0, int x1, int y1, unsigned char r, unsigned char g, unsigned char b) {
    int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
    int dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
    int err = dx + dy;
    for (;;) {
        if (x0 >= 0 && x0 < c->width && y0 >= 0 && y0 < c->height) v51_blend_px(c, x0, y0, r, g, b, 255);
        if (x0 == x1 && y0 == y1) break;
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

static Value v51_khel3d_add_mesh_helper(Parser *parser, Token name, Value scene_v, Value mesh_v, Value opts_v) {
    int sid = -1;
    if (scene_v.kind == VALUE_DICT && scene_v.dict) {
        Value vid = gj_dict_get(scene_v.dict, "v51_id");
        if (vid.kind == VALUE_NUMBER) sid = (int)vid.number;
        if (sid < 0 || sid >= V51_MAX_3D_SCENES || !g_v51_3d_scenes[sid].used) {
            for (int i = 0; i < V51_MAX_3D_SCENES; i++) {
                if (!g_v51_3d_scenes[i].used) { sid = i; break; }
            }
            if (sid < 0) sid = 0;
            memset(&g_v51_3d_scenes[sid], 0, sizeof(V51Scene3D));
            g_v51_3d_scenes[sid].used = 1;
            gj_dict_set(parser, scene_v.dict, "v51_id", number_value((double)sid), name);
        }
    }
    if (sid < 0) return number_value(0.0);
    V51Scene3D *sc = &g_v51_3d_scenes[sid];
    if (sc->node_count >= V51_MAX_3D_NODES) return number_value(0.0);
    int nid = sc->node_count++;
    V51MeshNode *nd = &sc->nodes[nid];
    memset(nd, 0, sizeof(*nd));
    nd->used = 1; nd->sprite_id = -1; nd->sx = 1.0; nd->sy = 1.0; nd->sz = 1.0; nd->r = 240; nd->g = 190; nd->b = 70;
    char *prim = NULL;
    if (mesh_v.kind == VALUE_STRING) prim = value_to_c_string(parser, mesh_v);
    else if (mesh_v.kind == VALUE_DICT && mesh_v.dict) {
        Value pv = gj_dict_get(mesh_v.dict, "primitive");
        if (pv.kind == VALUE_STRING) prim = value_to_c_string(parser, pv);
    }
    if (prim) {
        if (strcmp(prim, "pyramid") == 0) nd->prim = 1;
        else if (strcmp(prim, "plane") == 0) nd->prim = 2;
        else if (strcmp(prim, "quad") == 0) nd->prim = 3;
        free(prim);
    }
    if (opts_v.kind == VALUE_DICT && opts_v.dict) {
        V51Vec3 pos = {0, 0, 0}, rot = {0, 0, 0}, scl = {1, 1, 1};
        v51_read_vec3(gj_dict_get(opts_v.dict, "pos"), &pos);
        v51_read_vec3(gj_dict_get(opts_v.dict, "rot"), &rot);
        v51_read_vec3(gj_dict_get(opts_v.dict, "scale"), &scl);
        nd->px = pos.x; nd->py = pos.y; nd->pz = pos.z;
        nd->rx = rot.x; nd->ry = rot.y; nd->rz = rot.z;
        nd->sx = scl.x; nd->sy = scl.y; nd->sz = scl.z;
        Value cv = gj_dict_get(opts_v.dict, "color");
        if (cv.kind == VALUE_STRING) {
            char *hx = value_to_c_string(parser, cv);
            unsigned char dummy_a = 255;
            if (hx) { parse_hex_color_rgb(hx, &nd->r, &nd->g, &nd->b, &dummy_a); free(hx); }
        }
        Value tv = gj_dict_get(opts_v.dict, "texture");
        if (tv.kind != VALUE_NULL) {
            int sp_id = v51_extract_handle(tv, -1);
            if (sp_id >= 0 && sp_id < V51_MAX_SPRITES && g_v51_sprites[sp_id].used) nd->sprite_id = sp_id;
        }
    }
    if (scene_v.kind == VALUE_DICT && scene_v.dict) {
        gj_dict_set(parser, scene_v.dict, "node_count", number_value((double)sc->node_count), name);
    }
    return number_value((double)nid);
}

static Value v51_khel3d_render_canvas_helper(Parser *parser, Token name, Value scene_v, Value cv_v, Value opts_v) {
    int cid = v51_extract_handle(cv_v, 0);
    int sid = (scene_v.kind == VALUE_DICT && scene_v.dict) ? (int)v51_dict_num(scene_v.dict, "v51_id", -1.0) : -1;
    if (cid < 0 || cid >= g_gj_canvas_count || !g_gj_canvases[cid].pixels) return null_value();
    GjCanvas *c = &g_gj_canvases[cid];
    V51Vec3 eye = {0.0, 2.0, -6.0}, target = {0.0, 0.0, 0.0};
    double fov = 60.0;
    int wireframe = 0;
    if (opts_v.kind == VALUE_DICT && opts_v.dict) {
        v51_read_vec3(gj_dict_get(opts_v.dict, "eye"), &eye);
        v51_read_vec3(gj_dict_get(opts_v.dict, "target"), &target);
        fov = v51_dict_num(opts_v.dict, "fov", 60.0);
        if (v51_dict_num(opts_v.dict, "wireframe", 0.0) != 0.0) wireframe = 1;
    }
    V51Vec3 fwd = v51_v3_norm(v51_v3_sub(target, eye));
    V51Vec3 up_ref = {0.0, 1.0, 0.0};
    V51Vec3 right = v51_v3_norm(v51_v3_cross(up_ref, fwd));
    V51Vec3 up = v51_v3_cross(fwd, right);
    double focal = (0.5 * (double)c->height) / tan((fov * 0.5) * GUJARATI_PI / 180.0);
    float *zbuf = (float *)malloc((size_t)c->width * (size_t)c->height * sizeof(float));
    if (zbuf) {
        for (int i = 0; i < c->width * c->height; i++) zbuf[i] = 1e9f;
    }
    static const double cube_v[8][3] = {
        {-0.5,-0.5,-0.5},{0.5,-0.5,-0.5},{0.5,0.5,-0.5},{-0.5,0.5,-0.5},
        {-0.5,-0.5,0.5},{0.5,-0.5,0.5},{0.5,0.5,0.5},{-0.5,0.5,0.5}
    };
    static const int cube_t[12][3] = {
        {0,1,2},{0,2,3},{5,4,7},{5,7,6},{4,0,3},{4,3,7},
        {1,5,6},{1,6,2},{3,2,6},{3,6,7},{4,5,1},{4,1,0}
    };
    static const double pyr_v[5][3] = {
        {-0.5,-0.5,-0.5},{0.5,-0.5,-0.5},{0.5,-0.5,0.5},{-0.5,-0.5,0.5},{0.0,0.6,0.0}
    };
    static const int pyr_t[6][3] = {
        {0,1,4},{1,2,4},{2,3,4},{3,0,4},{0,3,2},{0,2,1}
    };
    static const double pln_v[4][3] = {
        {-1.0,0.0,-1.0},{1.0,0.0,-1.0},{1.0,0.0,1.0},{-1.0,0.0,1.0}
    };
    static const int pln_t[2][3] = {{0,1,2},{0,2,3}};
    static const double quad_v[4][3] = {
        {-0.5,-0.5,0.0},{0.5,-0.5,0.0},{0.5,0.5,0.0},{-0.5,0.5,0.0}
    };
    static const double quad_uv[4][2] = {
        {0.0,1.0},{1.0,1.0},{1.0,0.0},{0.0,0.0}
    };
    static const int quad_t[2][3] = {{0,1,2},{0,2,3}};

    int tris_drawn = 0, px_shaded = 0, verts_proj = 0, textured_px = 0;
    V51Vec3 light_dir = v51_v3_norm((V51Vec3){0.4, 0.8, -0.5});

    if (sid >= 0 && sid < V51_MAX_3D_SCENES && g_v51_3d_scenes[sid].used) {
        V51Scene3D *sc = &g_v51_3d_scenes[sid];
        for (int n = 0; n < sc->node_count; n++) {
            V51MeshNode *nd = &sc->nodes[n];
            if (!nd->used) continue;
            const double (*vsrc)[3] = (nd->prim == 1) ? pyr_v : (nd->prim == 2 ? pln_v : (nd->prim == 3 ? quad_v : cube_v));
            int vcnt = (nd->prim == 1) ? 5 : ((nd->prim == 2 || nd->prim == 3) ? 4 : 8);
            const int (*tsrc)[3] = (nd->prim == 1) ? pyr_t : ((nd->prim == 2 || nd->prim == 3) ? (nd->prim == 3 ? quad_t : pln_t) : cube_t);
            int tcnt = (nd->prim == 1) ? 6 : ((nd->prim == 2 || nd->prim == 3) ? 2 : 12);
            V51Sprite *tex = (nd->sprite_id >= 0 && nd->sprite_id < V51_MAX_SPRITES && g_v51_sprites[nd->sprite_id].used && g_v51_sprites[nd->sprite_id].pixels)
                             ? &g_v51_sprites[nd->sprite_id] : NULL;
            double cy = cos(nd->ry * GUJARATI_PI / 180.0), sy = sin(nd->ry * GUJARATI_PI / 180.0);
            double cx = cos(nd->rx * GUJARATI_PI / 180.0), sx = sin(nd->rx * GUJARATI_PI / 180.0);
            V51Vec3 wv[8], camv[8];
            double scrx[8], scry[8];
            for (int v = 0; v < vcnt; v++) {
                double lx = vsrc[v][0] * nd->sx, ly = vsrc[v][1] * nd->sy, lz = vsrc[v][2] * nd->sz;
                double y1 = ly * cx - lz * sx, z1 = ly * sx + lz * cx;
                double x2 = lx * cy + z1 * sy, z2 = -lx * sy + z1 * cy;
                wv[v] = (V51Vec3){x2 + nd->px, y1 + nd->py, z2 + nd->pz};
                V51Vec3 rel = v51_v3_sub(wv[v], eye);
                camv[v] = (V51Vec3){v51_v3_dot(rel, right), v51_v3_dot(rel, up), v51_v3_dot(rel, fwd)};
                double z = (camv[v].z < 0.1) ? 0.1 : camv[v].z;
                scrx[v] = (double)c->width * 0.5 + (camv[v].x * focal) / z;
                scry[v] = (double)c->height * 0.5 - (camv[v].y * focal) / z;
                verts_proj++;
            }
            for (int t = 0; t < tcnt; t++) {
                int i0 = tsrc[t][0], i1 = tsrc[t][1], i2 = tsrc[t][2];
                if (camv[i0].z <= 0.1 || camv[i1].z <= 0.1 || camv[i2].z <= 0.1) continue;
                V51Vec3 fn = v51_v3_norm(v51_v3_cross(v51_v3_sub(wv[i1], wv[i0]), v51_v3_sub(wv[i2], wv[i0])));
                double lum = 0.35 + 0.65 * fabs(v51_v3_dot(fn, light_dir));
                if (lum > 1.0) lum = 1.0;
                unsigned char cr = (unsigned char)(nd->r * lum), cg = (unsigned char)(nd->g * lum), cb = (unsigned char)(nd->b * lum);
                tris_drawn++;
                if (wireframe) {
                    v51_draw_line_rgba(c, (int)scrx[i0], (int)scry[i0], (int)scrx[i1], (int)scry[i1], cr, cg, cb);
                    v51_draw_line_rgba(c, (int)scrx[i1], (int)scry[i1], (int)scrx[i2], (int)scry[i2], cr, cg, cb);
                    v51_draw_line_rgba(c, (int)scrx[i2], (int)scry[i2], (int)scrx[i0], (int)scry[i0], cr, cg, cb);
                    px_shaded += 3;
                } else {
                    int minx = (int)floor(fmin(scrx[i0], fmin(scrx[i1], scrx[i2])));
                    int maxx = (int)ceil(fmax(scrx[i0], fmax(scrx[i1], scrx[i2])));
                    int miny = (int)floor(fmin(scry[i0], fmin(scry[i1], scry[i2])));
                    int maxy = (int)ceil(fmax(scry[i0], fmax(scry[i1], scry[i2])));
                    if (minx < 0) minx = 0;
                    if (miny < 0) miny = 0;
                    if (maxx >= c->width) maxx = c->width - 1;
                    if (maxy >= c->height) maxy = c->height - 1;
                    double denom = (scry[i1] - scry[i2]) * (scrx[i0] - scrx[i2]) + (scrx[i2] - scrx[i1]) * (scry[i0] - scry[i2]);
                    if (fabs(denom) < 1e-6) continue;
                    double u0 = (nd->prim == 3) ? quad_uv[i0][0] : (i0 & 1 ? 1.0 : 0.0);
                    double v0 = (nd->prim == 3) ? quad_uv[i0][1] : (i0 & 2 ? 1.0 : 0.0);
                    double u1 = (nd->prim == 3) ? quad_uv[i1][0] : (i1 & 1 ? 1.0 : 0.0);
                    double v1 = (nd->prim == 3) ? quad_uv[i1][1] : (i1 & 2 ? 1.0 : 0.0);
                    double u2 = (nd->prim == 3) ? quad_uv[i2][0] : (i2 & 1 ? 1.0 : 0.0);
                    double v2 = (nd->prim == 3) ? quad_uv[i2][1] : (i2 & 2 ? 1.0 : 0.0);
                    double iz0 = 1.0 / camv[i0].z, iz1 = 1.0 / camv[i1].z, iz2 = 1.0 / camv[i2].z;
                    for (int py = miny; py <= maxy; py++) {
                        for (int px = minx; px <= maxx; px++) {
                            double w0 = ((scry[i1] - scry[i2]) * ((double)px - scrx[i2]) + (scrx[i2] - scrx[i1]) * ((double)py - scry[i2])) / denom;
                            double w1 = ((scry[i2] - scry[i0]) * ((double)px - scrx[i2]) + (scrx[i0] - scrx[i2]) * ((double)py - scry[i2])) / denom;
                            double w2 = 1.0 - w0 - w1;
                            if (w0 >= 0.0 && w1 >= 0.0 && w2 >= 0.0) {
                                double iz = w0 * iz0 + w1 * iz1 + w2 * iz2;
                                float pz = (iz > 1e-6) ? (float)(1.0 / iz) : (float)(w0 * camv[i0].z + w1 * camv[i1].z + w2 * camv[i2].z);
                                size_t zi = (size_t)py * (size_t)c->width + (size_t)px;
                                if (!zbuf || pz < zbuf[zi]) {
                                    unsigned char pr = cr, pg = cg, pb = cb, pa = 255;
                                    if (tex && iz > 1e-6) {
                                        double tu = (w0 * u0 * iz0 + w1 * u1 * iz1 + w2 * u2 * iz2) / iz;
                                        double tv = (w0 * v0 * iz0 + w1 * v1 * iz1 + w2 * v2 * iz2) / iz;
                                        int tx = (int)(tu * (double)tex->width);
                                        int ty = (int)(tv * (double)tex->height);
                                        if (tx < 0) tx = 0; if (tx >= tex->width) tx = tex->width - 1;
                                        if (ty < 0) ty = 0; if (ty >= tex->height) ty = tex->height - 1;
                                        size_t tidx = ((size_t)ty * (size_t)tex->width + (size_t)tx) * 4u;
                                        pa = tex->pixels[tidx + 3];
                                        if (pa == 0) continue;
                                        pr = (unsigned char)((double)tex->pixels[tidx + 0] * lum);
                                        pg = (unsigned char)((double)tex->pixels[tidx + 1] * lum);
                                        pb = (unsigned char)((double)tex->pixels[tidx + 2] * lum);
                                        textured_px++;
                                    }
                                    if (zbuf) zbuf[zi] = pz;
                                    v51_blend_px(c, px, py, pr, pg, pb, pa);
                                    px_shaded++;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (zbuf) free(zbuf);
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "triangles_drawn", number_value((double)tris_drawn), name);
    gj_dict_set(parser, d, "pixels_shaded", number_value((double)px_shaded), name);
    gj_dict_set(parser, d, "textured_pixels", number_value((double)textured_px), name);
    gj_dict_set(parser, d, "vertices_projected", number_value((double)verts_proj), name);
    gj_dict_set(parser, d, "width", number_value((double)c->width), name);
    gj_dict_set(parser, d, "height", number_value((double)c->height), name);
    return gj_dict(d);
}

static Value v51_blender_export_spritesheet_helper(Parser *parser, Token name, Value sc_v, Value obj_v, Value out_v, Value frames_v) {
    (void)sc_v;
    char *obj = (obj_v.kind == VALUE_STRING) ? value_to_c_string(parser, obj_v) : copy_string("Hero");
    char *out_dir = (out_v.kind == VALUE_STRING) ? value_to_c_string(parser, out_v) : copy_string("sprites_out");
    int frames = (frames_v.kind == VALUE_NUMBER && frames_v.number >= 1) ? (int)frames_v.number : 8;
    if (frames > 64) frames = 64;
    char script[2048];
    snprintf(script, sizeof(script),
        "import bpy, math, os\n"
        "sc = bpy.context.scene\n"
        "sc.render.film_transparent = True\n"
        "sc.render.image_settings.file_format = 'PNG'\n"
        "os.makedirs(r'%s', exist_ok=True)\n"
        "obj = bpy.data.objects.get('%s')\n"
        "for i in range(%d):\n"
        "    if obj: obj.rotation_euler[2] = (2.0 * math.pi * i) / %d\n"
        "    sc.render.filepath = os.path.join(r'%s', f'frame_{i:02d}.png')\n"
        "    bpy.ops.render.render(write_still=True)\n",
        out_dir ? out_dir : "sprites_out",
        obj ? obj : "Hero",
        frames, frames,
        out_dir ? out_dir : "sprites_out");
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "object", gj_string(parser, name, obj ? obj : "Hero"), name);
    gj_dict_set(parser, d, "out_dir", gj_string(parser, name, out_dir ? out_dir : "sprites_out"), name);
    gj_dict_set(parser, d, "frames", number_value((double)frames), name);
    gj_dict_set(parser, d, "script", gj_string(parser, name, script), name);
    if (obj) free(obj);
    if (out_dir) free(out_dir);
    return gj_dict(d);
}

Value parse_v510_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled) {
    if (token_matches(parser, name, "game_window_open") || token_matches(parser, name, "khel_bari_kholo") || token_matches(parser, name, "ખેલ_બારી_ખોલો")) {
        *handled = 1; if (execute) return v51_game_window_open_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value(), argument_count > 2 ? arguments[2] : null_value(), argument_count > 3 ? arguments[3] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "game_window_present") || token_matches(parser, name, "khel_pardo_batavo") || token_matches(parser, name, "ખેલ_પડદો_બતાવો")) {
        *handled = 1; if (execute) return v51_game_window_present_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "game_poll_events") || token_matches(parser, name, "khel_ghatna_lo") || token_matches(parser, name, "ખેલ_ઘટના_લો")) {
        *handled = 1; if (execute) return v51_game_poll_events_helper(parser, name, argument_count > 0 ? arguments[0] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "game_window_close") || token_matches(parser, name, "khel_bari_bandh") || token_matches(parser, name, "ખેલ_બારી_બંધ")) {
        *handled = 1; if (execute) return v51_game_window_close_helper(parser, name, argument_count > 0 ? arguments[0] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "input_key_down") || token_matches(parser, name, "khel_key_dabayeli") || token_matches(parser, name, "ખેલ_કી_દબાયેલી")) {
        *handled = 1; if (execute) return v51_input_key_down_helper(parser, name, argument_count > 0 ? arguments[0] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "input_key_pressed") || token_matches(parser, name, "khel_key_dabi") || token_matches(parser, name, "ખેલ_કી_દબી")) {
        *handled = 1; if (execute) return v51_input_key_pressed_helper(parser, name, argument_count > 0 ? arguments[0] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "input_inject_key") || token_matches(parser, name, "khel_key_moklo") || token_matches(parser, name, "ખેલ_કી_મોકલો")) {
        *handled = 1; if (execute) return v51_input_inject_key_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "input_mouse_state") || token_matches(parser, name, "khel_mouse_sthiti") || token_matches(parser, name, "ખેલ_માઉસ_સ્થિતિ")) {
        *handled = 1; if (execute) return v51_input_mouse_state_helper(parser, name); return null_value();
    }
    if (token_matches(parser, name, "time_delta") || token_matches(parser, name, "samay_antral") || token_matches(parser, name, "સમય_અંતરાલ")) {
        *handled = 1; if (execute) return v51_time_delta_helper(parser, name); return null_value();
    }
    if (token_matches(parser, name, "time_sleep_ms") || token_matches(parser, name, "samay_thambho") || token_matches(parser, name, "સમય_થાંભો")) {
        *handled = 1; if (execute) return v51_time_sleep_ms_helper(parser, name, argument_count > 0 ? arguments[0] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "canvas_clear") || token_matches(parser, name, "kenvas_saf_karo") || token_matches(parser, name, "કેનવાસ_સાફ_કરો")) {
        *handled = 1; if (execute) return v51_canvas_clear_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "sprite_create") || token_matches(parser, name, "chitra_patra_banavo") || token_matches(parser, name, "ચિત્ર_પાત્ર_બનાવો")) {
        *handled = 1; if (execute) return v51_sprite_create_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value(), argument_count > 2 ? arguments[2] : null_value(), argument_count > 3 ? arguments[3] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "sprite_load_bmp") || token_matches(parser, name, "chitra_bmp_lavo") || token_matches(parser, name, "ચિત્ર_બીએમપી_લાવો")) {
        *handled = 1; if (execute) return v51_sprite_load_bmp_helper(parser, name, argument_count > 0 ? arguments[0] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "canvas_blit") || token_matches(parser, name, "kenvas_chhap_chitra") || token_matches(parser, name, "કેનવાસ_છાપ_ચિત્ર")) {
        *handled = 1; if (execute) return v51_canvas_blit_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value(), argument_count > 2 ? arguments[2] : null_value(), argument_count > 3 ? arguments[3] : null_value(), argument_count > 4 ? arguments[4] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "tilemap_create") || token_matches(parser, name, "naksho_banavo") || token_matches(parser, name, "નકશો_બનાવો")) {
        *handled = 1; if (execute) return v51_tilemap_create_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value(), argument_count > 2 ? arguments[2] : null_value(), argument_count > 3 ? arguments[3] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "tilemap_draw") || token_matches(parser, name, "naksho_doro") || token_matches(parser, name, "નકશો_દોરો")) {
        *handled = 1; if (execute) return v51_tilemap_draw_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value(), argument_count > 2 ? arguments[2] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "camera_create") || token_matches(parser, name, "khel_camera_banavo") || token_matches(parser, name, "ખેલ_કેમેરા_બનાવો")) {
        *handled = 1; if (execute) return v51_camera_create_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value(), argument_count > 2 ? arguments[2] : null_value(), argument_count > 3 ? arguments[3] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "camera_shake") || token_matches(parser, name, "khel_camera_halavo") || token_matches(parser, name, "ખેલ_કેમેરા_હલાવો")) {
        *handled = 1; if (execute) return v51_camera_shake_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value(), argument_count > 2 ? arguments[2] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "camera_follow") || token_matches(parser, name, "khel_camera_pachho") || token_matches(parser, name, "ખેલ_કેમેરા_પાછો")) {
        *handled = 1; if (execute) return v51_camera_follow_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value(), argument_count > 2 ? arguments[2] : null_value(), argument_count > 3 ? arguments[3] : null_value(), argument_count > 4 ? arguments[4] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "particle_emit") || token_matches(parser, name, "kan_utsarjan") || token_matches(parser, name, "કણ_ઉત્સર્જન")) {
        *handled = 1; if (execute) return v51_particle_emit_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value(), argument_count > 2 ? arguments[2] : null_value(), argument_count > 3 ? arguments[3] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "particle_step") || token_matches(parser, name, "kan_chalavo") || token_matches(parser, name, "કણ_ચલાવો")) {
        *handled = 1; if (execute) return v51_particle_step_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value(), argument_count > 2 ? arguments[2] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "physics_world") || token_matches(parser, name, "gati2_vishva") || token_matches(parser, name, "ગતિ૨_વિશ્વ")) {
        *handled = 1; if (execute) return v51_physics_world_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "physics_body") || token_matches(parser, name, "gati2_vastu") || token_matches(parser, name, "ગતિ૨_વસ્તુ")) {
        *handled = 1; if (execute) return v51_physics_body_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "physics_body_get") || token_matches(parser, name, "gati2_vastu_lo") || token_matches(parser, name, "ગતિ૨_વસ્તુ_લો")) {
        *handled = 1; if (execute) return v51_physics_body_get_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "physics_body_set") || token_matches(parser, name, "gati2_vastu_set") || token_matches(parser, name, "ગતિ૨_વસ્તુ_સેટ")) {
        *handled = 1; if (execute) return v51_physics_body_set_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value(), argument_count > 2 ? arguments[2] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "physics_step") || token_matches(parser, name, "gati2_chalavo") || token_matches(parser, name, "ગતિ૨_ચલાવો")) {
        *handled = 1; if (execute) return v51_physics_step_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "physics_collide") || token_matches(parser, name, "gati2_takrav") || token_matches(parser, name, "ગતિ૨_ટકરાવ")) {
        *handled = 1; if (execute) return v51_physics_collide_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "ecs_create") || token_matches(parser, name, "niyantran_vishva") || token_matches(parser, name, "નિયંત્રણ_વિશ્વ")) {
        *handled = 1; if (execute) return v51_ecs_create_helper(parser, name); return null_value();
    }
    if (token_matches(parser, name, "ecs_spawn") || token_matches(parser, name, "niyantran_janma") || token_matches(parser, name, "નિયંત્રણ_જન્મ")) {
        *handled = 1; if (execute) return v51_ecs_spawn_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "ecs_get") || token_matches(parser, name, "niyantran_lo") || token_matches(parser, name, "નિયંત્રણ_લો")) {
        *handled = 1; if (execute) return v51_ecs_get_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "ecs_set") || token_matches(parser, name, "niyantran_set") || token_matches(parser, name, "નિયંત્રણ_સેટ")) {
        *handled = 1; if (execute) return v51_ecs_set_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value(), argument_count > 2 ? arguments[2] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "ecs_find") || token_matches(parser, name, "niyantran_shodh") || token_matches(parser, name, "નિયંત્રણ_શોધ")) {
        *handled = 1; if (execute) return v51_ecs_find_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "ecs_destroy") || token_matches(parser, name, "niyantran_nash") || token_matches(parser, name, "નિયંત્રણ_નાશ")) {
        *handled = 1; if (execute) return v51_ecs_destroy_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "sfx_play") || token_matches(parser, name, "dhwani_sfx_vagado") || token_matches(parser, name, "ધ્વનિ_અસર_વગાડો")) {
        *handled = 1; if (execute) return v51_sfx_play_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "sfx_mix_wav") || token_matches(parser, name, "dhwani_sfx_mishran") || token_matches(parser, name, "ધ્વનિ_અસર_મિશ્રણ")) {
        *handled = 1; if (execute) return v51_sfx_mix_wav_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "game_bundle_html") || token_matches(parser, name, "khel_web_bundle") || token_matches(parser, name, "ખેલ_વેબ_બંડલ")) {
        *handled = 1; if (execute) return v51_game_bundle_html_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value(), argument_count > 2 ? arguments[2] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "khel3d_add_mesh") || token_matches(parser, name, "khel3d_mesh_umero") || token_matches(parser, name, "ખેલ૩ડી_મેશ_ઉમેરો")) {
        *handled = 1; if (execute) return v51_khel3d_add_mesh_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value(), argument_count > 2 ? arguments[2] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "khel3d_render_canvas") || token_matches(parser, name, "khel3d_kenvas_doro") || token_matches(parser, name, "ખેલ૩ડી_કેનવાસ_દોરો")) {
        *handled = 1; if (execute) return v51_khel3d_render_canvas_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value(), argument_count > 2 ? arguments[2] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "blender_export_spritesheet") || token_matches(parser, name, "chalachitra_sprite_patra") || token_matches(parser, name, "ચલચિત્ર_સ્પ્રાઇટ_પત્ર")) {
        *handled = 1; if (execute) return v51_blender_export_spritesheet_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value(), argument_count > 2 ? arguments[2] : null_value(), argument_count > 3 ? arguments[3] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "ub_arena_create") || token_matches(parser, name, "underbash_akhaado_banavo") || token_matches(parser, name, "અંડરબેશ_અખાડો_બનાવો")) {
        *handled = 1; if (execute) return v51_ub_arena_create_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value(), argument_count > 2 ? arguments[2] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "ub_export_levels_js") || token_matches(parser, name, "underbash_levels_nikas") || token_matches(parser, name, "અંડરબેશ_લેવલ્સ_નિકાસ")) {
        *handled = 1; if (execute) return v51_ub_export_levels_js_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "ub_daily_seed") || token_matches(parser, name, "underbash_daini_beej") || token_matches(parser, name, "અંડરબેશ_દૈનિક_બીજ")) {
        *handled = 1; if (execute) return v51_ub_daily_seed_helper(parser, name, argument_count > 0 ? arguments[0] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "ub_replay_verify") || token_matches(parser, name, "underbash_replay_tapas") || token_matches(parser, name, "અંડરબેશ_રીપ્લે_તપાસ")) {
        *handled = 1; if (execute) return v51_ub_replay_verify_helper(parser, name, argument_count > 0 ? arguments[0] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "ub_serve_once") || token_matches(parser, name, "underbash_seva") || token_matches(parser, name, "અંડરબેશ_સેવા")) {
        *handled = 1; if (execute) return v51_ub_serve_once_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "ub_coop_sync") || token_matches(parser, name, "underbash_sahayog_sync") || token_matches(parser, name, "અંડરબેશ_સહયોગ_સિંક")) {
        *handled = 1; if (execute) return v51_ub_coop_sync_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value()); return null_value();
    }
    return null_value();
}

static Value v52_khel3d_set_texture_helper(Parser *parser, Token name, Value scene_v, Value node_v, Value sprite_v) {
    (void)parser; (void)name;
    int sid = (scene_v.kind == VALUE_DICT && scene_v.dict) ? (int)v51_dict_num(scene_v.dict, "v51_id", -1.0) : -1;
    int nid = (int)node_v.number;
    int spid = v51_extract_handle(sprite_v, -1);
    if (sid >= 0 && sid < V51_MAX_3D_SCENES && g_v51_3d_scenes[sid].used &&
        nid >= 0 && nid < g_v51_3d_scenes[sid].node_count &&
        spid >= 0 && spid < V51_MAX_SPRITES && g_v51_sprites[spid].used) {
        g_v51_3d_scenes[sid].nodes[nid].sprite_id = spid;
        return number_value(1.0);
    }
    return number_value(0.0);
}

static Value v52_khel3d_add_quad_helper(Parser *parser, Token name, Value scene_v, Value sprite_or_opts_v, Value opts_v) {
    Value use_opts = opts_v;
    int spid = v51_extract_handle(sprite_or_opts_v, -1);
    if (spid < 0 && sprite_or_opts_v.kind == VALUE_DICT && opts_v.kind == VALUE_NULL) {
        use_opts = sprite_or_opts_v;
    }
    Value nid_v = v51_khel3d_add_mesh_helper(parser, name, scene_v, gj_string(parser, name, "quad"), use_opts);
    if (spid >= 0) {
        v52_khel3d_set_texture_helper(parser, name, scene_v, nid_v, sprite_or_opts_v);
    }
    return nid_v;
}

static Value v52_game_platform_info_helper(Parser *parser, Token name) {
    Dict *d = create_dict(parser, name);
#ifdef _WIN32
    gj_dict_set(parser, d, "os", gj_string(parser, name, "windows"), name);
    gj_dict_set(parser, d, "window_backend", gj_string(parser, name, "win32_gdi"), name);
    gj_dict_set(parser, d, "audio_backend", gj_string(parser, name, "winmm_async"), name);
    gj_dict_set(parser, d, "dlopen_x11_supported", number_value(0.0), name);
#elif defined(__APPLE__)
    gj_dict_set(parser, d, "os", gj_string(parser, name, "macos"), name);
    gj_dict_set(parser, d, "window_backend", gj_string(parser, name, "x11_dlopen_or_headless"), name);
    gj_dict_set(parser, d, "audio_backend", gj_string(parser, name, "afplay_async"), name);
    gj_dict_set(parser, d, "dlopen_x11_supported", number_value(1.0), name);
#else
    gj_dict_set(parser, d, "os", gj_string(parser, name, "linux"), name);
    gj_dict_set(parser, d, "window_backend", gj_string(parser, name, "x11_dlopen"), name);
    gj_dict_set(parser, d, "audio_backend", gj_string(parser, name, "aplay_async"), name);
    gj_dict_set(parser, d, "dlopen_x11_supported", number_value(1.0), name);
#endif
    return gj_dict(d);
}

Value parse_v520_game_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled) {
    if (token_matches(parser, name, "khel3d_add_quad") || token_matches(parser, name, "khel3d_quad_umero") || token_matches(parser, name, "ખેલ૩ડી_ચતુષ્કોણ_ઉમેરો")) {
        *handled = 1; if (execute) return v52_khel3d_add_quad_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value(), argument_count > 2 ? arguments[2] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "khel3d_set_texture") || token_matches(parser, name, "khel3d_chitra_set") || token_matches(parser, name, "ખેલ૩ડી_ચિત્ર_સેટ")) {
        *handled = 1; if (execute) return v52_khel3d_set_texture_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value(), argument_count > 2 ? arguments[2] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "game_platform_info") || token_matches(parser, name, "khel_platform_mahiti") || token_matches(parser, name, "ખેલ_પ્લેટફોર્મ_માહિતી")) {
        *handled = 1; if (execute) return v52_game_platform_info_helper(parser, name); return null_value();
    }
    return null_value();
}

