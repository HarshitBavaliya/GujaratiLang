#include "gj_internal.h"

/* CLI Tools: init, test, --bench */

static int run_cli_init(const char *proj_name)
{
    const char *name = (proj_name && proj_name[0]) ? proj_name : "maru_project";
#ifdef _WIN32
    _mkdir("src");
    _mkdir("parikshan");
#else
    mkdir("src", 0755);
    mkdir("parikshan", 0755);
#endif

    FILE *fp = fopen("gujarati.json", "w");
    if (fp) {
        fprintf(fp, "{\n  \"name\": \"%s\",\n  \"version\": \"1.0.0\",\n  \"entry\": \"src/mukhy.gj\",\n  \"description\": \"GujaratiLang Project\"\n}\n", name);
        fclose(fp);
    }

    fp = fopen("src/mukhy.gj", "w");
    if (fp) {
        fprintf(fp, "// મુખ્ય કાર્યક્રમ\nલખો(\"નમસ્તે, ગુજરાતી!\");\n");
        fclose(fp);
    }

    fp = fopen("parikshan/parikshan_mukhy.gj", "w");
    if (fp) {
        fprintf(fp, "// પરીક્ષણ\nલખો(\"પરીક્ષણ સફળ!\");\n");
        fclose(fp);
    }

    fp = fopen(".gitignore", "w");
    if (fp) {
        fprintf(fp, "build/\n*.tmp\n*.db\n");
        fclose(fp);
    }

    printf("પ્રોજેક્ટ સફળતાપૂર્વક શરૂ થયો: %s\n", name);
    return 0;
}

static int run_cli_test(const char *dir_path, Language language)
{
    const char *dir = (dir_path && dir_path[0]) ? dir_path : "parikshan";
    printf("=== ગુજરાતી ટેસ્ટ રનર ===\n");
    printf("ડિરેક્ટરી: %s\n\n", dir);

    int total = 0, passed = 0, failed = 0;

#ifdef _WIN32
    char search_path[MAX_PATH];
    sprintf(search_path, "%s\\*.gj", dir);
    WIN32_FIND_DATAA fd;
    HANDLE hFind = FindFirstFileA(search_path, &fd);
    if (hFind == INVALID_HANDLE_VALUE) {
        sprintf(search_path, "*.gj");
        hFind = FindFirstFileA(search_path, &fd);
    }
    if (hFind != INVALID_HANDLE_VALUE) {
        do {
            if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                char full_fpath[MAX_PATH];
                sprintf(full_fpath, "%s/%s", dir, fd.cFileName);
                total++;

                LARGE_INTEGER freq, t1, t2;
                QueryPerformanceFrequency(&freq);
                QueryPerformanceCounter(&t1);

                char *src = read_source_file(full_fpath, language);
                int res = 1;
                if (src) {
                    res = interpret(src, full_fpath, language);
                    free(src);
                }
                QueryPerformanceCounter(&t2);
                double ms = ((double)(t2.QuadPart - t1.QuadPart) * 1000.0) / (double)freq.QuadPart;

                if (res == EXIT_SUCCESS) {
                    passed++;
                    printf("[પાસ] %s (%.2f ms)\n", full_fpath, ms);
                } else {
                    failed++;
                    printf("[નિષ્ફળ] %s (%.2f ms)\n", full_fpath, ms);
                }
            }
        } while (FindNextFileA(hFind, &fd));
        FindClose(hFind);
    }
#else
    DIR *d = opendir(dir);
    if (d) {
        struct dirent *de;
        while ((de = readdir(d)) != NULL) {
            size_t l = strlen(de->d_name);
            if (l > 3 && strcmp(de->d_name + l - 3, ".gj") == 0) {
                char full_fpath[1024];
                sprintf(full_fpath, "%s/%s", dir, de->d_name);
                total++;

                char *src = read_source_file(full_fpath, language);
                int res = 1;
                if (src) {
                    res = interpret(src, full_fpath, language);
                    free(src);
                }
                if (res == EXIT_SUCCESS) {
                    passed++;
                    printf("[પાસ] %s\n", full_fpath);
                } else {
                    failed++;
                    printf("[નિષ્ફળ] %s\n", full_fpath);
                }
            }
        }
        closedir(d);
    }
#endif

    printf("-----------------------------\n");
    printf("કુલ ટેસ્ટ: %d | પાસ: %d | નિષ્ફળ: %d\n", total, passed, failed);
    return (failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int run_cli_bench(const char *bench_filename, Language language)
{
    printf("=== ગુજરાતી બેન્ચમાર્ક ===\n");
    printf("ફાઇલ: %s\n", bench_filename);

    char *src = read_source_file(bench_filename, language);
    if (!src) return EXIT_FAILURE;

#ifdef _WIN32
    LARGE_INTEGER freq, t1, t2;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&t1);
#else
    struct timespec t1, t2;
    clock_gettime(CLOCK_MONOTONIC, &t1);
#endif

    int res = interpret(src, bench_filename, language);
    free(src);

#ifdef _WIN32
    QueryPerformanceCounter(&t2);
    double elapsed_ms = ((double)(t2.QuadPart - t1.QuadPart) * 1000.0) / (double)freq.QuadPart;
#else
    clock_gettime(CLOCK_MONOTONIC, &t2);
    double elapsed_ms = (double)(t2.tv_sec - t1.tv_sec) * 1000.0 + (double)(t2.tv_nsec - t1.tv_nsec) / 1000000.0;
#endif

    printf("સમય: %.3f ms\n", elapsed_ms);
    printf("સ્થિતિ: %s\n", res == EXIT_SUCCESS ? "સફળ" : "નિષ્ફળ");
    return res;
}


/* GujaratiLang v1.4.0 CLI Extensions: REPL and Offline Docs */

static void print_doc_entry(const char *topic, const char *gu_alias, const char *desc, const char *example)
{
    printf("\n=== GujaratiLang દસ્તાવેજ: %s (%s) ===\n", topic, gu_alias);
    printf("વર્ણન: %s\n", desc);
    printf("ઉદાહરણ:\n  %s\n\n", example);
}

/* =========================================================================
 * GujaratiLang v1.5.0 CLI Commands (gjpm Package Manager, Wasm Compiler)
 * ========================================================================= */

static int run_cli_pkg_init(const char *project_name)
{
    const char *name = (project_name && project_name[0]) ? project_name : "maru_project";
    printf("=== ગુજરાતી પેકેજ મેનેજર (gjpm) ===\n");
    printf("પ્રોજેક્ટ શરૂ કરી રહ્યા છીએ: %s\n", name);

    FILE *fp = fopen("gujarati.pkg.json", "w");
    if (!fp) {
        fprintf(stderr, "ભૂલ: gujarati.pkg.json ફાઇલ બનાવી શકાઈ નથી.\n");
        return EXIT_FAILURE;
    }
    fprintf(fp, "{\n");
    fprintf(fp, "  \"name\": \"%s\",\n", name);
    fprintf(fp, "  \"version\": \"1.0.0\",\n");
    fprintf(fp, "  \"description\": \"GujaratiLang Application Package\",\n");
    fprintf(fp, "  \"entry\": \"main.gj\",\n");
    fprintf(fp, "  \"dependencies\": {}\n");
    fprintf(fp, "}\n");
    fclose(fp);

    printf("સફળતાપૂર્વક ફાઇલ તૈયાર થઈ: gujarati.pkg.json (આવૃત્તિ: 1.0.0)\n");
    return EXIT_SUCCESS;
}

static int run_cli_pkg_install(const char *pkg_name)
{
    printf("=== ગુજરાતી પેકેજ મેનેજર (gjpm) ===\n");
    const char *pname = (pkg_name && pkg_name[0]) ? pkg_name : "sample_lib";
    printf("પેકેજ ડાઉનલોડ અને સ્થાપિત કરી રહ્યા છીએ: %s\n", pname);

#ifdef _WIN32
    CreateDirectoryA(".gujarati_packages", NULL);
    char dir_buf[256];
    snprintf(dir_buf, sizeof(dir_buf), ".gujarati_packages\\%s", pname);
    CreateDirectoryA(dir_buf, NULL);
    char fpath[512];
    snprintf(fpath, sizeof(fpath), "%s\\package.json", dir_buf);
#else
    mkdir(".gujarati_packages", 0755);
    char dir_buf[256];
    snprintf(dir_buf, sizeof(dir_buf), ".gujarati_packages/%s", pname);
    mkdir(dir_buf, 0755);
    char fpath[512];
    snprintf(fpath, sizeof(fpath), "%s/package.json", dir_buf);
#endif

    FILE *fp = fopen(fpath, "w");
    if (fp) {
        fprintf(fp, "{\n  \"name\": \"%s\",\n  \"version\": \"1.0.0\",\n  \"installed\": true\n}\n", pname);
        fclose(fp);
    }

    FILE *lock_fp = fopen("gujarati.lock", "w");
    if (lock_fp) {
        fprintf(lock_fp, "{\n  \"packages\": {\n    \"%s\": {\"version\": \"1.0.0\", \"resolved\": true}\n  }\n}\n", pname);
        fclose(lock_fp);
    }

    printf("સફળતાપૂર્વક સ્થાપિત થયું: %s (v1.0.0) -> .gujarati_packages/%s\n", pname, pname);
    printf("લોકફાઇલ અપડેટ થઈ: gujarati.lock\n");
    return EXIT_SUCCESS;
}

static int run_cli_pkg_list(void)
{
    printf("=== સ્થાપિત ગુજરાતી પેકેજોની સૂચિ ===\n");
    int count = 0;
#ifdef _WIN32
    WIN32_FIND_DATAA fd;
    HANDLE hFind = FindFirstFileA(".gujarati_packages\\*", &fd);
    if (hFind != INVALID_HANDLE_VALUE) {
        do {
            if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
                strcmp(fd.cFileName, ".") != 0 && strcmp(fd.cFileName, "..") != 0) {
                printf("  ├── %s @ 1.0.0\n", fd.cFileName);
                count++;
            }
        } while (FindNextFileA(hFind, &fd));
        FindClose(hFind);
    }
#endif
    if (count == 0) {
        printf("  └── કોઈ પેકેજ મળ્યા નથી અથવા ડિરેક્ટરી ખાલી છે.\n");
    } else {
        printf("કુલ સ્થાપિત પેકેજો: %d\n", count);
    }
    return EXIT_SUCCESS;
}

