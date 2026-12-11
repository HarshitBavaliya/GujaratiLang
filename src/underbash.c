#include "gj_internal.h"

/* --- Phase 7: Underbash-Setu (Underbash 3D Engine, Modding & Live Bridge) --- */
#define V51_MAX_UB_ROOMS 32
typedef struct {
    int used;
    char room[32];
    unsigned long tick;
    double p1_x, p1_y, p1_hp;
    double p2_x, p2_y, p2_hp;
} V51UbCoopRoom;

static V51UbCoopRoom g_v51_ub_rooms[V51_MAX_UB_ROOMS];

Value v51_ub_arena_create_helper(Parser *parser, Token name, Value id_v, Value name_v, Value opts_v) {
    char *id = (id_v.kind == VALUE_STRING) ? value_to_c_string(parser, id_v) : copy_string("sky_arena");
    char *aname = (name_v.kind == VALUE_STRING) ? value_to_c_string(parser, name_v) : copy_string("Sky Kingdom");
    double gravity = 1380.0, friction = 0.82, wind = 0.0;
    char mutator[64] = "Clear Day Breeze";
    char sky_top[16] = "#3898f8", sky_mid[16] = "#8bd3ff", sky_bot[16] = "#d9f3ff";
    if (opts_v.kind == VALUE_DICT && opts_v.dict) {
        gravity = v51_dict_num(opts_v.dict, "gravity", 1380.0);
        friction = v51_dict_num(opts_v.dict, "friction", 0.82);
        wind = v51_dict_num(opts_v.dict, "wind", 0.0);
        Value mv = gj_dict_get(opts_v.dict, "mutator");
        if (mv.kind == VALUE_STRING) {
            char *ms = value_to_c_string(parser, mv);
            if (ms) { snprintf(mutator, sizeof(mutator), "%s", ms); free(ms); }
        }
        Value st = gj_dict_get(opts_v.dict, "sky_top");
        if (st.kind == VALUE_STRING) {
            char *ss = value_to_c_string(parser, st);
            if (ss) { snprintf(sky_top, sizeof(sky_top), "%s", ss); free(ss); }
        }
    }
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "__type__", gj_string(parser, name, "underbash_arena"), name);
    gj_dict_set(parser, d, "id", gj_string(parser, name, id ? id : "sky_arena"), name);
    gj_dict_set(parser, d, "name", gj_string(parser, name, aname ? aname : "Sky Kingdom"), name);
    gj_dict_set(parser, d, "width", number_value(960.0), name);
    gj_dict_set(parser, d, "height", number_value(580.0), name);
    gj_dict_set(parser, d, "gravity", number_value(gravity), name);
    gj_dict_set(parser, d, "friction", number_value(friction), name);
    gj_dict_set(parser, d, "windForce", number_value(wind), name);
    gj_dict_set(parser, d, "mutator", gj_string(parser, name, mutator), name);
    gj_dict_set(parser, d, "skyTop", gj_string(parser, name, sky_top), name);
    gj_dict_set(parser, d, "skyMid", gj_string(parser, name, sky_mid), name);
    gj_dict_set(parser, d, "skyBot", gj_string(parser, name, sky_bot), name);
    gj_dict_set(parser, d, "platform_count", number_value(8.0), name);
    if (id) free(id);
    if (aname) free(aname);
    return gj_dict(d);
}

Value v51_ub_export_levels_js_helper(Parser *parser, Token name, Value arenas_v, Value out_v) {
    char *out_path = (out_v.kind == VALUE_STRING) ? value_to_c_string(parser, out_v) : NULL;
    size_t cap = 8192;
    char *js = (char *)malloc(cap);
    size_t len = 0;
    int count = 0;
    if (js) {
        len = (size_t)snprintf(js, cap, "const ARENA_WIDTH = 960;\nconst ARENA_HEIGHT = 580;\nconst ARENAS = [\n");
        if (arenas_v.kind == VALUE_LIST && arenas_v.list) {
            for (size_t i = 0; i < arenas_v.list->count; i++) {
                Value item = arenas_v.list->items[i];
                if (item.kind != VALUE_DICT || !item.dict) continue;
                char *aid = value_to_c_string(parser, gj_dict_get(item.dict, "id"));
                char *aname = value_to_c_string(parser, gj_dict_get(item.dict, "name"));
                char *mut = value_to_c_string(parser, gj_dict_get(item.dict, "mutator"));
                char *stop = value_to_c_string(parser, gj_dict_get(item.dict, "skyTop"));
                double grav = v51_dict_num(item.dict, "gravity", 1380.0);
                double fric = v51_dict_num(item.dict, "friction", 0.82);
                double wind = v51_dict_num(item.dict, "windForce", 0.0);
                if (len + 1024 < cap) {
                    len += (size_t)snprintf(js + len, cap - len,
                        "%s  {\n"
                        "    id: \"%s\", name: \"%s\", mutator: \"%s\",\n"
                        "    skyTop: \"%s\", skyMid: \"#8bd3ff\", skyBot: \"#d9f3ff\",\n"
                        "    gravity: %.1f, friction: %.2f, windForce: %.1f,\n"
                        "    platforms: [\n"
                        "      { x: 0, y: 540, w: 960, h: 24, type: \"iron\" },\n"
                        "      { x: 70, y: 420, w: 280, h: 20, type: \"brass\" },\n"
                        "      { x: 610, y: 420, w: 280, h: 20, type: \"brass\" },\n"
                        "      { x: 454, y: 526, w: 52, h: 14, type: \"spring\", boost: 860 },\n"
                        "      { x: 255, y: 315, w: 450, h: 20, type: \"brass\" }\n"
                        "    ]\n  }",
                        count > 0 ? ",\n" : "",
                        aid ? aid : "arena", aname ? aname : "Sky Arena", mut ? mut : "Clear Day Breeze",
                        stop ? stop : "#3898f8", grav, fric, wind);
                    count++;
                }
                if (aid) free(aid);
                if (aname) free(aname);
                if (mut) free(mut);
                if (stop) free(stop);
            }
        }
        if (len + 16 < cap) len += (size_t)snprintf(js + len, cap - len, "\n];\n");
    }
    int wrote = 0;
    if (out_path && out_path[0] && js) wrote = v47_write_file_text(out_path, js);
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "exported", number_value((js && (!out_path || !out_path[0] || wrote)) ? 1.0 : 0.0), name);
    gj_dict_set(parser, d, "arena_count", number_value((double)count), name);
    gj_dict_set(parser, d, "bytes", number_value((double)len), name);
    gj_dict_set(parser, d, "path", gj_string(parser, name, out_path ? out_path : ""), name);
    gj_dict_set(parser, d, "js", gj_string(parser, name, js ? js : ""), name);
    if (js) free(js);
    if (out_path) free(out_path);
    return gj_dict(d);
}

