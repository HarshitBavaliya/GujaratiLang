# GujaratiLang v4.8.0: Vega-Doot (વેગ-દૂત) — HPApiClient Acceleration & Protocol Engine

> **Target Platform**: [HPApiClient (`hpapiclient.hp-square.com`)](https://hpapiclient.hp-square.com)  
> **Release**: v4.8.0 (*Veg, Jivant-Sarthi, Satya-GGUF & Vega-Doot*)  
> **Standard**: Pure ANSI C99, Zero External Dependencies, Zero Cloud AI Calls  
> **Starter Kit**: Kit 28 (`gujarati new my_hpapi --kit=hpapi` or `--kit=apiclient`)

---

## 1. What Vega-Doot Adds to HPApiClient

1. **CORS-Free Keep-Alive Companion Bridge (`gujarati api:bridge [port]`):**
   Bypass browser CORS/preflight limits when testing `localhost`, LAN APIs, and custom headers using native C connection pooling (`api_pool_create`, `api_request_exec`).
2. **Parallel Load & Latency Benchmarking (`gujarati api:bench [url] [reqs]`):**
   Compute `p50`, `p95`, `p99`, `avg_ms`, and `rps` at native speed (`api_load_bench`).
3. **Zero-Latency Importers & Code-Gen:**
   Parse cURL (`api_import_curl`), OpenAPI 3.0 (`api_import_openapi`), and Postman v2.1 (`api_import_postman`) specs, and export GujaratiLang / cURL / JS fetch code (`api_codegen`).
4. **Protocol Probes & Instant OpenAPI Mock Server (`gujarati api:mock [spec.json] [port]`):**
   Validate WebSocket RFC 6455 endpoints (`api_ws_probe`), parse SSE streams (`api_sse_tap`), generate GraphQL `__schema` introspection payloads (`api_graphql_introspect`), and define mock routes (`api_mock_route`).
5. **Offline AI Response Analyzer & Env Diff:**
   Detect secret/PII leaks (`sk-`, `AKIA`, `password`), infer JSON health & assertions (`api_response_analyze`), and diff staging vs production responses (`api_response_diff`) with zero external AI tokens.