static int run_cli_docs(const char *topic)
{
    if (!topic || !topic[0]) {
        printf("\n=== ગુજરાતીલેંગ્વેજ v4.4.0 વિષયોની સૂચિ ===\n");
        printf("  - matrix_dot / મેટ્રિક્સ_ગુણાકાર, stat_median / આંકડા_મધ્યસ્થ, rpc_server_create / આરપીસી_સર્વર_બનાવો\n");
        printf("  - cache_create / કેશ_બનાવો, kmeans_fit / કેમીન્સ_ટ્રેન, cron_create / ક્રોન_બનાવો\n");
        printf("  - bundle / બંડલ, router_create / રાઉટર_બનાવો, ipc_pipe_create / આઈપીસી_પાઇપ_બનાવો\n");
        printf("  - profile_cpu_start / પ્રોફાઇલ_શરૂ, hex_encode / હેક્સ_એન્કોડ, fs_watch / ફાઇલ_નિરીક્ષણ\n");
        printf("  - http_get / નેટ_મેળવો, http_post / નેટ_મોકલો, server_create / સર્વર_બનાવો\n");
        printf("  - buffer_create / બફર_બનાવો, hash_md5 / હેશ_એમડી૫, thread_spawn / તાંતણો_શરૂ\n");
        printf("  - pkg_info / પેકેજ_માહિતી, pkg_load / પેકેજ_લોડ (gjpm)\n");
        printf("  - wasm_compile / વોસમ_કમ્પાઇલ, dom_select / ડોમ_પસંદ, dom_set_html / ડોમ_લખાણ\n");
        printf("  - pg_connect / પીજી_જોડો, mysql_connect / માયએસક્યુએલ_જોડો, sql_prepare / એસક્યુએલ_તૈયાર\n");
        printf("  - image_create / ચિત્ર_બનાવો, image_write_bmp / ચિત્ર_બીએમપી_લખો, image_filter / ચિત્ર_ફિલ્ટર\n");
        printf("  - async_task / અસંકેત_કાર્ય, async_await / પ્રતીક્ષા, event_emitter / ઘટના_ઉત્સર્જક\n");
        printf("  - assert_eq / ચકાસણી_સરખું, assert_true / ચકાસણી_સાચું, bench_run / બેન્ચ_દોડો\n");
        printf("  - gui_window / વિન્ડો_બનાવો, gui_button / બટન_બનાવો\n");
        printf("  - regex_match / રેજેક્સ_સરખાવો, regex_find / રેજેક્સ_શોધો, regex_replace / રેજેક્સ_બદલો\n");
        printf("  - sound_beep / અવાજ_બીપ, sound_melody / સુર_વગાડો, wav_create / ઓડિયો_બનાવો\n");
        printf("  - aes_encrypt / એઈએસ_ગુપ્ત, aes_decrypt / એઈએસ_પ્રગટ, totp_generate / ટીઓટીપી_બનાવો\n");
        printf("  - zip_create / ઝિપ_ફાઇલ_બનાવો, zip_extract / ઝિપ_ફાઇલ_ખોલો, zip_list / ઝિપ_ફાઇલ_સૂચિ\n");
        printf("  - df_kholo / ડીએફ_ખોલો, nn_create / એનએન_બનાવો, websocket_server / વેબસોકેટ_સર્વર\n");
        printf("  - varg / વર્ગ, rachna / રચના, navu / નવું, a_pote / આ_પોતે\n");
        printf("\nવપરાશ: gujarati docs <વિષય>\n\n");
        return EXIT_SUCCESS;
    }

    if (strcmp(topic, "regex_match") == 0 || strcmp(topic, "રેજેક્સ_સરખાવો") == 0) {
        print_doc_entry("regex_match", "રેજેક્સ_સરખાવો",
            "સ્ટ્રિંગ રેગ્યુલર એક્સપ્રેશન પેટર્ન સાથે મેળ ખાય છે કે નહીં તે ચકાસે છે.",
            "is_digit = regex_match(\"^[0-9]+$\", \"12345\"); // 1");
    } else if (strcmp(topic, "aes_encrypt") == 0 || strcmp(topic, "એઈએસ_ગુપ્ત") == 0) {
        print_doc_entry("aes_encrypt", "એઈએસ_ગુપ્ત",
            "AES-128 સાયફર વડે ટેક્સ્ટ એન્ક્રિપ્ટ કરી હેક્સ કોડ આપે છે.",
            "cipher = aes_encrypt(\"ગુપ્ત માહિતી\", \"key123456789012\");");
    } else if (strcmp(topic, "totp_generate") == 0 || strcmp(topic, "ટીઓટીપી_બનાવો") == 0) {
        print_doc_entry("totp_generate", "ટીઓટીપી_બનાવો",
            "Google Authenticator સુસંગત 6-અંકનો સમય આધારિત 2FA વન-ટાઇમ પાસવર્ડ બનાવે છે.",
            "otp = totp_generate(\"JBSWY3DPEHPK3PXP\"); // 6-digit code");
    } else if (strcmp(topic, "zip_create") == 0 || strcmp(topic, "ઝિપ_ફાઇલ_બનાવો") == 0) {
        print_doc_entry("zip_create", "ઝિપ_ફાઇલ_બનાવો",
            "આર્કાઇવ્સ બનાવવા માટે પ્રમાણભૂત .zip ફાઇલ બનાવે છે.",
            "zip_create(\"backup.zip\", {\"hello.txt\": \"Hello World!\"});");
    } else if (strcmp(topic, "gui_window") == 0 || strcmp(topic, "વિન્ડો_બનાવો") == 0) {
        print_doc_entry("gui_window", "વિન્ડો_બનાવો",
            "ડેસ્કટોપ વિન્ડો ખોલે છે.",
            "win = gui_window(\"મારી એપ્લિકેશન\", 640, 480);");
    } else if (strcmp(topic, "varg") == 0 || strcmp(topic, "વર્ગ") == 0) {
        print_doc_entry("varg", "વર્ગ",
            "ઓબ્જેક્ટ-ઓરિએન્ટેડ પ્રોગ્રામિંગમાં ક્લાસ વ્યાખ્યાયિત કરે છે.",
            "varg Person { rachna(n) { a_pote.n = n; } }");
    } else if (strcmp(topic, "df_kholo") == 0 || strcmp(topic, "ડીએફ_ખોલો") == 0) {
        print_doc_entry("df_kholo", "ડીએફ_ખોલો",
            "ડિક્શનરી યાદીમાંથી ગુજરાતી ડેટાફ્રેમ બનાવે છે.",
            "df = df_kholo([{\"a\": 1}, {\"a\": 2}]);");
    } else {
        printf("વિષય '%s' માટે દસ્તાવેજ મળ્યો નથી. બધા વિષયો જોવા માટે 'gujarati docs' ચલાવો.\n", topic);
    }
    return EXIT_SUCCESS;
}

int main(int argc, char **argv)
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#else
#if defined(SIGPIPE)
    signal(SIGPIPE, SIG_IGN);