Value v51_ub_daily_seed_helper(Parser *parser, Token name, Value date_v) {
    char *ds = (date_v.kind == VALUE_STRING) ? value_to_c_string(parser, date_v) : copy_string("2026-12-11");
    char key[128];
    snprintf(key, sizeof(key), "underbash:%s", ds ? ds : "2026-12-11");
    uint32_t h = 2166136261u;
    for (const unsigned char *p = (const unsigned char *)key; *p; p++) {
        h ^= *p;
        h *= 16777619u;
    }
    static const char *mutators[5] = {
        "Clear Day Breeze", "Solar Wind", "Low Gravity", "Hyper Springs", "TNT Fiesta"
    };
    int arena_idx = (int)(h % 16u) + 1;
    const char *mut = mutators[(h >> 4) % 5u];
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "seed_key", gj_string(parser, name, key), name);
    gj_dict_set(parser, d, "seed", number_value((double)h), name);
    gj_dict_set(parser, d, "daily_arena", number_value((double)arena_idx), name);
    gj_dict_set(parser, d, "mutator", gj_string(parser, name, mut), name);
    if (ds) free(ds);
    return gj_dict(d);
}

Value v51_ub_replay_verify_helper(Parser *parser, Token name, Value rep_v) {
    double claimed = 0.0, wave = 1.0, kills = 0.0, birds = 0.0, tnt = 0.0, boss_hits = 0.0, combo = 1.0;
    int modified = 0, vault_ok = 1;
    if (rep_v.kind == VALUE_DICT && rep_v.dict) {
        claimed = v51_dict_num(rep_v.dict, "score", 0.0);
        wave = v51_dict_num(rep_v.dict, "wave", 1.0);
        kills = v51_dict_num(rep_v.dict, "kills", 0.0);
        birds = v51_dict_num(rep_v.dict, "bird_stomps", 0.0);
        tnt = v51_dict_num(rep_v.dict, "tnt_blasts", 0.0);
        boss_hits = v51_dict_num(rep_v.dict, "boss_hits", 0.0);
        combo = v51_dict_num(rep_v.dict, "max_combo", 1.0);
        if (combo < 1.0) combo = 1.0;
        if (combo > 16.0) combo = 16.0;
        Value vc = gj_dict_get(rep_v.dict, "vault_codes");
        if (vc.kind == VALUE_LIST && vc.list && vc.list->count > 0) {
            modified = 1;
            int sf = 0, rc = 0, tg = 0, ac = 0, cs = 0;
            for (size_t i = 0; i < vc.list->count; i++) {
                if (vc.list->items[i].kind != VALUE_STRING) continue;
                char *cs_str = value_to_c_string(parser, vc.list->items[i]);
                if (!cs_str) continue;
                if (STR_ICMP(cs_str, "SOLARFLARE") == 0) sf++;
                else if (STR_ICMP(cs_str, "RELICCACHE") == 0) rc++;
                else if (STR_ICMP(cs_str, "TINYGEARS") == 0) tg++;
                else if (STR_ICMP(cs_str, "AEGISCORE") == 0) ac++;
                else if (STR_ICMP(cs_str, "CHRONOSKIP") == 0) cs++;
                else vault_ok = 0;
                free(cs_str);
            }
            if (sf > 2 || rc > 2 || tg > 1 || ac > 1 || cs > 1) vault_ok = 0;
        }
    }
    double max_plausible = (kills * 150.0 + birds * 250.0 + tnt * 200.0 + boss_hits * 400.0) * combo + wave * 500.0;
    int valid = (wave >= 1.0 && wave <= 16.0 && claimed >= 0.0 && claimed <= max_plausible && vault_ok) ? 1 : 0;
    char msg[256];
    snprintf(msg, sizeof(msg), "ub:%d:%.0f:%.0f:%.0f:%d", valid, wave, claimed, kills, modified);
    uint8_t mac[32];
    v50_hmac_sha256((const uint8_t *)"underbash-vajra-v51", 19, (const uint8_t *)msg, strlen(msg), mac);
    char sig_hex[65];
    for (int i = 0; i < 32; i++) sprintf(sig_hex + i * 2, "%02x", mac[i]);
    sig_hex[64] = '\0';

    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "valid", number_value((double)valid), name);
    gj_dict_set(parser, d, "modified", number_value((double)modified), name);
    gj_dict_set(parser, d, "vault_valid", number_value((double)vault_ok), name);
    gj_dict_set(parser, d, "max_plausible_score", number_value(max_plausible), name);
    gj_dict_set(parser, d, "tag", gj_string(parser, name, modified ? "[MODIFIED]" : "[PURE]"), name);
    gj_dict_set(parser, d, "signature", gj_string(parser, name, sig_hex), name);
    return gj_dict(d);
}

Value v51_ub_serve_once_helper(Parser *parser, Token name, Value port_v, Value opts_v) {
    int req_port = (port_v.kind == VALUE_NUMBER) ? (int)port_v.number : 0;
    int wait_ms = (opts_v.kind == VALUE_DICT && opts_v.dict) ? (int)v51_dict_num(opts_v.dict, "timeout_ms", 25.0) : 25;
    const char *body =
        "{\"ok\":true,\"runtime\":\"GujaratiLang v5.1.0 (Underbash-Setu)\","
        "\"game\":\"Underbash 3D\",\"arena\":{\"width\":960,\"height\":580},"
        "\"database\":\"GujaratiLang-Kosh\",\"coop\":\"ready\"}";
    int bound = 0, served = 0;
    int ok = v49_http_serve_socket(req_port, body, 1, wait_ms, "application/json", &bound, &served);
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "listening", number_value((double)ok), name);
    gj_dict_set(parser, d, "port", number_value((double)bound), name);
    gj_dict_set(parser, d, "served", number_value((double)served), name);
    gj_dict_set(parser, d, "runtime", gj_string(parser, name, "GujaratiLang v5.1.0 (Underbash-Setu)"), name);
    return gj_dict(d);
}

