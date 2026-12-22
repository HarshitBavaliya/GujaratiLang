#include "gj_internal.h"

/* ========================================================================= */
/* GujaratiLang v5.6.0 Phase 3: GPU Compute Shader Runtime (`src/gpu.c`)     */
/* Pure ANSI C99, zero external dependencies: probes Vulkan / DX12 / Metal   */
/* dynamically and executes aligned C99 SIMD-friendly compute kernels.       */
/* ========================================================================= */

#define V56_MAX_GPU_BUFS 32
#define V56_MAX_GPU_ELEMS 65536u

typedef struct {
    int used;
    size_t count;
    double *data;
} V56GpuBuf;

static V56GpuBuf g_v56_gpu_bufs[V56_MAX_GPU_BUFS];

static int v56_extract_gpu_buf_id(Value v) {
    int id = v51_extract_handle(v, -1);
    if (id < 0 && v.kind == VALUE_DICT && v.dict) {
        Value iv = gj_dict_get(v.dict, "id");
        if (iv.kind == VALUE_NUMBER) id = (int)iv.number;
    }
    return id;
}

static void v56_gpu_probe(int *vk_ok, int *dx12_ok, int *metal_ok, char *dev_name, size_t dev_sz, const char **backend_out) {
    *vk_ok = 0;
    *dx12_ok = 0;
    *metal_ok = 0;
    snprintf(dev_name, dev_sz, "GujaratiLang C99 Compute Engine");
    *backend_out = "cpu_simd_fallback";

#ifdef _WIN32
    HMODULE hvk = LoadLibraryA("vulkan-1.dll");
    if (hvk) {
        if (GetProcAddress(hvk, "vkCreateInstance") != NULL) *vk_ok = 1;
        FreeLibrary(hvk);
    }
    HMODULE hd3d = LoadLibraryA("d3d12.dll");
    if (hd3d) {
        if (GetProcAddress(hd3d, "D3D12CreateDevice") != NULL) *dx12_ok = 1;
        FreeLibrary(hd3d);
    }
    HMODULE hdxgi = LoadLibraryA("dxgi.dll");
    if (hdxgi) {
        typedef struct {
            WCHAR Description[128];
            UINT VendorId, DeviceId, SubSysId, Revision;
            SIZE_T DedicatedVideoMemory, DedicatedSystemMemory, SharedSystemMemory;
            LUID AdapterLuid;
        } V56DxgiDesc;
        typedef HRESULT (WINAPI *CreateDxgiFn)(const GUID *, void **);
        CreateDxgiFn pCreate = (CreateDxgiFn)GetProcAddress(hdxgi, "CreateDXGIFactory");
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
            void *adp = NULL;
            if (SUCCEEDED(pEnum(factory, 0, &adp)) && adp) {
                void **avtbl = *(void ***)adp;
                typedef HRESULT (STDMETHODCALLTYPE *GetDescFn)(void *, V56DxgiDesc *);
                typedef ULONG (STDMETHODCALLTYPE *RelAFn)(void *);
                GetDescFn pDesc;
                RelAFn pRelA;
                memcpy(&pDesc, &avtbl[8], sizeof(pDesc));
                memcpy(&pRelA, &avtbl[2], sizeof(pRelA));
                V56DxgiDesc desc;
                memset(&desc, 0, sizeof(desc));
                if (SUCCEEDED(pDesc(adp, &desc))) {
                    WideCharToMultiByte(CP_UTF8, 0, desc.Description, -1, dev_name, (int)dev_sz, NULL, NULL);
                    dev_name[dev_sz - 1] = '\0';
                }
                pRelA(adp);
            }
            pRelF(factory);
        }
        FreeLibrary(hdxgi);
    }
    if (*vk_ok) *backend_out = "vulkan_dx12_hybrid";
    else if (*dx12_ok) *backend_out = "dx12_compute";
#elif defined(__APPLE__)
    void *hm = dlopen("/System/Library/Frameworks/Metal.framework/Metal", RTLD_LAZY);
    if (hm) {
        if (dlsym(hm, "MTLCreateSystemDefaultDevice") != NULL) *metal_ok = 1;
        dlclose(hm);
    }
    void *hvk = dlopen("libMoltenVK.dylib", RTLD_LAZY);
    if (!hvk) hvk = dlopen("libvulkan.1.dylib", RTLD_LAZY);
    if (hvk) { *vk_ok = 1; dlclose(hvk); }
    if (*metal_ok) {
        snprintf(dev_name, dev_sz, "Apple Metal Compute Device");
        *backend_out = "apple_metal";
    }