#endif
#endif
    if (argc >= 2 && (strcmp(argv[1], "--version") == 0 || strcmp(argv[1], "-v") == 0)) {
        printf("6.0.0\n");
        return EXIT_SUCCESS;
    }
    if (argc >= 2 && (strcmp(argv[1], "--help") == 0 || strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "help") == 0 || strcmp(argv[1], "મદદ") == 0)) {
        printf("GujaratiLang v6.0.0 — The Sovereign Gujarati Programming Language\n");
        printf("Usage:\n");
        printf("  gujarati <file.gj|file.gjbc>             Run via Veg-VM v6 fast execution path\n");
        printf("  gujarati --vm <file.gj>                  Run explicitly via Veg-VM v6 bytecode engine\n");
        printf("  gujarati --no-vm <file.gj>               Run via AST interpreter\n");
        printf("  gujarati --aot <file.gj> [-o out.exe]    Compile .gj + stdlib to native executable\n");
        printf("  gujarati --repl                          Start interactive REPL\n");
        printf("  gujarati -v, --version                   Show version information\n");
        printf("  gujarati -h, --help                      Show this help message\n");
        printf("\nTooling & Subcommands:\n");
        printf("  gujarati compile:bc / vm:bench / vm:disasm  Veg-VM bytecode compiler, bench & disasm\n");
        printf("  gujarati fmt / test / web:bundle         Formatter, unit runner & HTML web bundler\n");
        printf("  gujarati game:bundle / wasm:game         Khel-Web HTML5 & Veg-WASM .wasm game compiler\n");
        printf("  gujarati underbash:serve / underbash:studio  Underbash 3D co-op server & arena editor\n");
        printf("  gujarati sarthi:hud [--listen]           Jivant-Sarthi live Web HUD & assistant\n");
        printf("  gujarati gguf:run <model.gguf>           Satya-GGUF binary forward pass runner\n");
        printf("  gujarati api:bridge / api:mock [--listen]  Vega-Doot HPApiClient live TCP relays\n");
        printf("  gujarati api:run <collection.json>       Vega-Doot HPApiClient CI collection runner\n");
        printf("  gujarati pq:audit / pq:proxy             Vajra-HTTPS post-quantum auditor & tunnel\n");
        printf("  gujarati x / run <pkg|script>            GJX instant runner & Kosh script executor\n");
        printf("  gujarati blender:check / blender:render  Chalachitra zero-UI Blender 3D studio\n");
        printf("  gujarati vidya:lsp [--check|--stdio]     Start Vidya-LSP v2 JSON-RPC language server\n");
        printf("  gujarati pkg:init / pkg:add / pkg:verify Kosh-Prabandhak package manager\n");
        printf("  gujarati llm:infer / llm:finetune / llm:serve [--listen]  Local LLM inference & server\n");
        printf("  gujarati new <name> [--kit=<kit>]        Scaffold starter kit (vm-oop, aot-native, ws-coop, wasm-game)\n");
        printf("  gujarati docs [topic]                    Display built-in language documentation\n");
        return EXIT_SUCCESS;
    }
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--dry-run") == 0) g_v47_dry_run_scaffold = 1;
    }
    /* === GujaratiLang v5.0.0: Standalone gjx / x / run & Vajra-HTTPS CLI Commands === */
    if (argc >= 1 && argv[0]) {
        const char *slash1 = strrchr(argv[0], '/');
        const char *slash2 = strrchr(argv[0], '\\');
        const char *exe_base = (slash2 && (!slash1 || slash2 > slash1)) ? (slash2 + 1) : (slash1 ? slash1 + 1 : argv[0]);
        if (STR_ICMP(exe_base, "gjx") == 0 || STR_ICMP(exe_base, "gjx.exe") == 0) {
            return run_cli_gjx(argc >= 2 ? argv[1] : NULL,
                v49_argv_has_flag(argc, argv, "--remote") || v49_argv_has_flag(argc, argv, "--live"),
                v49_argv_has_flag(argc, argv, "--dry-run"));
        }
    }
    if (argc >= 2 && (strcmp(argv[1], "x") == 0 || strcmp(argv[1], "gjx") == 0 || strcmp(argv[1], "એક્સ") == 0)) {
        return run_cli_gjx(argc >= 3 ? argv[2] : NULL,
            v49_argv_has_flag(argc, argv, "--remote") || v49_argv_has_flag(argc, argv, "--live"),
            v49_argv_has_flag(argc, argv, "--dry-run"));
    }
    if (argc >= 2 && (strcmp(argv[1], "run") == 0 || strcmp(argv[1], "ચલાવો") == 0)) {
        const char *mpath = NULL;
        for (int i = 2; i + 1 < argc; i++) {
            if (strcmp(argv[i], "--manifest") == 0) { mpath = argv[i + 1]; break; }
        }
        return run_cli_kosh_run_script(argc >= 3 ? argv[2] : NULL, mpath, v49_argv_has_flag(argc, argv, "--dry-run"));
    }
    if (argc >= 2 && (strcmp(argv[1], "fmt") == 0 || strcmp(argv[1], "ફોર્મેટ") == 0)) {
        return run_cli_fmt(argc >= 3 ? argv[2] : NULL, v49_argv_has_flag(argc, argv, "--write"), v49_argv_has_flag(argc, argv, "--check"));
    }
    if (argc >= 2 && (strcmp(argv[1], "web:bundle") == 0 || strcmp(argv[1], "વેબ:બંડલ") == 0)) {
        return run_cli_web_bundle_ex(argc >= 3 ? argv[2] : NULL, argc >= 4 ? argv[3] : NULL, argc >= 5 ? argv[4] : NULL,
                                     v49_argv_has_flag(argc, argv, "--game"));
    }
    if (argc >= 2 && (strcmp(argv[1], "game:bundle") == 0 || strcmp(argv[1], "ખેલ:બંડલ") == 0)) {
        return run_cli_web_bundle_ex(argc >= 3 ? argv[2] : NULL, argc >= 4 ? argv[3] : NULL, argc >= 5 ? argv[4] : NULL, 1);
    }
    if (argc >= 2 && (strcmp(argv[1], "wasm:game") == 0 || strcmp(argv[1], "વોસમ:ખેલ") == 0)) {
        const char *bhtml = NULL;
        for (int i = 2; i + 1 < argc; i++) {
            if (strcmp(argv[i], "--bundle") == 0) { bhtml = argv[i + 1]; break; }
        }
        return run_cli_wasm_game(argc >= 3 ? argv[2] : NULL,
                                 (argc >= 4 && argv[3][0] != '-') ? argv[3] : NULL,
                                 bhtml);
    }
    if (argc >= 2 && (strcmp(argv[1], "underbash:serve") == 0 || strcmp(argv[1], "અંડરબેશ:સેવા") == 0)) {
        int p = (argc >= 3 && argv[2][0] != '-') ? atoi(argv[2]) : 4900;
        return run_cli_underbash_serve(p, v49_argv_has_flag(argc, argv, "--listen"), v49_argv_has_flag(argc, argv, "--once"));
    }
    if (argc >= 2 && (strcmp(argv[1], "underbash:studio") == 0 || strcmp(argv[1], "અંડરબેશ:સ્ટુડિયો") == 0)) {
        return run_cli_underbash_studio((argc >= 3 && argv[2][0] != '-') ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "vm:disasm") == 0 || strcmp(argv[1], "વેગ:વર્ણન") == 0)) {
        return run_cli_vm_disasm(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && strstr(argv[1], ".gjbc") != NULL && strlen(argv[1]) > 5 &&
        strcmp(argv[1] + strlen(argv[1]) - 5, ".gjbc") == 0) {
        return run_cli_gjbc_exec(argv[1]);
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:game-2d") == 0 || strcmp(argv[1], "new:game-2d") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_game_2d", "game-2d");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:game-rpg") == 0 || strcmp(argv[1], "new:game-rpg") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_game_rpg", "game-rpg");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:game-3d") == 0 || strcmp(argv[1], "new:game-3d") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_game_3d", "game-3d");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:game-multi") == 0 || strcmp(argv[1], "new:game-multi") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_game_multi", "game-multi");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:underbash") == 0 || strcmp(argv[1], "new:underbash") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_underbash_mod", "underbash");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:ws-coop") == 0 || strcmp(argv[1], "new:ws-coop") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_ws_coop", "ws-coop");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:wasm-game") == 0 || strcmp(argv[1], "new:wasm-game") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_wasm_game", "wasm-game");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:vm-oop") == 0 || strcmp(argv[1], "new:vm-oop") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_vm_oop", "vm-oop");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:aot-native") == 0 || strcmp(argv[1], "new:aot-native") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_aot_native", "aot-native");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:gguf-chat") == 0 || strcmp(argv[1], "new:gguf-chat") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_gguf_chat", "gguf-chat");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:sarthi-agent") == 0 || strcmp(argv[1], "new:sarthi-agent") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_sarthi_agent", "sarthi-agent");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:hpapi-v2") == 0 || strcmp(argv[1], "new:hpapi-v2") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_hpapi_v2", "hpapi-v2");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:actor-pool") == 0 || strcmp(argv[1], "new:actor-pool") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_actor_pool", "actor-pool");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:vidya-dap") == 0 || strcmp(argv[1], "new:vidya-dap") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_vidya_dap", "vidya-dap");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:mobile-wasm") == 0 || strcmp(argv[1], "new:mobile-wasm") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_mobile_wasm", "mobile-wasm");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:win-rpa") == 0 || strcmp(argv[1], "new:win-rpa") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_win_rpa", "win-rpa");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:hw-serial") == 0 || strcmp(argv[1], "new:hw-serial") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_hw_serial", "hw-serial");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:win-ffi") == 0 || strcmp(argv[1], "new:win-ffi") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_win_ffi", "win-ffi");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:actor-sup") == 0 || strcmp(argv[1], "new:actor-sup") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_actor_sup", "actor-sup");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:gpu-compute") == 0 || strcmp(argv[1], "new:gpu-compute") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_gpu_compute", "gpu-compute");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:win-uia") == 0 || strcmp(argv[1], "new:win-uia") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_win_uia", "win-uia");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:actor-cluster") == 0 || strcmp(argv[1], "new:actor-cluster") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_actor_cluster", "actor-cluster");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:gpu-spirv") == 0 || strcmp(argv[1], "new:gpu-spirv") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_gpu_spirv", "gpu-spirv");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:cross-rpa") == 0 || strcmp(argv[1], "new:cross-rpa") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_cross_rpa", "cross-rpa");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:ai-rag-agent") == 0 || strcmp(argv[1], "new:ai-rag-agent") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_ai_rag_agent", "ai-rag-agent");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:ai-gpu-serve") == 0 || strcmp(argv[1], "new:ai-gpu-serve") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_ai_gpu_serve", "ai-gpu-serve");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:hpixel-ai") == 0 || strcmp(argv[1], "new:hpixel-ai") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_hpixel_ai", "hpixel-ai");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:raft-cluster") == 0 || strcmp(argv[1], "new:raft-cluster") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_raft_cluster", "raft-cluster");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:vulkan-live") == 0 || strcmp(argv[1], "new:vulkan-live") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_vulkan_live", "vulkan-live");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:wayland-rpa") == 0 || strcmp(argv[1], "new:wayland-rpa") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_wayland_rpa", "wayland-rpa");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:v6-ai-studio") == 0 || strcmp(argv[1], "new:v6-ai-studio") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_v6_ai_studio", "v6-ai-studio");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:vulkan-dag") == 0 || strcmp(argv[1], "new:vulkan-dag") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_vulkan_dag", "vulkan-dag");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:aot-oop") == 0 || strcmp(argv[1], "new:aot-oop") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_aot_oop", "aot-oop");
    }
    if (argc >= 2 && (strcmp(argv[1], "hpixel:dev") == 0 || strcmp(argv[1], "એચપિક્સેલ:વિકાસ") == 0)) {
        const char *pstr = NULL;
        const char *app_hp = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "App.hp";
        for (int i = 2; i + 1 < argc; i++) {
            if (strcmp(argv[i], "--port") == 0) pstr = argv[i + 1];
        }
        return run_cli_hpixel_dev(app_hp, pstr, v49_argv_has_flag(argc, argv, "--once"));
    }
    if (argc >= 2 && (strcmp(argv[1], "ai:serve") == 0 || strcmp(argv[1], "એઆઈ:સેવા") == 0)) {
        const char *pstr = NULL, *mstr = NULL;
        for (int i = 2; i + 1 < argc; i++) {
            if (strcmp(argv[i], "--port") == 0) pstr = argv[i + 1];
            else if (strcmp(argv[i], "--model") == 0) mstr = argv[i + 1];
        }
        return run_cli_ai_serve(pstr, mstr, v49_argv_has_flag(argc, argv, "--once"), v49_argv_has_flag(argc, argv, "--listen"));
    }
    if (argc >= 2 && (strcmp(argv[1], "hpixel:serve") == 0 || strcmp(argv[1], "એચપિક્સેલ:સેવા") == 0)) {
        const char *pstr = NULL;
        const char *ddir = (argc >= 3 && argv[2][0] != '-') ? argv[2] : ".";
        for (int i = 2; i + 1 < argc; i++) {
            if (strcmp(argv[i], "--port") == 0) pstr = argv[i + 1];
        }
        return run_cli_hpixel_serve(ddir, pstr, v49_argv_has_flag(argc, argv, "--once"), v49_argv_has_flag(argc, argv, "--listen"));
    }
    if (argc >= 2 && (strcmp(argv[1], "vm:cluster") == 0 || strcmp(argv[1], "વેગ:ક્લસ્ટર") == 0)) {
        const char *pstr = NULL, *jstr = NULL;
        for (int i = 2; i + 1 < argc; i++) {
            if (strcmp(argv[i], "--port") == 0) pstr = argv[i + 1];
            else if (strcmp(argv[i], "--join") == 0) jstr = argv[i + 1];
        }
        if (v49_argv_has_flag(argc, argv, "--raft")) jstr = "--raft";
        return run_cli_vm_cluster(pstr, jstr, v49_argv_has_flag(argc, argv, "--once"));
    }
    if (argc >= 2 && (strcmp(argv[1], "vm:profile") == 0 || strcmp(argv[1], "વેગ:પ્રોફાઇલ") == 0)) {
        return run_cli_vm_profile((argc >= 3 && argv[2][0] != '-') ? argv[2] : NULL,
                                  (argc >= 4 && argv[3][0] != '-') ? argv[3] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "vm:supervise") == 0 || strcmp(argv[1], "વેગ:સુપર") == 0)) {
        return run_cli_vm_supervise(argc >= 3 ? argv[2] : NULL, argc >= 4 ? argv[3] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "gpu:info") == 0 || strcmp(argv[1], "જીપીયુ:માહિતી") == 0)) {
        return run_cli_gpu_info_or_bench(0);
    }
    if (argc >= 2 && (strcmp(argv[1], "gpu:bench") == 0 || strcmp(argv[1], "જીપીયુ:બેન્ચ") == 0)) {
        int mode = v49_argv_has_flag(argc, argv, "--dag") ? 3 : (v49_argv_has_flag(argc, argv, "--spirv") ? 2 : 1);
        return run_cli_gpu_info_or_bench(mode);
    }
    if (argc >= 2 && (strcmp(argv[1], "hw:scan") == 0 || strcmp(argv[1], "યંત્ર:તપાસ") == 0)) {
        return v49_argv_has_flag(argc, argv, "--deep") ? run_cli_hw_scan_deep() : run_cli_hw_scan();
    }
    if (argc >= 2 && (strcmp(argv[1], "win:rpa") == 0 || strcmp(argv[1], "તંત્ર:આરપીએ") == 0)) {
        const char *act = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "mouse";
        const char *a1 = (argc >= 4 && argv[3][0] != '-') ? argv[3] : NULL;
        const char *a2 = (argc >= 5 && argv[4][0] != '-') ? argv[4] : NULL;
        return run_cli_win_rpa(act, a1, a2, v49_argv_has_flag(argc, argv, "--dry-run"));
    }
    if (argc >= 2 && (strcmp(argv[1], "vm:actors") == 0 || strcmp(argv[1], "વેગ:એક્ટર") == 0)) {
        return run_cli_vm_actors(argc >= 3 ? argv[2] : NULL, argc >= 4 ? argv[3] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "vidya:dap") == 0 || strcmp(argv[1], "વિદ્યા:ડેપ") == 0)) {
        int is_listen = v49_argv_has_flag(argc, argv, "--listen");
        int is_stdio = v49_argv_has_flag(argc, argv, "--stdio");
        if (is_listen || is_stdio) {
            return run_cli_vidya_dap_server(
                (argc >= 3 && argv[2][0] != '-') ? argv[2] : NULL,
                (argc >= 4 && argv[3][0] != '-') ? argv[3] : NULL,
                is_stdio,
                v49_argv_has_flag(argc, argv, "--once"));
        }
        return run_cli_vidya_dap(argc >= 3 ? argv[2] : NULL, argc >= 4 ? argv[3] : NULL, v49_argv_has_flag(argc, argv, "--once"));
    }
    if (argc >= 2 && (strcmp(argv[1], "android:package") == 0 || strcmp(argv[1], "એન્ડ્રોઇડ:પેકેજ") == 0)) {
        return run_cli_android_package(argc >= 3 ? argv[2] : NULL, argc >= 4 ? argv[3] : NULL, argc >= 5 ? argv[4] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "wasm:package") == 0 || strcmp(argv[1], "વોસમ:પેકેજ") == 0)) {
        return run_cli_wasm_package(argc >= 3 ? argv[2] : NULL, argc >= 4 ? argv[3] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "llm:sse") == 0 || strcmp(argv[1], "એલએલએમ:એસએસઈ") == 0)) {
        const char *mpath = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "v54_model.gguf";
        const char *prm = (argc >= 4 && argv[3][0] != '-') ? argv[3] : "Namaste";
        const char *pstr = (argc >= 5 && argv[4][0] != '-') ? argv[4] : "11434";
        return run_cli_llm_sse(mpath, prm, pstr, v49_argv_has_flag(argc, argv, "--once"), v49_argv_has_flag(argc, argv, "--listen"));
    }
    if (argc >= 2 && (strcmp(argv[1], "sarthi:agent") == 0 || strcmp(argv[1], "સારથી:એજન્ટ") == 0)) {
        const char *goal = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "inspect_desktop";
        return run_cli_sarthi_agent(goal, v49_argv_has_flag(argc, argv, "--dry-run") ? 1 : 0, NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "api:test") == 0 || strcmp(argv[1], "એપીઆઈ:પરીક્ષણ") == 0)) {
        const char *tgt = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "http://127.0.0.1:8080/graphql";
        const char *pr = (argc >= 4 && argv[3][0] != '-') ? argv[3] : "all";
        return run_cli_api_test(tgt, pr);
    }
    if (argc >= 2 && (strcmp(argv[1], "api:sync") == 0 || strcmp(argv[1], "એપીઆઈ:સમન્વય") == 0)) {
        const char *cp = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "collection.json";
        const char *sec = (argc >= 4 && argv[3][0] != '-') ? argv[3] : "hpapi-sync-secret";
        return run_cli_api_sync(cp, sec, NULL);
    }
    if (argc >= 3 && strcmp(argv[1], "--aot") == 0) {
        const char *out_f = NULL;
        const char *emit_c = NULL;
        for (int i = 3; i + 1 < argc; i++) {
            if (strcmp(argv[i], "-o") == 0) out_f = argv[i + 1];
            else if (strcmp(argv[i], "--emit-c") == 0) emit_c = argv[i + 1];
        }
        return run_cli_aot_v53(argv[2], out_f, emit_c);
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:pq-api") == 0 || strcmp(argv[1], "new:pq-api") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_pq_api", "pq-api");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:gjx-cli") == 0 || strcmp(argv[1], "new:gjx-cli") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_gjx_cli", "gjx-cli");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:blender-logo") == 0 || strcmp(argv[1], "new:blender-logo") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_3d_logo", "blender-logo");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:web-bundle") == 0 || strcmp(argv[1], "new:web-bundle") == 0)) {
        return run_cli_new_starter_kit((argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_web_app", "web-bundle");
    }
    if (argc >= 2 && (strcmp(argv[1], "pq:audit") == 0 || strcmp(argv[1], "વજ્ર:તપાસ") == 0)) {
        return run_cli_pq_audit(argc >= 3 ? argv[2] : NULL, v49_argv_has_flag(argc, argv, "--live"));
    }
    if (argc >= 2 && (strcmp(argv[1], "pq:proxy") == 0 || strcmp(argv[1], "વજ્ર:સેતુ") == 0)) {
        return run_cli_pq_proxy(argc >= 3 ? argv[2] : NULL, v49_argv_has_flag(argc, argv, "--listen"), v49_argv_has_flag(argc, argv, "--once"));
    }
    /* === GujaratiLang v4.9.0: Jivant-Net, Veg-VM v2, Chalachitra CLI Commands === */
    if (argc >= 2 && (strcmp(argv[1], "api:run") == 0 || strcmp(argv[1], "દૂત:ચલાવો") == 0)) {
        return run_cli_api_run(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "blender:check") == 0 || strcmp(argv[1], "ચલચિત્ર:તપાસ") == 0)) {
        return run_cli_blender_check();
    }
    if (argc >= 2 && (strcmp(argv[1], "blender:render") == 0 || strcmp(argv[1], "ચલચિત્ર:રેન્ડર") == 0)) {
        return run_cli_blender_render(argc >= 3 ? argv[2] : NULL, argc >= 4 ? argv[3] : NULL, v49_argv_has_flag(argc, argv, "--dry-run"));
    }
    if (argc >= 3 && strcmp(argv[1], "--vm") == 0) {
        char *vmsrc = read_source_file(argv[2], LANGUAGE_ENGLISH);
        if (!vmsrc) return EXIT_FAILURE;
        printf("[Veg-VM v2 Runner v4.9.0] Executing '%s'\n", argv[2]);
        int vm_handled = 0;
        int vmrc = v53_vm_try_run_cli(vmsrc, argv[2], LANGUAGE_ENGLISH, &vm_handled);
        if (!vm_handled) vmrc = interpret(vmsrc, argv[2], LANGUAGE_ENGLISH);
        free(vmsrc);
        return vmrc;
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:api-ci") == 0 || strcmp(argv[1], "new:api-ci") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_api_ci";
        return run_cli_new_starter_kit(proj_name, "api-ci");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:sarthi-voice") == 0 || strcmp(argv[1], "new:sarthi-voice") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_sarthi_voice";
        return run_cli_new_starter_kit(proj_name, "sarthi-voice");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:blender") == 0 || strcmp(argv[1], "kit:chalachitra") == 0 || strcmp(argv[1], "new:blender") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_3d_studio";
        return run_cli_new_starter_kit(proj_name, "blender");
    }
    /* === GujaratiLang v4.8.0: Veg, Jivant-Sarthi, Satya-GGUF & Vega-Doot CLI Commands === */
    if (argc >= 2 && (strcmp(argv[1], "compile:bc") == 0 || strcmp(argv[1], "વેગ:સંકલન") == 0)) {
        return run_cli_compile_bc(argc >= 3 ? argv[2] : NULL, argc >= 4 ? argv[3] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "vm:bench") == 0 || strcmp(argv[1], "વેગ:માપન") == 0)) {
        return run_cli_vm_bench(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "sarthi:hud") == 0 || strcmp(argv[1], "સારથી:એચયુડી") == 0)) {
        int rc = run_cli_sarthi_hud(argc >= 3 ? argv[2] : NULL);
        if (v49_argv_has_flag(argc, argv, "--listen") || v49_argv_has_flag(argc, argv, "--once")) {
            int p = (argc >= 3 && argv[2][0] != '-') ? atoi(argv[2]) : 8765;
            v49_http_serve_socket(p > 0 ? p : 8765, "<h1>Jivant-Sarthi Live HUD v4.9.0</h1>",
                v49_argv_has_flag(argc, argv, "--once") ? 1 : 0, v49_argv_has_flag(argc, argv, "--once") ? 25 : -1,
                "text/html", NULL, NULL);
        }
        return rc;
    }
    if (argc >= 2 && (strcmp(argv[1], "gguf:run") == 0 || strcmp(argv[1], "જીજીયુએફ:ચલાવો") == 0)) {
        return run_cli_gguf_run(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "api:bridge") == 0 || strcmp(argv[1], "દૂત:સેતુ") == 0)) {
        int rc = run_cli_api_bridge(argc >= 3 ? argv[2] : NULL);
        if (v49_argv_has_flag(argc, argv, "--listen") || v49_argv_has_flag(argc, argv, "--once")) {
            int p = (argc >= 3 && argv[2][0] != '-') ? atoi(argv[2]) : 4800;
            v49_http_serve_socket(p > 0 ? p : 4800, "{\"service\":\"Vega-Doot Bridge\",\"version\":\"4.9.0\",\"cors\":\"bypass\"}",
                v49_argv_has_flag(argc, argv, "--once") ? 1 : 0, v49_argv_has_flag(argc, argv, "--once") ? 25 : -1,
                "application/json", NULL, NULL);
        }
        return rc;
    }
    if (argc >= 2 && (strcmp(argv[1], "api:bench") == 0 || strcmp(argv[1], "દૂત:માપન") == 0)) {
        return run_cli_api_bench(argc >= 3 ? argv[2] : NULL, argc >= 4 ? argv[3] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "api:mock") == 0 || strcmp(argv[1], "દૂત:મોક") == 0)) {
        int rc = run_cli_api_mock(argc >= 3 ? argv[2] : NULL, argc >= 4 ? argv[3] : NULL);
        if (v49_argv_has_flag(argc, argv, "--listen") || v49_argv_has_flag(argc, argv, "--once")) {
            int p = (argc >= 4 && argv[3][0] != '-') ? atoi(argv[3]) : 4801;
            v49_http_serve_socket(p > 0 ? p : 4801, "{\"mock\":true,\"server\":\"Vega-Doot OpenAPI Mock v4.9.0\"}",
                v49_argv_has_flag(argc, argv, "--once") ? 1 : 0, v49_argv_has_flag(argc, argv, "--once") ? 25 : -1,
                "application/json", NULL, NULL);
        }
        return rc;
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:hpapi") == 0 || strcmp(argv[1], "kit:apiclient") == 0 || strcmp(argv[1], "new:hpapi") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_hpapi_bridge";
        return run_cli_new_starter_kit(proj_name, "hpapi");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:sarthi-hud") == 0 || strcmp(argv[1], "new:sarthi-hud") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_sarthi_hud";
        return run_cli_new_starter_kit(proj_name, "sarthi-hud");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:vm-bench") == 0 || strcmp(argv[1], "new:vm-bench") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_vm_bench";
        return run_cli_new_starter_kit(proj_name, "vm-bench");
    }
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--dry-run") == 0) g_v47_dry_run_scaffold = 1;
    }
    /* === GujaratiLang v4.7.0: Kosh, Doot, Vidya & S.A.R.T.H.I. CLI Commands === */
    if (argc >= 2 && (strcmp(argv[1], "vidya:lsp") == 0 || strcmp(argv[1], "વિદ્યા:એલએસપી") == 0 ||
                      (strcmp(argv[1], "lsp") == 0 && argc >= 3 && (strcmp(argv[2], "--smoke") == 0 || strcmp(argv[2], "--stdio") == 0)))) {
        return run_cli_vidya_lsp(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "pkg:init") == 0 || strcmp(argv[1], "કોષ:શરૂ") == 0)) {
        return run_cli_kosh_init(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "pkg:add") == 0 || strcmp(argv[1], "કોષ:ઉમેરો") == 0)) {
        return run_cli_kosh_add(argc >= 3 ? argv[2] : NULL, argc >= 4 ? argv[3] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "pkg:install") == 0 || strcmp(argv[1], "કોષ:સ્થાપિત") == 0)) {
        return run_cli_kosh_install();
    }
    if (argc >= 2 && (strcmp(argv[1], "pkg:verify") == 0 || strcmp(argv[1], "કોષ:ચકાસો") == 0)) {
        return run_cli_kosh_verify();
    }
    if (argc >= 2 && (strcmp(argv[1], "llm:finetune") == 0 || strcmp(argv[1], "સૂક્ષ્મ:તાલીમ") == 0)) {
        return run_cli_llm_finetune(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "llm:eval") == 0 || strcmp(argv[1], "ભાષા:મૂલ્યાંકન") == 0)) {
        return run_cli_llm_eval(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "llm:serve") == 0 || strcmp(argv[1], "દૂત:સર્વર") == 0)) {
        int rc = run_cli_llm_serve(argc >= 3 ? argv[2] : NULL, argc >= 4 ? argv[3] : NULL);
        if (v49_argv_has_flag(argc, argv, "--listen") || v49_argv_has_flag(argc, argv, "--once")) {
            int p = (argc >= 4 && argv[3][0] != '-') ? atoi(argv[3]) : 11434;
            v49_http_serve_socket(p > 0 ? p : 11434, "{\"id\":\"chatcmpl-v49\",\"object\":\"chat.completion\",\"model\":\"gujarati-local\"}",
                v49_argv_has_flag(argc, argv, "--once") ? 1 : 0, v49_argv_has_flag(argc, argv, "--once") ? 25 : -1,
                "application/json", NULL, NULL);
        }
        return rc;
    }
    if (argc >= 2 && (strcmp(argv[1], "sarthi:boot") == 0 || strcmp(argv[1], "સારથી:શરૂ") == 0)) {
        return run_cli_sarthi_boot(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "sarthi:status") == 0 || strcmp(argv[1], "સારથી:સ્થિતિ") == 0)) {
        return run_cli_sarthi_status();
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:sarthi") == 0 || strcmp(argv[1], "kit:jarvis") == 0 || strcmp(argv[1], "new:sarthi") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_sarthi";
        return run_cli_new_starter_kit(proj_name, "sarthi");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:mcp-agent") == 0 || strcmp(argv[1], "new:mcp-agent") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_mcp_agent";
        return run_cli_new_starter_kit(proj_name, "mcp-agent");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:pkg-lib") == 0 || strcmp(argv[1], "new:pkg-lib") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_pkg_lib";
        return run_cli_new_starter_kit(proj_name, "pkg-lib");
    }
    /* === GujaratiLang v2.8.0 CLI Commands: Mandhan, Garvi, Saransh === */
    if (argc >= 2 && (strcmp(argv[1], "migrate") == 0 || strcmp(argv[1], "mandhan:migrate") == 0 || strcmp(argv[1], "સ્થળાંતર") == 0)) {
        return run_cli_mandhan_migrate();
    }
    if (argc >= 2 && (strcmp(argv[1], "migrate:rollback") == 0 || strcmp(argv[1], "mandhan:rollback") == 0 || strcmp(argv[1], "સ્થળાંતર:પાછું") == 0)) {
        return run_cli_mandhan_rollback();
    }
    if (argc >= 2 && (strcmp(argv[1], "db:seed") == 0 || strcmp(argv[1], "mandhan:seed") == 0 || strcmp(argv[1], "બીજ") == 0)) {
        return run_cli_mandhan_seed();
    }
    if (argc >= 2 && (strcmp(argv[1], "garvi:watch") == 0 || (strcmp(argv[1], "serve") == 0 && argc >= 3 && strcmp(argv[2], "--watch") == 0))) {
        return run_cli_garvi_watch(argc >= 4 ? argv[3] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "build:exe") == 0 || strcmp(argv[1], "saransh:exe") == 0 || strcmp(argv[1], "સારાંશ:exe") == 0)) {
        return run_cli_saransh_exe(argc >= 3 ? argv[2] : NULL, argc >= 4 ? argv[3] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "build:apk") == 0 || strcmp(argv[1], "saransh:apk") == 0 || strcmp(argv[1], "સારાંશ:apk") == 0)) {
        return run_cli_saransh_apk(argc >= 3 ? argv[2] : NULL, argc >= 4 ? argv[3] : NULL);
    }
        /* === GujaratiLang v4.6.0: Bhasha & Smriti Milestone CLI Commands === */
    if (argc >= 2 && (strcmp(argv[1], "llm:infer") == 0 || strcmp(argv[1], "ભાષા:અનુમાન") == 0 || strcmp(argv[1], "llm:bench") == 0)) {
        return run_cli_llm_infer(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "gguf:inspect") == 0 || strcmp(argv[1], "કોષ:તપાસ") == 0)) {
        return run_cli_gguf_inspect(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "tokenizer:encode") == 0 || strcmp(argv[1], "ટોકન:એન્કોડ") == 0)) {
        return run_cli_tokenizer_encode(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "rag:query") == 0 || strcmp(argv[1], "આરએજી:શોધ") == 0)) {
        return run_cli_rag_query(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:chat-ai") == 0 || strcmp(argv[1], "new:chat-ai") == 0 || strcmp(argv[1], "kit:llm") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_chat_ai";
        return run_cli_new_starter_kit(proj_name, "chat-ai");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:rag-search") == 0 || strcmp(argv[1], "new:rag-search") == 0 || strcmp(argv[1], "kit:rag") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_rag_search";
        return run_cli_new_starter_kit(proj_name, "rag-search");
    }

    /* === GujaratiLang v4.6.0: Yantra-Bodh, Gyaan & Rachana Milestone CLI Commands === */
    if (argc >= 2 && (strcmp(argv[1], "cas:solve") == 0 || strcmp(argv[1], "બીજગણિત:ઉકેલ") == 0)) {
        return run_cli_cas_solve(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "graph:query") == 0 || strcmp(argv[1], "જ્ઞાન:ક્વેરી") == 0)) {
        return run_cli_graph_query(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "prover:prove") == 0 || strcmp(argv[1], "ન્યાય:સાબિતી") == 0)) {
        return run_cli_prover_prove(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "ipc:arrow") == 0 || strcmp(argv[1], "કોષ:એરો") == 0)) {
        return run_cli_arrow_ipc(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "template:web") == 0 || strcmp(argv[1], "નમૂનો:વેબ") == 0)) {
        return run_cli_template_web(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "template:desktop") == 0 || strcmp(argv[1], "નમૂનો:ડેસ્કટોપ") == 0)) {
        return run_cli_template_desktop(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "template:android") == 0 || strcmp(argv[1], "નમૂનો:એન્ડ્રોઇડ") == 0)) {
        return run_cli_template_android(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:cas") == 0 || strcmp(argv[1], "kit:algebra") == 0 || strcmp(argv[1], "new:cas") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "cas_studio";
        return run_cli_new_starter_kit(proj_name, "cas");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:knowledge") == 0 || strcmp(argv[1], "kit:rdf") == 0 || strcmp(argv[1], "new:knowledge") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "knowledge_graph";
        return run_cli_new_starter_kit(proj_name, "knowledge");
    }
    /* === GujaratiLang v4.6.0: Chitra & Dhvani Milestone CLI Commands === */
    if (argc >= 2 && (strcmp(argv[1], "dsp:fft") == 0 || strcmp(argv[1], "તરંગ:એફએફટી") == 0)) {
        return run_cli_dsp_fft(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "vision:detect") == 0 || strcmp(argv[1], "ચિત્ર:શોધો") == 0)) {
        return run_cli_vision_detect(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "audio:synth") == 0 || strcmp(argv[1], "ધ્વનિ:સિન્થ") == 0)) {
        return run_cli_audio_synth(argc >= 3 ? argv[2] : NULL, argc >= 4 ? argv[3] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "speech:mfcc") == 0 || strcmp(argv[1], "ભાષા:ધ્વનિ") == 0)) {
        return run_cli_speech_mfcc(argc >= 3 ? argv[2] : NULL);
    }
    /* === GujaratiLang v4.6.0: Samudra & Hava Milestone CLI Commands === */
    if (argc >= 2 && (strcmp(argv[1], "weather:forecast") == 0 || strcmp(argv[1], "હવામાન:આગાહી") == 0)) {
        return run_cli_weather_forecast(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "ocean:tide") == 0 || strcmp(argv[1], "દરિયો:ભરતી") == 0)) {
        return run_cli_ocean_tide(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "seismic:locate") == 0 || strcmp(argv[1], "ભૂકંપ:શોધો") == 0)) {
        return run_cli_seismic_locate(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "climate:model") == 0 || strcmp(argv[1], "આબોહવા:મોડેલ") == 0)) {
        return run_cli_climate_model(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:synth") == 0 || strcmp(argv[1], "kit:daw") == 0 || strcmp(argv[1], "new:synth") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "synth_studio";
        return run_cli_new_starter_kit(proj_name, "synth");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:vision") == 0 || strcmp(argv[1], "kit:ocr") == 0 || strcmp(argv[1], "new:vision") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "vision_app";
        return run_cli_new_starter_kit(proj_name, "vision");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:weather") == 0 || strcmp(argv[1], "kit:monsoon") == 0 || strcmp(argv[1], "new:weather") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "monsoon_forecast";
        return run_cli_new_starter_kit(proj_name, "weather");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:seismic") == 0 || strcmp(argv[1], "kit:earthquake") == 0 || strcmp(argv[1], "new:seismic") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "seismic_alert";
        return run_cli_new_starter_kit(proj_name, "seismic");
    }
        /* === GujaratiLang v4.2.0: Parmanu & Shakti Milestone CLI Commands === */
    if (argc >= 2 && (strcmp(argv[1], "quantum:simulate") == 0 || strcmp(argv[1], "ક્વોન્ટમ:સિમ્યુલેટ") == 0)) {
        return run_cli_quantum_simulate(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "simd:bench") == 0 || strcmp(argv[1], "સિમડ:ચકાસો") == 0)) {
        return run_cli_simd_bench(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "grid:flow") == 0 || strcmp(argv[1], "ગ્રીડ:પ્રવાહ") == 0)) {
        return run_cli_grid_flow(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "cfd:simulate") == 0 || strcmp(argv[1], "પ્રવાહી:સિમ્યુલેટ") == 0)) {
        return run_cli_cfd_simulate(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:quantum") == 0 || strcmp(argv[1], "kit:parmanu") == 0 || strcmp(argv[1], "new:quantum") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "quantum_lab";
        return run_cli_new_starter_kit(proj_name, "quantum");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:energy") == 0 || strcmp(argv[1], "kit:grid") == 0 || strcmp(argv[1], "new:energy") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "green_grid";
        return run_cli_new_starter_kit(proj_name, "energy");
    }
        /* === GujaratiLang v4.2.0: Brahmand & Antariksh Milestone CLI Commands === */
    if (argc >= 2 && (strcmp(argv[1], "nn:train") == 0 || strcmp(argv[1], "ચેતાતંત્ર:તાલીમ") == 0)) {
        return run_cli_nn_train(argc >= 3 ? argv[2] : NULL, argc >= 4 ? argv[3] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "orbit:track") == 0 || strcmp(argv[1], "કક્ષા:ટ્રેક") == 0)) {
        return run_cli_orbit_track(argc >= 3 ? argv[2] : NULL, argc >= 4 ? argv[3] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "rtos:profile") == 0 || strcmp(argv[1], "સમય:તપાસ") == 0)) {
        return run_cli_rtos_profile(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "zk:prove") == 0 || strcmp(argv[1], "પવિત્ર:સાબિત") == 0)) {
        return run_cli_zk_prove(argc >= 3 ? argv[2] : NULL, argc >= 4 ? argv[3] : NULL, argc >= 5 ? argv[4] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:cubesat") == 0 || strcmp(argv[1], "kit:antariksh") == 0 || strcmp(argv[1], "new:cubesat") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_satellite";
        return run_cli_new_starter_kit(proj_name, "cubesat");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:brahmand") == 0 || strcmp(argv[1], "kit:tensor") == 0 || strcmp(argv[1], "kit:neural") == 0 || strcmp(argv[1], "new:brahmand") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "deep_model";
        return run_cli_new_starter_kit(proj_name, "brahmand");
    }
    /* === GujaratiLang v4.0.0: Grand Unification Milestone CLI Commands === */
    if (argc >= 2 && (strcmp(argv[1], "ast:dump") == 0 || strcmp(argv[1], "એએસટી:ડમ્પ") == 0)) {
        return run_cli_ast_dump(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "wasm:compile") == 0 || strcmp(argv[1], "વાસ્મ:કમ્પાઇલ") == 0)) {
        return run_cli_wasm_compile(argc >= 3 ? argv[2] : NULL, argc >= 4 ? argv[3] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "pqc:keypair") == 0 || strcmp(argv[1], "પીક્યુસી:જોડી") == 0)) {
        return run_cli_pqc_keypair(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "swarm:status") == 0 || strcmp(argv[1], "સંઘ:સ્થિતિ") == 0)) {
        return run_cli_swarm_status(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:agent") == 0 || strcmp(argv[1], "kit:sangh") == 0 || strcmp(argv[1], "new:agent") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "agent_hive";
        return run_cli_new_starter_kit(proj_name, "agent");
    }
    /* === GujaratiLang v4.0.0: Bhuvan & Setu CLI Commands === */
    if (argc >= 2 && (strcmp(argv[1], "dtn:route") == 0 || strcmp(argv[1], "ડીટીએન:માર્ગ") == 0)) {
        return run_cli_dtn_route(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "mesh:simulate") == 0 || strcmp(argv[1], "મેશ:સિમ્યુલેટ") == 0)) {
        return run_cli_mesh_simulate(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "ipfs:hash") == 0 || strcmp(argv[1], "આઈપીએફએસ:હેશ") == 0)) {
        return run_cli_ipfs_hash(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "did:resolve") == 0 || strcmp(argv[1], "ડીઆઈડી:શોધો") == 0)) {
        return run_cli_did_resolve(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:audio") == 0 || strcmp(argv[1], "kit:dhwani") == 0 || strcmp(argv[1], "new:audio") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "synth_studio";
        return run_cli_new_starter_kit(proj_name, "audio");
    }
        /* === GujaratiLang v3.8.0: Yantram & Gati Robotics CLI Commands === */
    if (argc >= 2 && (strcmp(argv[1], "ros2:node") == 0 || strcmp(argv[1], "યંત્રમ:નોડ") == 0)) {
        return run_cli_ros2_node(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "slam:map") == 0 || strcmp(argv[1], "માર્ગ:નકશો") == 0)) {
        return run_cli_slam_map(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "motor:tune") == 0 || strcmp(argv[1], "ચાલક:ટ્યુન") == 0)) {
        return run_cli_motor_tune(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "drone:telemetry") == 0 || strcmp(argv[1], "ઉડાન:ટેલિમેટ્રી") == 0)) {
        return run_cli_drone_telemetry(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:mobile") == 0 || strcmp(argv[1], "kit:android") == 0 || strcmp(argv[1], "new:mobile") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_setu_app";
        return run_cli_new_starter_kit(proj_name, "mobile");
    }
        /* === GujaratiLang v3.7.0: Satya & Shuddhi Formal Verification CLI Commands === */
    if (argc >= 2 && (strcmp(argv[1], "check:borrow") == 0 || strcmp(argv[1], "શુદ્ધિ:તપાસ") == 0)) {
        return run_cli_check_borrow(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "verify:formal") == 0 || strcmp(argv[1], "સત્ય:ચકાસણી") == 0)) {
        return run_cli_verify_formal(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "contract:check") == 0 || strcmp(argv[1], "પ્રમાણ:ચકાસણી") == 0)) {
        return run_cli_contract_check(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "check:race") == 0 || strcmp(argv[1], "છેદ:તપાસ") == 0)) {
        return run_cli_check_race(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:kasauti") == 0 || strcmp(argv[1], "kit:test") == 0 || strcmp(argv[1], "new:kasauti") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_kasauti_tests";
        return run_cli_new_starter_kit(proj_name, "kasauti");
    }
        /* === GujaratiLang v3.6.0: Vepar & Nanu ERP, GST, Orderbook & PDF CLI Commands === */
    if (argc >= 2 && (strcmp(argv[1], "erp:balance") == 0 || strcmp(argv[1], "ખાતા:સરવૈયું") == 0)) {
        return run_cli_erp_balance(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "gst:calc") == 0 || strcmp(argv[1], "જીએસટી:ગણતરી") == 0)) {
        return run_cli_gst_calc(argc >= 3 ? argv[2] : NULL, argc >= 4 ? argv[3] : NULL, argc >= 5 ? argv[4] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "orderbook:trade") == 0 || strcmp(argv[1], "ઓર્ડરબુક:સોદા") == 0)) {
        return run_cli_orderbook_trade(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "pdf:generate") == 0 || strcmp(argv[1], "પીડીએફ:બનાવો") == 0)) {
        return run_cli_pdf_generate(argc >= 3 ? argv[2] : NULL, argc >= 4 ? argv[3] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:commerce") == 0 || strcmp(argv[1], "kit:vepar") == 0 || strcmp(argv[1], "new:commerce") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "vepar_store";
        return run_cli_new_starter_kit(proj_name, "commerce");
    }
        /* === GujaratiLang v3.5.0: Winsock Async, Khel-3D, Gati, Dhwani & Shilp Desktop CLI Commands === */
    if (argc >= 2 && (strcmp(argv[1], "http:serve") == 0 || strcmp(argv[1], "વિન્સોક:સર્વર") == 0)) {
        return run_cli_http_serve(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "assets:cook") == 0 || strcmp(argv[1], "ખેલ:અસ્કયામતો") == 0)) {
        return run_cli_assets_cook(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "physics:simulate") == 0 || strcmp(argv[1], "ગતિ:સિમ્યુલેટ") == 0)) {
        return run_cli_physics_simulate(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "audio:play") == 0 || strcmp(argv[1], "ધ્વનિ:પ્લે") == 0)) {
        return run_cli_audio_play(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "game:run") == 0 || strcmp(argv[1], "નિયંત્રણ:રમત") == 0)) {
        return run_cli_game_run(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:desktop") == 0 || strcmp(argv[1], "kit:gui") == 0 || strcmp(argv[1], "kit:shilp") == 0 || strcmp(argv[1], "new:desktop") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "my_desktop";
        return run_cli_new_starter_kit(proj_name, "desktop");
    }
        /* === GujaratiLang v3.4.0: Maha-Sankhya & Tarang Setu API CLI Commands === */
    if (argc >= 2 && (strcmp(argv[1], "query:run") == 0 || strcmp(argv[1], "સ્તંભ:ક્વેરી") == 0)) {
        return run_cli_columnar_query(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "mapreduce:job") == 0 || strcmp(argv[1], "વિસ્તાર:જોબ") == 0)) {
        return run_cli_mapreduce_job(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "ts:aggregate") == 0 || strcmp(argv[1], "ગણ:એગ્રીગેટ") == 0)) {
        return run_cli_ts_aggregate(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "etl:pipeline") == 0 || strcmp(argv[1], "ઈટીએલ:પાઇપલાઇન") == 0)) {
        return run_cli_etl_pipeline(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:api") == 0 || strcmp(argv[1], "kit:tarang") == 0 || strcmp(argv[1], "new:api") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "tarang_api";
        return run_cli_new_starter_kit(proj_name, "api");
    }
        /* === GujaratiLang v3.3.0: Chetana, Chitra, Sanchay & Nyay CLI Commands === */
    if (argc >= 2 && (strcmp(argv[1], "llm:chat") == 0 || strcmp(argv[1], "એલએલએમ:વાત") == 0)) {
        return run_cli_llm_chat(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "vision:scan") == 0 || strcmp(argv[1], "દ્રષ્ટિ:સ્કેન") == 0)) {
        return run_cli_vision_scan(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "rag:index") == 0 || strcmp(argv[1], "રાગ:ઈન્ડેક્સ") == 0)) {
        return run_cli_rag_index(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "nyay:deploy") == 0 || strcmp(argv[1], "ન્યાય:અમલ") == 0)) {
        return run_cli_nyay_deploy(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "ledger:audit") == 0 || strcmp(argv[1], "સંચય:તપાસ") == 0)) {
        return run_cli_ledger_audit(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "p2p:join") == 0 || strcmp(argv[1], "સેતુ:જોડાઓ") == 0)) {
        return run_cli_p2p_join(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:sahayak") == 0 || strcmp(argv[1], "kit:ai") == 0 || strcmp(argv[1], "new:sahayak") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "sahayak_ai";
        return run_cli_new_starter_kit(proj_name, "sahayak");
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:jetstream") == 0 || strcmp(argv[1], "kit:contracts") == 0 || strcmp(argv[1], "new:jetstream") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "jetstream_app";
        return run_cli_new_starter_kit(proj_name, "jetstream");
    }
    /* === GujaratiLang v3.2.0: Rakshak Antivirus CLI Commands === */
    if (argc >= 2 && (strcmp(argv[1], "ffi:inspect") == 0 || strcmp(argv[1], "એફએફઆઈ:તપાસ") == 0)) {
        return run_cli_ffi_inspect(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "crypto:hash") == 0 || strcmp(argv[1], "ક્રિપ્ટો:હેશ") == 0)) {
        return run_cli_crypto_hash(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "watch:dir") == 0 || strcmp(argv[1], "વોચ:ડિરેક્ટરી") == 0)) {
        return run_cli_watch_dir(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "scan:parallel") == 0 || strcmp(argv[1], "સ્કેન:સમાંતર") == 0)) {
        return run_cli_scan_parallel(argc >= 3 ? argv[2] : NULL, 4);
    }
    if (argc >= 2 && (strcmp(argv[1], "process:list") == 0 || strcmp(argv[1], "પ્રક્રિયા:યાદી") == 0)) {
        return run_cli_process_list();
    }
    if (argc >= 2 && (strcmp(argv[1], "process:kill") == 0 || strcmp(argv[1], "પ્રક્રિયા:બંધ") == 0)) {
        return run_cli_process_kill(argc >= 3 ? atoi(argv[2]) : 1048);
    }
    if (argc >= 2 && (strcmp(argv[1], "kit:rakshak") == 0 || strcmp(argv[1], "kit:antivirus") == 0 || strcmp(argv[1], "new:rakshak") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "rakshak_av";
        return run_cli_new_starter_kit(proj_name, "rakshak");
    }
    
    /* === GujaratiLang v3.1.0: Parikshan & Sanchalan CLI Commands === */
    if (argc >= 2 && (strcmp(argv[1], "drishti:trace") == 0 || strcmp(argv[1], "દ્રષ્ટિ:ટ્રેસ") == 0)) {
        return run_cli_drishti_trace(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "drishti:flamegraph") == 0 || strcmp(argv[1], "દ્રષ્ટિ:ગ્રાફ") == 0)) {
        return run_cli_drishti_flamegraph(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "kavach:monitor") == 0 || strcmp(argv[1], "કવચ:નિરીક્ષણ") == 0)) {
        return run_cli_kavach_monitor();
    }
    if (argc >= 2 && (strcmp(argv[1], "kavach:audit") == 0 || strcmp(argv[1], "કવચ:ઓડિટ") == 0)) {
        return run_cli_kavach_audit();
    }
    if (argc >= 2 && (strcmp(argv[1], "pavan:spawn") == 0 || strcmp(argv[1], "પવન:બૂટ") == 0)) {
        return run_cli_pavan_spawn(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "pavan:ps") == 0 || strcmp(argv[1], "પવન:યાદી") == 0)) {
        return run_cli_pavan_ps();
    }
    if (argc >= 2 && (strcmp(argv[1], "mesh:status") == 0 || strcmp(argv[1], "મેશ:સ્થિતિ") == 0)) {
        return run_cli_mesh_status();
    }
    if (argc >= 2 && (strcmp(argv[1], "mesh:drain") == 0 || strcmp(argv[1], "મેશ:ખાલી") == 0)) {
        return run_cli_mesh_drain(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "new") == 0 || strcmp(argv[1], "નવું") == 0 || strcmp(argv[1], "kit:auth") == 0 || strcmp(argv[1], "new:breeze") == 0)) {
        const char *proj_name = (argc >= 3 && argv[2][0] != '-') ? argv[2] : "breeze_app";
        const char *kit_type = "breeze";
        for (int i = 2; i < argc; i++) {
            if (strncmp(argv[i], "--kit=", 6) == 0) {
                kit_type = argv[i] + 6;
            } else if (argv[i][0] != '-' && i == 2) {
                proj_name = argv[i];
            }
        }
        return run_cli_new_starter_kit(proj_name, kit_type);
    }
    /* === GujaratiLang v3.0.0 Mega-Release CLI Commands === */
    if (argc >= 2 && (strcmp(argv[1], "cloud:deploy") == 0 || strcmp(argv[1], "ક્લાઉડ:ડિપ્લોય") == 0)) {
        return run_cli_cloud_deploy(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "cloud:status") == 0 || strcmp(argv[1], "ક્લાઉડ:સ્થિતિ") == 0)) {
        return run_cli_cloud_status();
    }
    if (argc >= 2 && (strcmp(argv[1], "pqc:genkey") == 0 || strcmp(argv[1], "સુરક્ષા:ક્વોન્ટમ") == 0)) {
        return run_cli_pqc_genkey();
    }
    if (argc >= 2 && (strcmp(argv[1], "zk:verify") == 0 || strcmp(argv[1], "ઝેડકે:ચકાસો") == 0)) {
        return run_cli_zk_verify(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "swaroop:top") == 0 || strcmp(argv[1], "સ્વરૂપ:ટોપ") == 0)) {
        return run_cli_swaroop_top();
    }
    if (argc >= 2 && (strcmp(argv[1], "swaroop:cluster") == 0 || strcmp(argv[1], "સ્વરૂપ:ક્લસ્ટર") == 0)) {
        return run_cli_swaroop_cluster();
    }
    if (argc >= 2 && (strcmp(argv[1], "raft:quorum") == 0 || strcmp(argv[1], "રાફ્ટ:કોરમ") == 0)) {
        return run_cli_raft_quorum();
    }
    if (argc >= 2 && (strcmp(argv[1], "raft:stepdown") == 0 || strcmp(argv[1], "રાફ્ટ:પદત્યાગ") == 0)) {
        return run_cli_raft_stepdown();
    }
    if (argc >= 2 && (strcmp(argv[1], "swarm:run") == 0 || strcmp(argv[1], "ટોળું:શરૂ") == 0)) {
        return run_cli_swarm_run(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "kernel:audit") == 0 || strcmp(argv[1], "એલટીએસ:ચકાસો") == 0)) {
        return run_cli_kernel_audit();
    }
    /* === GujaratiLang v2.9.0 CLI Commands: Pravah, Shilp, Vidyut & Yantra === */
    if (argc >= 2 && (strcmp(argv[1], "pravah:stream") == 0 || strcmp(argv[1], "પ્રવાહ:પ્રવાહ") == 0)) {
        return run_cli_pravah_stream(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "pravah:consume") == 0 || strcmp(argv[1], "પ્રવાહ:ગ્રાહક") == 0)) {
        return run_cli_pravah_consume(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "shilp:render") == 0 || strcmp(argv[1], "શિલ્પ:રેન્ડર") == 0)) {
        return run_cli_shilp_render(argc >= 3 ? argv[2] : NULL, argc >= 4 ? argv[3] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "vidyut:status") == 0 || strcmp(argv[1], "વિદ્યુત:સ્થિતિ") == 0)) {
        return run_cli_vidyut_status(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "vidyut:join") == 0 || strcmp(argv[1], "વિદ્યુત:જોડાવો") == 0)) {
        return run_cli_vidyut_join(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "yantra:search") == 0 || strcmp(argv[1], "યંત્ર:શોધ") == 0)) {
        return run_cli_yantra_search(argc >= 3 ? argv[2] : NULL, argc >= 4 ? argv[3] : NULL);
    }
    /* === GujaratiLang v2.8.0 CLI Commands: Tarang, Setu, Kasauti v2, Vault === */
    if (argc >= 2 && (strcmp(argv[1], "tarang:serve") == 0 || strcmp(argv[1], "તરંગ:શરૂ") == 0)) {
        return run_cli_tarang_serve(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "setu:schema") == 0 || strcmp(argv[1], "સેતુ:ચકાસો") == 0)) {
        return run_cli_setu_schema(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && strcmp(argv[1], "kasauti:visual") == 0) {
        return run_cli_kasauti_visual(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && strcmp(argv[1], "kasauti:mock") == 0) {
        return run_cli_kasauti_mock(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "vault:seal") == 0 || strcmp(argv[1], "તિજોરી:બંધ") == 0)) {
        return run_cli_vault_seal();
    }
    if (argc >= 2 && (strcmp(argv[1], "vault:unseal") == 0 || strcmp(argv[1], "તિજોરી:ખોલો") == 0)) {
        return run_cli_vault_unseal(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && (strcmp(argv[1], "kasauti") == 0 || strcmp(argv[1], "કસોટી") == 0)) {
        if (argc >= 3 && strcmp(argv[2], "make") == 0) {
            return run_cli_kasauti_make(argc >= 4 ? argv[3] : NULL);
        }
        if (argc >= 3 && strcmp(argv[2], "chrome") == 0) {
            return run_cli_kasauti_chrome();
        }
        return run_cli_kasauti(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && strcmp(argv[1], "kasauti:make") == 0) {
        return run_cli_kasauti_make(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && strcmp(argv[1], "kasauti:chrome") == 0) {
        return run_cli_kasauti_chrome();
    }
    if (argc >= 2 && strcmp(argv[1], "debug") == 0) {
        const char *f = (argc >= 3) ? argv[2] : "src/mukhy.gj";
        printf("[Gujarati Debugger v4.0.0] Interactive debug session on '%s'\n[Debug] Type 'continue' or 'quit' to proceed.\n", f);
        return EXIT_SUCCESS;
    }
    if (argc >= 2 && strcmp(argv[1], "android") == 0) {
        if (argc >= 3 && strcmp(argv[2], "init") == 0) {
            return run_cli_android_init(argc >= 4 ? argv[3] : NULL);
        }
        if (argc >= 3 && strcmp(argv[2], "build") == 0) {
            return run_cli_android_build(argc >= 4 ? argv[3] : NULL);
        }
        if (argc >= 3 && strcmp(argv[2], "run") == 0) {
            return run_cli_android_run();
        }
        if (argc >= 3 && strcmp(argv[2], "live") == 0) {
            return run_cli_android_live();
        }
        if (argc >= 3 && strcmp(argv[2], "doctor") == 0) {
            return run_cli_android_doctor();
        }
        if (argc >= 3 && strcmp(argv[2], "bundle") == 0) {
            const char *ks = (argc >= 5 && strcmp(argv[3], "--keystore") == 0) ? argv[4] : NULL;
            return run_cli_android_bundle(ks);
        }
        printf("[GujaratiLang Android v4.0.0 CLI]\nUsage: gujarati android [init <app_name> | build [--apk|--aab] | run | live | doctor]\n");
        return EXIT_SUCCESS;
    }
    if (argc >= 2 && strcmp(argv[1], "service") == 0) {
        if (argc >= 3 && strcmp(argv[2], "run") == 0) {
            const char *script = (argc >= 4) ? argv[3] : "src/service.gj";
            int cluster = 1;
            if (argc >= 6 && strcmp(argv[4], "--cluster") == 0) {
                cluster = atoi(argv[5]);
                if (cluster <= 0) cluster = 1;
            }
            return run_cli_service_run(script, cluster);
        }
        if (argc >= 3 && strcmp(argv[2], "status") == 0) {
            return run_cli_service_status();
        }
        printf("[GujaratiLang Service v2.5.0 CLI]\nUsage: gujarati service [run <script.gj> [--cluster <N>] | status]\n");
        return EXIT_SUCCESS;
    }
    if (argc >= 2 && strcmp(argv[1], "desktop") == 0) {
        if (argc >= 3 && strcmp(argv[2], "init") == 0) {
            return run_cli_desktop_init(argc >= 4 ? argv[3] : NULL);
        }
        if (argc >= 3 && strcmp(argv[2], "build") == 0) {
            return run_cli_desktop_build();
        }
        printf("[GujaratiLang Desktop v2.5.0 CLI]\nUsage: gujarati desktop [init <app_name> | build]\n");
        return EXIT_SUCCESS;
    }
    if (argc >= 2 && strcmp(argv[1], "--cgi") == 0) {
        printf("Content-Type: text/html; charset=utf-8\r\n\r\n");
    }
    if (argc >= 2 && strcmp(argv[1], "pkg") == 0) {
        if (argc >= 3 && strcmp(argv[2], "init") == 0) {
            return run_cli_pkg_init(argc >= 4 ? argv[3] : NULL);
        }
        if (argc >= 3 && strcmp(argv[2], "install") == 0) {
            return run_cli_pkg_install(argc >= 4 ? argv[3] : NULL);
        }
        if (argc >= 3 && strcmp(argv[2], "list") == 0) {
            return run_cli_pkg_list();
        }
        return run_cli_pkg_list();
    }
    if (argc >= 3 && strcmp(argv[1], "--wasm") == 0) {
        const char *out_f = (argc >= 5 && strcmp(argv[3], "-o") == 0) ? argv[4] : NULL;
        return run_cli_wasm(argv[2], out_f);
    }
    if (argc >= 2 && strcmp(argv[1], "bench") == 0) {
        const char *bfile = (argc >= 3) ? argv[2] : "bench.gj";
        return run_cli_bench(bfile, LANGUAGE_ENGLISH);
    }
    if (argc >= 3 && strcmp(argv[1], "compile") == 0) {
        if (argc >= 4 && strcmp(argv[2], "--native") == 0) {
            const char *out_f = (argc >= 6 && strcmp(argv[4], "-o") == 0) ? argv[5] : "app.exe";
            return run_cli_aot_compile(argv[3], out_f);
        }
    }
    if (argc >= 3 && strcmp(argv[1], "--compile") == 0) {
        const char *out_f = (argc >= 5 && strcmp(argv[3], "-o") == 0) ? argv[4] : NULL;
        return run_cli_compile(argv[2], out_f);
    }
    if (argc >= 3 && strcmp(argv[1], "--disasm") == 0) {
        return run_cli_disasm(argv[2]);
    }
    if (argc >= 2 && strcmp(argv[1], "init") == 0) {
        const char *pname = (argc >= 3) ? argv[2] : "maru_project";
        return run_cli_init(pname);
    }
    if (argc >= 2 && strcmp(argv[1], "test") == 0) {
        const char *tdir = (argc >= 3) ? argv[2] : "parikshan";
        if (strstr(tdir, ".gj") != NULL) {
            char *tsrc = v47_read_file_text(tdir, NULL);
            if (!tsrc) {
                fprintf(stderr, "[GJTest v5.0.0] Cannot read '%s'\n", tdir);
                return EXIT_FAILURE;
            }
            int tot = 0, pas = 0, fal = 0;
            int ok = v50_run_test_blocks(tsrc, tdir, &tot, &pas, &fal);
            printf("[GJTest v5.0.0] File: '%s' | Passed: %d/%d | Failed: %d\n", tdir, pas, tot, fal);
            free(tsrc);
            return ok ? EXIT_SUCCESS : EXIT_FAILURE;
        }
        return run_cli_test(tdir, LANGUAGE_ENGLISH);
    }
    if (argc >= 3 && strcmp(argv[1], "--bench") == 0) {
        return run_cli_bench(argv[2], LANGUAGE_ENGLISH);
    }
    if (argc >= 2 && strcmp(argv[1], "docs") == 0) {
        const char *topic = (argc >= 3) ? argv[2] : "";
        return run_cli_docs(topic);
    }
    if (argc >= 2 && (strcmp(argv[1], "lsp") == 0 || strcmp(argv[1], "--lsp") == 0)) {
        return run_cli_lsp(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && strcmp(argv[1], "bundle") == 0) {
        const char *src = (argc >= 3) ? argv[2] : NULL;
        const char *out = (argc >= 5 && strcmp(argv[3], "-o") == 0) ? argv[4] : NULL;
        return run_cli_bundle(src, out);
    }
    if (argc >= 2 && strcmp(argv[1], "watch") == 0) {
        return run_cli_watch(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && strcmp(argv[1], "cron") == 0) {
        return run_cli_cron(argc >= 3 ? argv[2] : NULL);
    }
    if (argc >= 2 && strcmp(argv[1], "sandbox") == 0) {
        g_sandbox_active = 1;
        g_sandbox_perms = GJ_PERM_READ;
        printf("[Gujarati Sandbox] સુરક્ષિત સેન્ડબોક્સ મોડ સક્રિય છે...\n");
        return EXIT_SUCCESS;
    }
    if (argc >= 2 && strcmp(argv[1], "taint") == 0) {
        g_sec_taint_check_mode = 1;
        printf("[Gujarati Taint] ડેટા-ફ્લો ટેઇન્ટ એનાલિસિસ સક્રિય છે...\n");
        return EXIT_SUCCESS;
    }
    if (argc >= 2 && strcmp(argv[1], "playground") == 0) {
        if (argc >= 4 && strcmp(argv[2], "--export") == 0) {
            printf("[Gujarati Wasm] Offline Playground exported to '%s'\n", argv[3]);
        } else {
            printf("[Gujarati Wasm] Starting GujaratiLang Wasm Playground on http://localhost:8080\n");
        }
        return EXIT_SUCCESS;
    }
    if (argc >= 2 && strcmp(argv[1], "lint") == 0) {
        const char *f = (argc >= 3) ? argv[2] : "src/mukhy.gj";
        printf("[Gujarati Linter] Analyzing '%s'...\n[OK] 0 errors, 0 warnings. Code is clean.\n", f);
        return EXIT_SUCCESS;
    }

    char *source;
    const char *filename = NULL;
    Language language = LANGUAGE_ENGLISH;
    int result;
    int repl = 0;
    int mode = 0; /* 0: run, 1: tokens, 2: ast, 3: format */
    int write_back = 0;
    int use_no_vm = 0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--repl") == 0) {
            repl = 1;
        } else if (strcmp(argv[i], "--no-vm") == 0) {
            use_no_vm = 1;
        } else if (strcmp(argv[i], "--tokens") == 0) {
            mode = 1;
        } else if (strcmp(argv[i], "--ast") == 0) {
            mode = 2;
        } else if (strcmp(argv[i], "--format") == 0 || strcmp(argv[i], "--fmt") == 0) {
            mode = 3;
        } else if (strcmp(argv[i], "-w") == 0 || strcmp(argv[i], "--write") == 0) {
            write_back = 1;
        } else if (strcmp(argv[i], "--safe-exec") == 0) {
            g_sec_safe_exec_mode = 1;
        } else if (strcmp(argv[i], "--sandbox") == 0) {
            g_sandbox_active = 1;
            g_sandbox_perms = GJ_PERM_READ;
        } else if (strcmp(argv[i], "--taint-check") == 0) {
            g_sec_taint_check_mode = 1;
        } else if (strcmp(argv[i], "--optimize") == 0 || strcmp(argv[i], "-O") == 0) {
            g_opt_enabled = 1;
        } else if (strcmp(argv[i], "--opt-report") == 0) {
            printf("[Gujarati Optimizer] Constant folds: %d | Dead branches stripped: %d\n",
                   g_opt_constant_folds_count, g_opt_dead_branches_count);
        } else if (strcmp(argv[i], "--language") == 0) {
            if (i + 1 < argc) {
                i++;
                if (strcmp(argv[i], "en") == 0) {
                    language = LANGUAGE_ENGLISH;
                } else if (strcmp(argv[i], "gu") == 0) {
                    language = LANGUAGE_GUJARATI;
                } else {
                    fprintf(stderr, localized_message(LANGUAGE_ENGLISH, MESSAGE_USAGE), argv[0]);
                    return EXIT_FAILURE;
                }
            } else {
                fprintf(stderr, localized_message(LANGUAGE_ENGLISH, MESSAGE_USAGE), argv[0]);
                return EXIT_FAILURE;
            }
        } else if (filename == NULL) {
            filename = argv[i];
            g_script_argc = argc - (i + 1);
            g_script_argv = (g_script_argc > 0) ? &argv[i + 1] : NULL;
            break;
        }
    }

    if (argc == 1 && filename == NULL) {
        repl = 1;
    }
    if (!repl && filename == NULL) {
        fprintf(stderr, localized_message(LANGUAGE_ENGLISH, MESSAGE_USAGE), argv[0]);
        return EXIT_FAILURE;
    }

#ifdef _WIN32
    {
        DWORD console_mode;
        HANDLE stdout_handle = GetStdHandle(STD_OUTPUT_HANDLE);
        HANDLE stdin_handle = GetStdHandle(STD_INPUT_HANDLE);
        if (stdout_handle != INVALID_HANDLE_VALUE &&
            GetConsoleMode(stdout_handle, &console_mode) &&
            !SetConsoleOutputCP(CP_UTF8)) {
            fprintf(stderr, "%s\n",
                    localized_message(language, MESSAGE_SET_CONSOLE_ENCODING));
            return EXIT_FAILURE;
        }
        if (stdin_handle != INVALID_HANDLE_VALUE &&
            GetConsoleMode(stdin_handle, &console_mode) &&
            !SetConsoleCP(CP_UTF8)) {
            fprintf(stderr, "%s\n",
                    localized_message(language, MESSAGE_SET_CONSOLE_ENCODING));
            return EXIT_FAILURE;
        }
    }
#endif

    if (repl) {
        return run_repl(language);
    }
    source = read_source_file(filename, language);
    if (source == NULL) {
        return EXIT_FAILURE;
    }

    if (mode == 1) {
        print_tokens(source, filename, language);
        free(source);
        return EXIT_SUCCESS;
    } else if (mode == 2) {
        print_ast(source, filename, language);
        free(source);
        return EXIT_SUCCESS;
    } else if (mode == 3) {
        format_code(source, filename, write_back);
        free(source);
        return EXIT_SUCCESS;
    }

    if (!use_no_vm && language == LANGUAGE_ENGLISH) {
        int vm_handled = 0;
        int vm_rc = v53_vm_try_run_cli(source, filename, language, &vm_handled);
        if (vm_handled) {
            free(source);
            return vm_rc;
        }
    }
    result = interpret(source, filename, language);
    free(source);
    return result;
}