Value v51_ub_coop_sync_helper(Parser *parser, Token name, Value room_v, Value st_v) {
    char *room = (room_v.kind == VALUE_STRING) ? value_to_c_string(parser, room_v) : copy_string("SKY-01");
    int slot = -1;
    for (int i = 0; i < V51_MAX_UB_ROOMS; i++) {
        if (g_v51_ub_rooms[i].used && room && strcmp(g_v51_ub_rooms[i].room, room) == 0) { slot = i; break; }
    }
    if (slot < 0) {
        for (int i = 0; i < V51_MAX_UB_ROOMS; i++) {
            if (!g_v51_ub_rooms[i].used) { slot = i; break; }
        }
        if (slot < 0) slot = 0;
        memset(&g_v51_ub_rooms[slot], 0, sizeof(V51UbCoopRoom));
        g_v51_ub_rooms[slot].used = 1;
        g_v51_ub_rooms[slot].p1_hp = 3.0;
        g_v51_ub_rooms[slot].p2_hp = 3.0;
        snprintf(g_v51_ub_rooms[slot].room, sizeof(g_v51_ub_rooms[slot].room), "%s", room ? room : "SKY-01");
    }
    V51UbCoopRoom *rm = &g_v51_ub_rooms[slot];
    int player = 1;
    if (st_v.kind == VALUE_DICT && st_v.dict) {
        player = (int)v51_dict_num(st_v.dict, "player", 1.0);
        double px = v51_dict_num(st_v.dict, "x", (player == 2) ? 700.0 : 200.0);
        double py = v51_dict_num(st_v.dict, "y", 500.0);
        double hp = v51_dict_num(st_v.dict, "hp", 3.0);
        if (player == 2) { rm->p2_x = px; rm->p2_y = py; rm->p2_hp = hp; }
        else { rm->p1_x = px; rm->p1_y = py; rm->p1_hp = hp; }
    }
    rm->tick++;
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "room", gj_string(parser, name, rm->room), name);
    gj_dict_set(parser, d, "tick", number_value((double)rm->tick), name);
    gj_dict_set(parser, d, "p1_x", number_value(rm->p1_x), name);
    gj_dict_set(parser, d, "p1_y", number_value(rm->p1_y), name);
    gj_dict_set(parser, d, "p1_hp", number_value(rm->p1_hp), name);
    gj_dict_set(parser, d, "p2_x", number_value(rm->p2_x), name);
    gj_dict_set(parser, d, "p2_y", number_value(rm->p2_y), name);
    gj_dict_set(parser, d, "p2_hp", number_value(rm->p2_hp), name);
    if (room) free(room);
    return gj_dict(d);
}

/* ========================================================================= */
/* === GUJARATILANG v5.2.0: UNDERBASH 3D ONLINE CO-OP & PERSISTENT KOSH  === */
/* ========================================================================= */

#define V52_MAX_UB_USERS 32
#define V52_MAX_UB_SCORES 64
#define V52_MAX_UB_SERVERS 8

typedef struct {
    int used;
    char username[64];
    char token[65];
    int wave;
    int coins;
    int best_score;
    char unlocked_arenas[128];
} V52UbUser;

typedef struct {
    int used;
    char player[64];
    int score;
    int wave;
    char tag[16];
} V52UbScore;

typedef struct {
    int used;
    int stop;
    int port;
    int max_requests;
    int served;
    socket_t listen_sock;
    char db_path[256];
    int thread_active;
#ifdef _WIN32
    HANDLE thread_handle;
#else
    pthread_t thread_id;
#endif
} V52UbServer;

static V52UbUser g_v52_ub_users[V52_MAX_UB_USERS];
static V52UbScore g_v52_ub_scores[V52_MAX_UB_SCORES];
static V52UbServer g_v52_ub_servers[V52_MAX_UB_SERVERS];

static int v52_ub_extract_json_num(const char *json, const char *key, double *out_val) {
    if (!json || !key || !out_val) return 0;
    char pat[128];
    snprintf(pat, sizeof(pat), "\"%s\"", key);
    const char *p = strstr(json, pat);
    if (!p) return 0;
    p = strchr(p + strlen(pat), ':');
    if (!p) return 0;
    p++;
    while (*p == ' ' || *p == '\t') p++;
    if (!(*p == '-' || (*p >= '0' && *p <= '9'))) return 0;
    *out_val = atof(p);
    return 1;
}

static void v52_ub_persist_db(const char *db_path) {
    if (!db_path || !db_path[0]) return;
    size_t cap = 16384;
    char *buf = (char *)malloc(cap);
    if (!buf) return;
    size_t pos = 0;
    pos += (size_t)snprintf(buf + pos, cap - pos, "{\"users\":[");
    int uc = 0;
    for (int i = 0; i < V52_MAX_UB_USERS && pos + 512 < cap; i++) {
        if (!g_v52_ub_users[i].used) continue;
        pos += (size_t)snprintf(buf + pos, cap - pos,
            "%s{\"username\":\"%s\",\"wave\":%d,\"coins\":%d,\"best_score\":%d,\"arenas\":\"%s\"}",
            uc > 0 ? "," : "", g_v52_ub_users[i].username, g_v52_ub_users[i].wave,
            g_v52_ub_users[i].coins, g_v52_ub_users[i].best_score, g_v52_ub_users[i].unlocked_arenas);
        uc++;
    }
    pos += (size_t)snprintf(buf + pos, cap - pos, "],\"leaderboard\":[");
    int sc = 0;
    for (int i = 0; i < V52_MAX_UB_SCORES && pos + 256 < cap; i++) {
        if (!g_v52_ub_scores[i].used) continue;
        pos += (size_t)snprintf(buf + pos, cap - pos,
            "%s{\"player\":\"%s\",\"score\":%d,\"wave\":%d,\"tag\":\"%s\"}",
            sc > 0 ? "," : "", g_v52_ub_scores[i].player, g_v52_ub_scores[i].score,
            g_v52_ub_scores[i].wave, g_v52_ub_scores[i].tag);
        sc++;
    }
    if (pos + 8 < cap) snprintf(buf + pos, cap - pos, "]}");
    v47_write_file_text(db_path, buf);
    free(buf);
}