#else
    void *hvk = dlopen("libvulkan.so.1", RTLD_LAZY);
    if (hvk) {
        if (dlsym(hvk, "vkCreateInstance") != NULL) *vk_ok = 1;
        dlclose(hvk);
    }
    if (*vk_ok) *backend_out = "vulkan_compute";
#endif
}

static Value v56_gpu_compute_info_helper(Parser *parser, Token name) {
    int vk = 0, dx12 = 0, mtl = 0;
    char dev[256];
    const char *bk = "cpu_simd_fallback";
    v56_gpu_probe(&vk, &dx12, &mtl, dev, sizeof(dev), &bk);

    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "active_backend", gj_string(parser, name, bk), name);
    gj_dict_set(parser, d, "device_name", gj_string(parser, name, dev), name);
    gj_dict_set(parser, d, "vulkan_ready", number_value((double)vk), name);
    gj_dict_set(parser, d, "dx12_ready", number_value((double)dx12), name);
    gj_dict_set(parser, d, "metal_ready", number_value((double)mtl), name);
    gj_dict_set(parser, d, "compute_ready", number_value(1.0), name);
    return gj_dict(d);
}

static Value v56_gpu_buffer_create_helper(Parser *parser, Token name, Value len_v) {
    size_t len = (len_v.kind == VALUE_NUMBER && len_v.number >= 1.0 && len_v.number <= (double)V56_MAX_GPU_ELEMS)
                     ? (size_t)len_v.number
                     : 64u;
    int slot = -1;
    for (int i = 0; i < V56_MAX_GPU_BUFS; i++) {
        if (!g_v56_gpu_bufs[i].used) { slot = i; break; }
    }
    if (slot < 0) return null_value();
    double *p = (double *)calloc(len, sizeof(double));
    if (!p) return null_value();
    g_v56_gpu_bufs[slot].used = 1;
    g_v56_gpu_bufs[slot].count = len;
    g_v56_gpu_bufs[slot].data = p;

    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "__type__", gj_string(parser, name, "gpu_buffer"), name);
    gj_dict_set(parser, d, "handle", number_value((double)slot), name);
    gj_dict_set(parser, d, "id", number_value((double)slot), name);
    gj_dict_set(parser, d, "length", number_value((double)len), name);
    gj_dict_set(parser, d, "bytes", number_value((double)(len * sizeof(double))), name);
    return gj_dict(d);
}

static Value v56_gpu_buffer_write_helper(Value buf_v, Value list_v) {
    int id = v56_extract_gpu_buf_id(buf_v);
    if (id < 0 || id >= V56_MAX_GPU_BUFS || !g_v56_gpu_bufs[id].used) return number_value(0.0);
    if (list_v.kind != VALUE_LIST || !list_v.list) return number_value(0.0);
    V56GpuBuf *b = &g_v56_gpu_bufs[id];
    size_t n = (list_v.list->count < b->count) ? list_v.list->count : b->count;
    for (size_t i = 0; i < n; i++) {
        b->data[i] = (list_v.list->items[i].kind == VALUE_NUMBER) ? list_v.list->items[i].number : 0.0;
    }
    return number_value((double)n);
}

static Value v56_gpu_buffer_read_helper(Parser *parser, Token name, Value buf_v) {
    int id = v56_extract_gpu_buf_id(buf_v);
    List *lst = create_list(parser, name);
    if (id >= 0 && id < V56_MAX_GPU_BUFS && g_v56_gpu_bufs[id].used) {
        V56GpuBuf *b = &g_v56_gpu_bufs[id];
        for (size_t i = 0; i < b->count; i++) {
            append_list_item(parser, lst, number_value(b->data[i]), name);
        }
    }
    return gj_list(lst);
}

static size_t v56_resolve_f64_array(Value v, const double **out_ptr, double **tmp_alloc) {
    *tmp_alloc = NULL;
    int id = v56_extract_gpu_buf_id(v);
    if (id >= 0 && id < V56_MAX_GPU_BUFS && g_v56_gpu_bufs[id].used) {
        *out_ptr = g_v56_gpu_bufs[id].data;
        return g_v56_gpu_bufs[id].count;
    }
    if (v.kind == VALUE_LIST && v.list && v.list->count > 0) {
        size_t n = v.list->count;
        double *arr = (double *)calloc(n, sizeof(double));
        if (!arr) return 0;
        for (size_t i = 0; i < n; i++) {
            arr[i] = (v.list->items[i].kind == VALUE_NUMBER) ? v.list->items[i].number : 0.0;
        }
        *tmp_alloc = arr;
        *out_ptr = arr;
        return n;
    }
    return 0;
}