static V52UbUser *v52_ub_find_or_create_user(const char *uname) {
    const char *u = (uname && uname[0]) ? uname : "aria_p1";
    for (int i = 0; i < V52_MAX_UB_USERS; i++) {
        if (g_v52_ub_users[i].used && strcmp(g_v52_ub_users[i].username, u) == 0) return &g_v52_ub_users[i];
    }
    for (int i = 0; i < V52_MAX_UB_USERS; i++) {
        if (!g_v52_ub_users[i].used) {
            memset(&g_v52_ub_users[i], 0, sizeof(V52UbUser));
            g_v52_ub_users[i].used = 1;
            snprintf(g_v52_ub_users[i].username, sizeof(g_v52_ub_users[i].username), "%s", u);
            g_v52_ub_users[i].wave = 1;
            snprintf(g_v52_ub_users[i].unlocked_arenas, sizeof(g_v52_ub_users[i].unlocked_arenas), "sky_kingdom");
            uint8_t mac[32];
            v50_hmac_sha256((const uint8_t *)"ub-auth-v52", 11, (const uint8_t *)u, strlen(u), mac);
            v50_hex_encode(mac, 32, g_v52_ub_users[i].token);
            return &g_v52_ub_users[i];
        }
    }
    return &g_v52_ub_users[0];
}

static V51UbCoopRoom *v52_ub_sync_room_c(const char *room_name, int player, double px, double py, double hp) {
    const char *rn = (room_name && room_name[0]) ? room_name : "SKY-01";
    int slot = -1;
    for (int i = 0; i < V51_MAX_UB_ROOMS; i++) {
        if (g_v51_ub_rooms[i].used && strcmp(g_v51_ub_rooms[i].room, rn) == 0) { slot = i; break; }
    }
    if (slot < 0) {
        for (int i = 0; i < V51_MAX_UB_ROOMS; i++) {
            if (!g_v51_ub_rooms[i].used) { slot = i; break; }
        }
        if (slot < 0) slot = 0;
        memset(&g_v51_ub_rooms[slot], 0, sizeof(V51UbCoopRoom));
        g_v51_ub_rooms[slot].used = 1;
        g_v51_ub_rooms[slot].p1_x = 200.0; g_v51_ub_rooms[slot].p1_y = 500.0; g_v51_ub_rooms[slot].p1_hp = 3.0;
        g_v51_ub_rooms[slot].p2_x = 700.0; g_v51_ub_rooms[slot].p2_y = 500.0; g_v51_ub_rooms[slot].p2_hp = 3.0;
        snprintf(g_v51_ub_rooms[slot].room, sizeof(g_v51_ub_rooms[slot].room), "%s", rn);
    }
    V51UbCoopRoom *rm = &g_v51_ub_rooms[slot];
    if (player == 2) { rm->p2_x = px; rm->p2_y = py; rm->p2_hp = hp; }
    else if (player == 1) { rm->p1_x = px; rm->p1_y = py; rm->p1_hp = hp; }
    rm->tick++;
    return rm;
}

static int v52_ub_dispatch_http_route(const char *method, const char *path, const char *body,
                                      const char *db_path, char *out_json, size_t out_cap) {
    const char *m = (method && method[0]) ? method : "GET";
    const char *p = (path && path[0]) ? path : "/api/health";
    const char *b = body ? body : "";
    int status = 200;

    if (STR_ICMP(m, "OPTIONS") == 0) {
        snprintf(out_json, out_cap, "{\"ok\":true}");
        return 204;
    }
    if (strncmp(p, "/api/health", 11) == 0 || strcmp(p, "/") == 0) {
        int rcnt = 0, lcnt = 0;
        for (int i = 0; i < V51_MAX_UB_ROOMS; i++) if (g_v51_ub_rooms[i].used) rcnt++;
        for (int i = 0; i < V52_MAX_UB_SCORES; i++) if (g_v52_ub_scores[i].used) lcnt++;
        snprintf(out_json, out_cap,
            "{\"ok\":true,\"runtime\":\"GujaratiLang v5.2.0 (Underbash-Setu)\","
            "\"game\":\"Underbash 3D\",\"arena\":{\"width\":960,\"height\":580},"
            "\"routes\":[\"/api/health\",\"/api/auth/register\",\"/api/auth/login\","
            "\"/api/progress/save\",\"/api/progress/load\",\"/api/leaderboard\",\"/ws/coop\"],"
            "\"rooms_active\":%d,\"leaderboard_count\":%d}",
            rcnt, lcnt);
        return 200;
    }
    if (strncmp(p, "/api/auth/", 10) == 0) {
        char uname[64] = "aria_p1";
        v47_extract_json_string(b, "username", uname, sizeof(uname));
        V52UbUser *u = v52_ub_find_or_create_user(uname);
        v52_ub_persist_db(db_path);
        snprintf(out_json, out_cap,
            "{\"ok\":true,\"action\":\"%s\",\"username\":\"%s\",\"token\":\"%s\",\"wave\":%d,\"coins\":%d}",
            strstr(p, "register") ? "register" : "login", u->username, u->token, u->wave, u->coins);
        return 200;
    }
    if (strncmp(p, "/api/progress/save", 18) == 0) {
        char uname[64] = "aria_p1", arenas[128] = "";
        v47_extract_json_string(b, "username", uname, sizeof(uname));
        V52UbUser *u = v52_ub_find_or_create_user(uname);
        double wv = 0, cn = 0, bs = 0;
        if (v52_ub_extract_json_num(b, "wave", &wv)) u->wave = (int)wv;
        if (v52_ub_extract_json_num(b, "coins", &cn)) u->coins = (int)cn;
        if (v52_ub_extract_json_num(b, "best_score", &bs) && (int)bs > u->best_score) u->best_score = (int)bs;
        if (v47_extract_json_string(b, "arenas", arenas, sizeof(arenas)) && arenas[0]) {
            snprintf(u->unlocked_arenas, sizeof(u->unlocked_arenas), "%s", arenas);
        }
        v52_ub_persist_db(db_path);
        snprintf(out_json, out_cap,
            "{\"ok\":true,\"saved\":true,\"username\":\"%s\",\"wave\":%d,\"coins\":%d,\"best_score\":%d}",
            u->username, u->wave, u->coins, u->best_score);
        return 200;
    }
    if (strncmp(p, "/api/progress/load", 18) == 0) {
        char uname[64] = "aria_p1";
        const char *q = strstr(p, "username=");
        if (q) {
            q += 9;
            size_t k = 0;
            while (*q && *q != '&' && k + 1 < sizeof(uname)) uname[k++] = *q++;
            uname[k] = '\0';
        } else {
            v47_extract_json_string(b, "username", uname, sizeof(uname));
        }
        V52UbUser *u = v52_ub_find_or_create_user(uname);
        snprintf(out_json, out_cap,
            "{\"ok\":true,\"username\":\"%s\",\"wave\":%d,\"coins\":%d,\"best_score\":%d,\"arenas\":\"%s\"}",
            u->username, u->wave, u->coins, u->best_score, u->unlocked_arenas);
        return 200;
    }
    if (strncmp(p, "/api/leaderboard", 16) == 0) {
        if (STR_ICMP(m, "POST") == 0) {
            char pl[64] = "Aria", tag[16] = "[PURE]";
            double sc = 0.0, wv = 1.0;
            v47_extract_json_string(b, "player", pl, sizeof(pl));
            v52_ub_extract_json_num(b, "score", &sc);
            v52_ub_extract_json_num(b, "wave", &wv);
            if (strstr(b, "MODIFIED") != NULL || strstr(b, "vault_codes") != NULL) snprintf(tag, sizeof(tag), "[MODIFIED]");
            int slot = -1;
            for (int i = 0; i < V52_MAX_UB_SCORES; i++) if (!g_v52_ub_scores[i].used) { slot = i; break; }
            if (slot < 0) slot = V52_MAX_UB_SCORES - 1;
            g_v52_ub_scores[slot].used = 1;
            snprintf(g_v52_ub_scores[slot].player, sizeof(g_v52_ub_scores[slot].player), "%s", pl);
            g_v52_ub_scores[slot].score = (int)sc;
            g_v52_ub_scores[slot].wave = (int)wv;
            snprintf(g_v52_ub_scores[slot].tag, sizeof(g_v52_ub_scores[slot].tag), "%s", tag);
            v52_ub_persist_db(db_path);
        }
        /* Sort active entries descending by score */
        for (int i = 0; i < V52_MAX_UB_SCORES; i++) {
            if (!g_v52_ub_scores[i].used) continue;
            for (int j = i + 1; j < V52_MAX_UB_SCORES; j++) {
                if (!g_v52_ub_scores[j].used) continue;
                if (g_v52_ub_scores[j].score > g_v52_ub_scores[i].score) {
                    V52UbScore tmp = g_v52_ub_scores[i];
                    g_v52_ub_scores[i] = g_v52_ub_scores[j];
                    g_v52_ub_scores[j] = tmp;
                }
            }
        }
        size_t pos = 0;
        int cnt = 0;
        pos += (size_t)snprintf(out_json + pos, out_cap - pos, "{\"ok\":true,\"entries\":[");
        for (int i = 0; i < V52_MAX_UB_SCORES && pos + 160 < out_cap; i++) {
            if (!g_v52_ub_scores[i].used) continue;
            pos += (size_t)snprintf(out_json + pos, out_cap - pos,
                "%s{\"rank\":%d,\"player\":\"%s\",\"score\":%d,\"wave\":%d,\"tag\":\"%s\"}",
                cnt > 0 ? "," : "", cnt + 1, g_v52_ub_scores[i].player,
                g_v52_ub_scores[i].score, g_v52_ub_scores[i].wave, g_v52_ub_scores[i].tag);
            cnt++;
        }
        snprintf(out_json + pos, out_cap - pos, "],\"count\":%d}", cnt);
        return 200;
    }
    if (strncmp(p, "/api/coop/", 10) == 0) {
        char room[32] = "SKY-01";
        double pl = 1.0, px = 200.0, py = 500.0, hp = 3.0;
        v47_extract_json_string(b, "room", room, sizeof(room));
        v52_ub_extract_json_num(b, "player", &pl);
        v52_ub_extract_json_num(b, "x", &px);
        v52_ub_extract_json_num(b, "y", &py);
        v52_ub_extract_json_num(b, "hp", &hp);
        V51UbCoopRoom *rm = v52_ub_sync_room_c(room, STR_ICMP(m, "POST") == 0 ? (int)pl : 0, px, py, hp);
        snprintf(out_json, out_cap,
            "{\"ok\":true,\"room\":\"%s\",\"tick\":%lu,"
            "\"p1\":{\"name\":\"Aria\",\"x\":%.1f,\"y\":%.1f,\"hp\":%.1f},"
            "\"p2\":{\"name\":\"Kael\",\"x\":%.1f,\"y\":%.1f,\"hp\":%.1f}}",
            rm->room, rm->tick, rm->p1_x, rm->p1_y, rm->p1_hp, rm->p2_x, rm->p2_y, rm->p2_hp);
        return 200;
    }
    if (strncmp(p, "/levels.json", 12) == 0) {
        snprintf(out_json, out_cap,
            "{\"width\":960,\"height\":580,\"arenas\":[{\"id\":\"sky_kingdom\",\"name\":\"Sky Kingdom\",\"gravity\":1380}]}");
        return 200;
    }
    status = 404;
    snprintf(out_json, out_cap, "{\"ok\":false,\"error\":\"route_not_found\",\"path\":\"%s\"}", p);
    return status;
}

static void v52_ub_handle_ws_coop(socket_t cli, const char *req_buf, size_t req_len) {
    if (!v52_ws_server_handshake(cli, req_buf, req_len)) return;
    for (int frames = 0; frames < 32; frames++) {
        int op = 0;
        uint8_t *data = NULL;
        size_t dlen = 0;
        if (!v52_ws_recv_raw(cli, 500, &op, &data, &dlen)) break;
        if (op == 0x8) {
            v52_ws_send_raw(cli, 0x8, 0, data, dlen);
            free(data);
            break;
        }
        const char *msg = data ? (const char *)data : "";
        char room[32] = "SKY-01";
        double pl = 1.0, px = 200.0, py = 500.0, hp = 3.0;
        v47_extract_json_string(msg, "room", room, sizeof(room));
        v52_ub_extract_json_num(msg, "player", &pl);
        v52_ub_extract_json_num(msg, "x", &px);
        v52_ub_extract_json_num(msg, "y", &py);
        v52_ub_extract_json_num(msg, "hp", &hp);
        V51UbCoopRoom *rm = v52_ub_sync_room_c(room, (int)pl, px, py, hp);
        char reply[512];
        snprintf(reply, sizeof(reply),
            "{\"type\":\"coop_sync\",\"room\":\"%s\",\"tick\":%lu,"
            "\"p1\":{\"name\":\"Aria\",\"x\":%.1f,\"y\":%.1f,\"hp\":%.1f},"
            "\"p2\":{\"name\":\"Kael\",\"x\":%.1f,\"y\":%.1f,\"hp\":%.1f}}",
            rm->room, rm->tick, rm->p1_x, rm->p1_y, rm->p1_hp, rm->p2_x, rm->p2_y, rm->p2_hp);
        v52_ws_send_raw(cli, 0x1, 0, reply, strlen(reply));
        free(data);
    }
}