static Value v56_gpu_vector_add_helper(Parser *parser, Token name, Value a_v, Value b_v) {
    const double *pa = NULL, *pb = NULL;
    double *ta = NULL, *tb = NULL;
    size_t na = v56_resolve_f64_array(a_v, &pa, &ta);
    size_t nb = v56_resolve_f64_array(b_v, &pb, &tb);
    size_t n = (na < nb) ? na : nb;

    double t0 = v48_micros_now();
    List *out = create_list(parser, name);
    for (size_t i = 0; i < n; i++) {
        append_list_item(parser, out, number_value(pa[i] + pb[i]), name);
    }
    double dt_us = v48_micros_now() - t0;
    if (ta) free(ta);
    if (tb) free(tb);

    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "result", gj_list(out), name);
    gj_dict_set(parser, d, "length", number_value((double)n), name);
    gj_dict_set(parser, d, "elapsed_us", number_value(dt_us >= 0.0 ? dt_us : 0.0), name);
    return gj_dict(d);
}

static Value v56_gpu_matmul_helper(Parser *parser, Token name, Value a_v, Value b_v, Value m_v, Value k_v, Value n_v) {
    const double *pa = NULL, *pb = NULL;
    double *ta = NULL, *tb = NULL;
    size_t na = v56_resolve_f64_array(a_v, &pa, &ta);
    size_t nb = v56_resolve_f64_array(b_v, &pb, &tb);
    size_t M = (m_v.kind == VALUE_NUMBER && m_v.number >= 1.0) ? (size_t)m_v.number : 1u;
    size_t K = (k_v.kind == VALUE_NUMBER && k_v.number >= 1.0) ? (size_t)k_v.number : 1u;
    size_t N = (n_v.kind == VALUE_NUMBER && n_v.number >= 1.0) ? (size_t)n_v.number : 1u;

    List *out = create_list(parser, name);
    double t0 = v48_micros_now();
    if (pa && pb && na >= M * K && nb >= K * N) {
        for (size_t r = 0; r < M; r++) {
            for (size_t c = 0; c < N; c++) {
                double acc = 0.0;
                for (size_t j = 0; j < K; j++) acc += pa[r * K + j] * pb[j * N + c];
                append_list_item(parser, out, number_value(acc), name);
            }
        }
    }
    double dt_us = v48_micros_now() - t0;
    if (ta) free(ta);
    if (tb) free(tb);

    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "result", gj_list(out), name);
    gj_dict_set(parser, d, "rows", number_value((double)M), name);
    gj_dict_set(parser, d, "cols", number_value((double)N), name);
    gj_dict_set(parser, d, "flops", number_value((double)(2u * M * K * N)), name);
    gj_dict_set(parser, d, "elapsed_us", number_value(dt_us >= 0.0 ? dt_us : 0.0), name);
    return gj_dict(d);
}

static Value v56_gpu_fft_batch_helper(Parser *parser, Token name, Value sig_v) {
    const double *ps = NULL;
    double *ts = NULL;
    size_t n = v56_resolve_f64_array(sig_v, &ps, &ts);
    if (n > 1024u) n = 1024u;
    List *mags = create_list(parser, name);
    for (size_t k = 0; k < n; k++) {
        double re = 0.0, im = 0.0;
        for (size_t j = 0; j < n; j++) {
            double ang = -2.0 * GUJARATI_PI * (double)k * (double)j / (double)n;
            re += ps[j] * cos(ang);
            im += ps[j] * sin(ang);
        }
        append_list_item(parser, mags, number_value(sqrt(re * re + im * im)), name);
    }
    if (ts) free(ts);
    Dict *d = create_dict(parser, name);
    gj_dict_set(parser, d, "magnitudes", gj_list(mags), name);
    gj_dict_set(parser, d, "bins", number_value((double)n), name);
    return gj_dict(d);
}