static void v52_ub_serve_loop(V52UbServer *srv, int timeout_ms) {
    while (!srv->stop && (srv->max_requests <= 0 || srv->served < srv->max_requests)) {
        if (timeout_ms >= 0) {
            fd_set rfds;
            FD_ZERO(&rfds);
            FD_SET(srv->listen_sock, &rfds);
            struct timeval tv;
            tv.tv_sec = timeout_ms / 1000;
            tv.tv_usec = (timeout_ms % 1000) * 1000;
            if (select((int)srv->listen_sock + 1, &rfds, NULL, NULL, &tv) <= 0) {
                if (!srv->thread_active) break;
                continue;
            }
        }
        socket_t cli = accept(srv->listen_sock, NULL, NULL);
        if (IS_INVALID_SOCKET(cli)) break;
        char req[4096];
        size_t total = 0;
        while (total + 1 < sizeof(req)) {
            fd_set rfds;
            FD_ZERO(&rfds);
            FD_SET(cli, &rfds);
            struct timeval tv; tv.tv_sec = 0; tv.tv_usec = 200000;
            if (select((int)cli + 1, &rfds, NULL, NULL, &tv) <= 0) break;
#ifdef _WIN32
            int n = recv(cli, req + total, (int)(sizeof(req) - 1 - total), 0);
#else
            ssize_t n = recv(cli, req + total, sizeof(req) - 1 - total, 0);
#endif
            if (n <= 0) break;
            total += (size_t)n;
            req[total] = '\0';
            if (strstr(req, "\r\n\r\n") != NULL) break;
        }
        req[total] = '\0';
        char method[16] = "GET", path[256] = "/api/health";
        if (sscanf(req, "%15s %255s", method, path) < 1) {
            snprintf(method, sizeof(method), "GET");
            snprintf(path, sizeof(path), "/api/health");
        }
        char upg[64] = "";
        if (v52_extract_http_header(req, "Upgrade", upg, sizeof(upg)) && STR_ICMP(upg, "websocket") == 0) {
            v52_ub_handle_ws_coop(cli, req, total);
        } else {
            const char *hdr_end = strstr(req, "\r\n\r\n");
            const char *body = hdr_end ? (hdr_end + 4) : "";
            char resp_json[8192];
            int code = v52_ub_dispatch_http_route(method, path, body, srv->db_path, resp_json, sizeof(resp_json));
            char hdr[512];
            int hlen = snprintf(hdr, sizeof(hdr),
                "HTTP/1.1 %d %s\r\n"
                "Content-Type: application/json; charset=utf-8\r\n"
                "Access-Control-Allow-Origin: *\r\n"
                "Access-Control-Allow-Methods: GET, POST, PUT, DELETE, OPTIONS\r\n"
                "Access-Control-Allow-Headers: *\r\n"
                "Content-Length: %zu\r\n"
                "Connection: close\r\n\r\n",
                code, code == 200 ? "OK" : (code == 204 ? "No Content" : "Not Found"), strlen(resp_json));
#ifdef _WIN32
            if (hlen > 0) send(cli, hdr, hlen, 0);
            if (code != 204) send(cli, resp_json, (int)strlen(resp_json), 0);
#else
            if (hlen > 0) send(cli, hdr, (size_t)hlen, 0);
            if (code != 204) send(cli, resp_json, strlen(resp_json), 0);
#endif
        }
        CLOSE_SOCKET(cli);
        srv->served++;
    }
}

#ifdef _WIN32
static unsigned __stdcall v52_ub_worker_thread(void *arg) {
    v52_ub_serve_loop((V52UbServer *)arg, 50);
    return 0;
}
#else
static void *v52_ub_worker_thread(void *arg) {
    v52_ub_serve_loop((V52UbServer *)arg, 50);
    return NULL;
}
#endif

static Value v52_ub_serve_multi_helper(Parser *parser, Token name, Value port_v, Value opts_v) {
    v49_ensure_wsa();
    int req_port = (port_v.kind == VALUE_NUMBER && port_v.number >= 0.0) ? (int)port_v.number : 0;
    int max_req = 16;
    int timeout_ms = 25;
    int async_mode = 0;
    char db_path[256] = "";
    if (opts_v.kind == VALUE_DICT && opts_v.dict) {
        max_req = (int)v51_dict_num(opts_v.dict, "max_requests", 16.0);
        timeout_ms = (int)v51_dict_num(opts_v.dict, "timeout_ms", 25.0);
        if (v51_dict_num(opts_v.dict, "async", 0.0) != 0.0) async_mode = 1;
        Value dv = gj_dict_get(opts_v.dict, "db_path");
        if (dv.kind == VALUE_STRING) {
            char *ds = value_to_c_string(parser, dv);
            if (ds) { snprintf(db_path, sizeof(db_path), "%s", ds); free(ds); }
        }
    }
    socket_t srv_sock = socket(AF_INET, SOCK_STREAM, 0);
    int listening = 0, bound_port = req_port, slot = -1, served = 0;
    if (!IS_INVALID_SOCKET(srv_sock)) {
        int opt = 1;
        setsockopt(srv_sock, SOL_SOCKET, SO_REUSEADDR, (const char *)&opt, sizeof(opt));
        struct sockaddr_in addr;
        memset(&addr, 0, sizeof(addr));
        addr.sin_family = AF_INET;
        addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
        addr.sin_port = htons((uint16_t)req_port);
        if (bind(srv_sock, (struct sockaddr *)&addr, sizeof(addr)) == 0 && listen(srv_sock, 16) == 0) {
            struct sockaddr_in actual;
            socklen_t alen = (socklen_t)sizeof(actual);
            if (getsockname(srv_sock, (struct sockaddr *)&actual, &alen) == 0) bound_port = (int)ntohs(actual.sin_port);
            for (int i = 0; i < V52_MAX_UB_SERVERS; i++) {
                if (!g_v52_ub_servers[i].used) { slot = i; break; }
            }
            if (slot < 0) slot = 0;
            memset(&g_v52_ub_servers[slot], 0, sizeof(V52UbServer));
            g_v52_ub_servers[slot].used = 1;
            g_v52_ub_servers[slot].port = bound_port;
            g_v52_ub_servers[slot].max_requests = max_req;
            g_v52_ub_servers[slot].listen_sock = srv_sock;
            snprintf(g_v52_ub_servers[slot].db_path, sizeof(g_v52_ub_servers[slot].db_path), "%s", db_path);
            listening = 1;
            if (async_mode) {
                g_v52_ub_servers[slot].thread_active = 1;
#ifdef _WIN32
                uintptr_t th = _beginthreadex(NULL, 0, v52_ub_worker_thread, &g_v52_ub_servers[slot], 0, NULL);
                if (th) g_v52_ub_servers[slot].thread_handle = (HANDLE)th;
                else g_v52_ub_servers[slot].thread_active = 0;
#else
                if (pthread_create(&g_v52_ub_servers[slot].thread_id, NULL, v52_ub_worker_thread, &g_v52_ub_servers[slot]) != 0) {
                    g_v52_ub_servers[slot].thread_active = 0;
                }
#endif
            } else {
                v52_ub_serve_loop(&g_v52_ub_servers[slot], timeout_ms);
                served = g_v52_ub_servers[slot].served;
                CLOSE_SOCKET(srv_sock);
                g_v52_ub_servers[slot].used = 0;
            }
        } else {
            CLOSE_SOCKET(srv_sock);
        }
    }
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "__type__", gj_string(parser, name, "ub_server"), name);
    gj_dict_set(parser, d, "handle", number_value((double)(slot >= 0 ? slot : 0)), name);
    gj_dict_set(parser, d, "listening", number_value((double)listening), name);
    gj_dict_set(parser, d, "port", number_value((double)bound_port), name);
    gj_dict_set(parser, d, "served", number_value((double)served), name);
    gj_dict_set(parser, d, "routes", number_value(7.0), name);
    gj_dict_set(parser, d, "ws_path", gj_string(parser, name, "/ws/coop"), name);
    return gj_dict(d);
}

static Value v52_ub_server_stop_helper(Parser *parser, Token name, Value srv_v) {
    (void)parser; (void)name;
    int id = v51_extract_handle(srv_v, -1);
    int stopped = 0;
    if (id >= 0 && id < V52_MAX_UB_SERVERS && g_v52_ub_servers[id].used) {
        V52UbServer *srv = &g_v52_ub_servers[id];
        srv->stop = 1;
        if (!IS_INVALID_SOCKET(srv->listen_sock)) {
            CLOSE_SOCKET(srv->listen_sock);
            srv->listen_sock = (socket_t)-1;
        }
        if (srv->thread_active) {
#ifdef _WIN32
            WaitForSingleObject(srv->thread_handle, 1000);
            CloseHandle(srv->thread_handle);
#else
            pthread_join(srv->thread_id, NULL);
#endif
            srv->thread_active = 0;
        }
        srv->used = 0;
        stopped = 1;
    }
    return number_value((double)stopped);
}

static Value v52_ub_backend_dispatch_helper(Parser *parser, Token name, Value method_v, Value path_v, Value body_v, Value db_v) {
    char *m = (method_v.kind == VALUE_STRING) ? value_to_c_string(parser, method_v) : copy_string("GET");
    char *p = (path_v.kind == VALUE_STRING) ? value_to_c_string(parser, path_v) : copy_string("/api/health");
    char *b = (body_v.kind == VALUE_STRING) ? value_to_c_string(parser, body_v) : copy_string("");
    char *db = (db_v.kind == VALUE_STRING) ? value_to_c_string(parser, db_v) : copy_string("");
    char out_json[8192];
    int status = v52_ub_dispatch_http_route(m, p, b, db, out_json, sizeof(out_json));
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "status", number_value((double)status), name);
    gj_dict_set(parser, d, "ok", number_value((status >= 200 && status < 300) ? 1.0 : 0.0), name);
    gj_dict_set(parser, d, "body", gj_string(parser, name, out_json), name);
    if (m) free(m);
    if (p) free(p);
    if (b) free(b);
    if (db) free(db);
    return gj_dict(d);
}

static Value v52_ub_studio_export_helper(Parser *parser, Token name, Value opts_v, Value out_v) {
    char title[128] = "Underbash 3D Arena Studio";
    char arena_id[64] = "sky_kingdom";
    if (opts_v.kind == VALUE_DICT && opts_v.dict) {
        Value tv = gj_dict_get(opts_v.dict, "title");
        if (tv.kind == VALUE_STRING) {
            char *ts = value_to_c_string(parser, tv);
            if (ts) { snprintf(title, sizeof(title), "%s", ts); free(ts); }
        }
        Value av = gj_dict_get(opts_v.dict, "id");
        if (av.kind == VALUE_STRING) {
            char *as = value_to_c_string(parser, av);
            if (as) { snprintf(arena_id, sizeof(arena_id), "%s", as); free(as); }
        }
    }
    char *out_path = (out_v.kind == VALUE_STRING) ? value_to_c_string(parser, out_v) : NULL;
    char *html = (char *)malloc(12288);
    int exported = 0;
    size_t bytes = 0;
    if (html) {
        snprintf(html, 12288,
            "<!DOCTYPE html><html><head><meta charset='utf-8'><title>%s</title>"
            "<style>body{margin:0;background:#0d1321;color:#f0f4ff;font-family:system-ui,sans-serif;display:flex;flex-direction:column;align-items:center;padding:16px}"
            "canvas{border:2px solid #3898f8;border-radius:10px;background:linear-gradient(#3898f8,#8bd3ff,#d9f3ff);cursor:crosshair}"
            ".bar{display:flex;gap:8px;margin:10px 0}button,select{padding:6px 12px;border-radius:6px;border:1px solid #3898f8;background:#1a2238;color:#fff}"
            "textarea{width:960px;height:140px;background:#111726;color:#92e0ab;border:1px solid #2b3856;border-radius:8px;padding:8px;font-family:monospace}</style></head>"
            "<body><h2>%s — 960x580 Visual Editor</h2>"
            "<div class='bar'><select id='ptype'><option value='brass'>Brass</option><option value='iron'>Iron</option><option value='spring'>Spring</option><option value='ice'>Ice</option><option value='tnt'>TNT</option></select>"
            "<button onclick='exportJS()'>Export levels.js</button><button onclick='resetArena()'>Reset</button></div>"
            "<canvas id='c' width='960' height='580'></canvas>"
            "<textarea id='out' readonly></textarea>"
            "<script>const cv=document.getElementById('c'),ctx=cv.getContext('2d');"
            "let plats=[{x:0,y:540,w:960,h:24,type:'iron'},{x:120,y:410,w:240,h:20,type:'brass'},{x:600,y:410,w:240,h:20,type:'brass'},{x:454,y:526,w:52,h:14,type:'spring',boost:860}];"
            "function draw(){ctx.clearRect(0,0,960,580);plats.forEach(p=>{ctx.fillStyle=p.type==='spring'?'#ff5252':(p.type==='iron'?'#4a5568':'#d69e2e');ctx.fillRect(p.x,p.y,p.w,p.h);});"
            "ctx.fillStyle='#10b981';ctx.fillRect(190,496,24,44);ctx.fillStyle='#f59e0b';ctx.fillRect(720,496,24,44);}"
            "cv.onclick=e=>{const r=cv.getBoundingClientRect();plats.push({x:Math.round(e.clientX-r.left-70),y:Math.round(e.clientY-r.top-10),w:140,h:20,type:document.getElementById('ptype').value});draw();exportJS();};"
            "function resetArena(){plats=plats.slice(0,4);draw();exportJS();}"
            "function exportJS(){document.getElementById('out').value='const ARENAS = '+JSON.stringify([{id:'%s',width:960,height:580,platforms:plats}],null,2)+';';}"
            "draw();exportJS();</script></body></html>",
            title, title, arena_id);
        bytes = strlen(html);
        if (out_path && out_path[0]) exported = v47_write_file_text(out_path, html);
        else exported = 1;
    }
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "exported", number_value((double)exported), name);
    gj_dict_set(parser, d, "width", number_value(960.0), name);
    gj_dict_set(parser, d, "height", number_value(580.0), name);
    gj_dict_set(parser, d, "bytes", number_value((double)bytes), name);
    gj_dict_set(parser, d, "path", gj_string(parser, name, out_path ? out_path : ""), name);
    gj_dict_set(parser, d, "html", gj_string(parser, name, html ? html : ""), name);
    if (html) free(html);
    if (out_path) free(out_path);
    return gj_dict(d);
}