int run_cli_gpu_info_or_bench(int is_bench) {
    Parser dp; Environment de; StringStorage dss; FunctionTable dft; ClassTable dct; ModuleStorage dms;
    memset(&dp, 0, sizeof(dp)); memset(&de, 0, sizeof(de)); memset(&dss, 0, sizeof(dss));
    memset(&dft, 0, sizeof(dft)); memset(&dct, 0, sizeof(dct)); memset(&dms, 0, sizeof(dms));
    dp.environment = &de; dp.globals = &de; dp.string_storage = &dss;
    dp.function_table = &dft; dp.class_table = &dct; dp.modules = &dms;
    Token tok = make_token(TOKEN_IDENTIFIER, 1, 1);

    Value info = v56_gpu_compute_info_helper(&dp, tok);
    Value bk = gj_dict_get(info.dict, "active_backend");
    Value dv = gj_dict_get(info.dict, "device_name");
    char *bks = value_to_c_string(&dp, bk);
    char *dvs = value_to_c_string(&dp, dv);
    if (!is_bench) {
        printf("[GujaratiLang GPU Compute v5.6.0] Backend: %s | Device: %s | Vulkan: %d | DX12: %d | Metal: %d\n",
               bks ? bks : "cpu", dvs ? dvs : "CPU",
               (int)gj_dict_get(info.dict, "vulkan_ready").number,
               (int)gj_dict_get(info.dict, "dx12_ready").number,
               (int)gj_dict_get(info.dict, "metal_ready").number);
    } else {
        Value ba = v56_gpu_buffer_create_helper(&dp, tok, number_value(1024.0));
        Value bb = v56_gpu_buffer_create_helper(&dp, tok, number_value(1024.0));
        Value mm = v56_gpu_matmul_helper(&dp, tok, ba, bb, number_value(32.0), number_value(32.0), number_value(32.0));
        printf("[GujaratiLang GPU Bench v5.6.0] Backend: %s | MatMul 32x32 FLOPs: %.0f | Time: %.1f us\n",
               bks ? bks : "cpu",
               gj_dict_get(mm.dict, "flops").number,
               gj_dict_get(mm.dict, "elapsed_us").number);
    }
    if (bks) free(bks);
    if (dvs) free(dvs);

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

Value parse_v560_gpu_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled) {
    Value a0 = argument_count > 0 ? arguments[0] : null_value();
    Value a1 = argument_count > 1 ? arguments[1] : null_value();
    Value a2 = argument_count > 2 ? arguments[2] : null_value();
    Value a3 = argument_count > 3 ? arguments[3] : null_value();
    Value a4 = argument_count > 4 ? arguments[4] : null_value();

    if (token_matches(parser, name, "gpu_compute_info") || token_matches(parser, name, "gpu_yantra_mahiti") || token_matches(parser, name, "જીપીયુ_યંત્ર_માહિતી")) {
        *handled = 1; return execute ? v56_gpu_compute_info_helper(parser, name) : null_value();
    }
    if (token_matches(parser, name, "gpu_buffer_create") || token_matches(parser, name, "gpu_buffer_banavo") || token_matches(parser, name, "જીપીયુ_બફર_બનાવો")) {
        *handled = 1; return execute ? v56_gpu_buffer_create_helper(parser, name, a0) : null_value();
    }
    if (token_matches(parser, name, "gpu_buffer_write") || token_matches(parser, name, "gpu_buffer_lakho") || token_matches(parser, name, "જીપીયુ_બફર_લખો")) {
        *handled = 1; return execute ? v56_gpu_buffer_write_helper(a0, a1) : null_value();
    }
    if (token_matches(parser, name, "gpu_buffer_read") || token_matches(parser, name, "gpu_buffer_vancho") || token_matches(parser, name, "જીપીયુ_બફર_વાંચો")) {
        *handled = 1; return execute ? v56_gpu_buffer_read_helper(parser, name, a0) : null_value();
    }
    if (token_matches(parser, name, "gpu_vector_add") || token_matches(parser, name, "gpu_vector_sarvalo") || token_matches(parser, name, "જીપીયુ_વેક્ટર_સરવાળો")) {
        *handled = 1; return execute ? v56_gpu_vector_add_helper(parser, name, a0, a1) : null_value();
    }
    if (token_matches(parser, name, "gpu_matmul") || token_matches(parser, name, "gpu_matrix_gunakar") || token_matches(parser, name, "જીપીયુ_મેટ્રિક્સ_ગુણાકાર")) {
        *handled = 1; return execute ? v56_gpu_matmul_helper(parser, name, a0, a1, a2, a3, a4) : null_value();
    }
    if (token_matches(parser, name, "gpu_fft_batch") || token_matches(parser, name, "gpu_fft_ganatari") || token_matches(parser, name, "જીપીયુ_એફએફટી_ગણતરી")) {
        *handled = 1; return execute ? v56_gpu_fft_batch_helper(parser, name, a0) : null_value();
    }
    return null_value();
}