int run_cli_underbash_serve(int port, int listen_mode, int once_mode) {
    int p = (port > 0) ? port : 4900;
    printf("[Underbash-Setu v5.1.0] Arcade Runtime -> http://127.0.0.1:%d (/api/health)\n", p);
    if (listen_mode || once_mode) {
        v49_ensure_wsa();
        socket_t srv_sock = socket(AF_INET, SOCK_STREAM, 0);
        if (!IS_INVALID_SOCKET(srv_sock)) {
            int opt = 1;
            setsockopt(srv_sock, SOL_SOCKET, SO_REUSEADDR, (const char *)&opt, sizeof(opt));
            struct sockaddr_in addr;
            memset(&addr, 0, sizeof(addr));
            addr.sin_family = AF_INET;
            addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
            addr.sin_port = htons((uint16_t)p);
            if (bind(srv_sock, (struct sockaddr *)&addr, sizeof(addr)) == 0 && listen(srv_sock, 16) == 0) {
                V52UbServer tmp;
                memset(&tmp, 0, sizeof(tmp));
                tmp.used = 1;
                tmp.port = p;
                tmp.max_requests = once_mode ? 1 : 0;
                tmp.listen_sock = srv_sock;
                v52_ub_serve_loop(&tmp, once_mode ? 25 : -1);
            }
            CLOSE_SOCKET(srv_sock);
        }
    }
    return EXIT_SUCCESS;
}

int run_cli_underbash_studio(const char *out_html) {
    const char *op = (out_html && out_html[0]) ? out_html : "underbash_studio.html";
    Parser dp; Environment de; StringStorage dss; FunctionTable dft; ClassTable dct; ModuleStorage dms;
    memset(&dp, 0, sizeof(dp)); memset(&de, 0, sizeof(de)); memset(&dss, 0, sizeof(dss));
    memset(&dft, 0, sizeof(dft)); memset(&dct, 0, sizeof(dct)); memset(&dms, 0, sizeof(dms));
    dp.environment = &de; dp.globals = &de; dp.string_storage = &dss;
    dp.function_table = &dft; dp.class_table = &dct; dp.modules = &dms;
    Token tok = make_token(TOKEN_IDENTIFIER, 1, 1);
    Value r = v52_ub_studio_export_helper(&dp, tok, null_value(), gj_string(&dp, tok, op));
    int ok = (gj_dict_get(r.dict, "exported").number != 0.0);
    printf("[Underbash Studio v5.2.0] Arena Editor -> %s (%s)\n", op, ok ? "ready" : "failed");
    while (dss.count > 0) free(dss.items[--dss.count]);
    free(dss.items);
    while (dss.list_count > 0) { List *l = dss.lists[--dss.list_count]; free(l->items); free(l); }
    free(dss.lists);
    while (dss.dict_count > 0) {
        Dict *d = dss.dicts[--dss.dict_count];
        if (d) { for (size_t i = 0; i < d->count; i++) free(d->entries[i].key); free(d->entries); free(d); }
    }
    free(dss.dicts);
    return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}

Value parse_v520_underbash_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled) {
    if (token_matches(parser, name, "ub_serve_multi") || token_matches(parser, name, "underbash_multi_seva") || token_matches(parser, name, "અંડરબેશ_મલ્ટિ_સેવા")) {
        *handled = 1; if (execute) return v52_ub_serve_multi_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "ub_server_stop") || token_matches(parser, name, "underbash_seva_bandh") || token_matches(parser, name, "અંડરબેશ_સેવા_બંધ")) {
        *handled = 1; if (execute) return v52_ub_server_stop_helper(parser, name, argument_count > 0 ? arguments[0] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "ub_backend_dispatch") || token_matches(parser, name, "underbash_backend_vinanti") || token_matches(parser, name, "અંડરબેશ_બેકએન્ડ_વિનંતી")) {
        *handled = 1; if (execute) return v52_ub_backend_dispatch_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value(), argument_count > 2 ? arguments[2] : null_value(), argument_count > 3 ? arguments[3] : null_value()); return null_value();
    }
    if (token_matches(parser, name, "ub_studio_export") || token_matches(parser, name, "underbash_studio_nikas") || token_matches(parser, name, "અંડરબેશ_સ્ટુડિયો_નિકાસ")) {
        *handled = 1; if (execute) return v52_ub_studio_export_helper(parser, name, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value()); return null_value();
    }
    return null_value();
}

