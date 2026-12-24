#ifndef GJ_INTERNAL_H
#define GJ_INTERNAL_H

#define _CRT_SECURE_NO_WARNINGS
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <stdint.h>
#include <ctype.h>
#include <signal.h>

#define GUJARATI_PI 3.14159265358979323846
#define GUJARATI_E  2.71828182845904523536

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <tlhelp32.h>
#include <direct.h>
#include <process.h>
#pragma comment(lib, "ws2_32.lib")
typedef SOCKET socket_t;
#define IS_INVALID_SOCKET(s) ((s) == INVALID_SOCKET)
#define CLOSE_SOCKET(s) closesocket(s)
#define STR_ICMP _stricmp
#define STR_NICMP _strnicmp
#else
#include <unistd.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <dlfcn.h>
#include <sys/wait.h>
#include <netdb.h>
#include <strings.h>
#include <fcntl.h>
#include <sys/mman.h>
#ifndef MAX_PATH
#define MAX_PATH 1024
#endif
typedef int socket_t;
#define IS_INVALID_SOCKET(s) ((s) < 0)
#define CLOSE_SOCKET(s) close(s)
#define STR_ICMP strcasecmp
#define STR_NICMP strncasecmp
#endif

typedef enum {
    TOKEN_EOF,
    TOKEN_START,
    TOKEN_END,
    TOKEN_PRINT,
    TOKEN_IF,
    TOKEN_WHILE,
    TOKEN_FOR,
    TOKEN_IN,
    TOKEN_RANGE,
    TOKEN_IMPORT,
    TOKEN_ELSE,
    TOKEN_ELSE_IF,
    TOKEN_AND,
    TOKEN_OR,
    TOKEN_NOT,
    TOKEN_NULL,
    TOKEN_ERROR,
    TOKEN_FATAL_ERROR,
    TOKEN_WARNING,
    TOKEN_FUNCTION,
    TOKEN_RETURN,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_STRING,
    TOKEN_PLUS,
    TOKEN_MINUS,
    TOKEN_STAR,
    TOKEN_SLASH,
    TOKEN_EQUAL,
    TOKEN_EQUAL_EQUAL,
    TOKEN_BANG_EQUAL,
    TOKEN_LESS,
    TOKEN_LESS_EQUAL,
    TOKEN_GREATER,
    TOKEN_GREATER_EQUAL,
    TOKEN_LEFT_PAREN,
    TOKEN_RIGHT_PAREN,
    TOKEN_COMMA,
    TOKEN_LEFT_BRACKET,
    TOKEN_RIGHT_BRACKET,
    TOKEN_LEFT_BRACE,
    TOKEN_RIGHT_BRACE,
    TOKEN_SEMICOLON,
    TOKEN_COLON,
    TOKEN_QUESTION,
    TOKEN_PERCENT,
    TOKEN_PLUS_EQUAL,
    TOKEN_MINUS_EQUAL,
    TOKEN_STAR_EQUAL,
    TOKEN_SLASH_EQUAL,
    TOKEN_PERCENT_EQUAL,
    TOKEN_CONST,
    TOKEN_BREAK,
    TOKEN_CONTINUE,
    TOKEN_TRY,
    TOKEN_CATCH,
    TOKEN_CLASS,
    TOKEN_NEW,
    TOKEN_EXTENDS,
    TOKEN_CONSTRUCTOR,
    TOKEN_DOT,
    TOKEN_TRUE,
    TOKEN_FALSE,
    TOKEN_INVALID
} TokenKind;

typedef struct {
    TokenKind kind;
    double number;
    size_t string_offset;
    size_t string_length;
    size_t source_offset;
    size_t line;
    size_t column;
} Token;

typedef enum {
    VALUE_NUMBER,
    VALUE_NULL,
    VALUE_STRING,
    VALUE_LIST,
    VALUE_DICT
} ValueKind;

typedef enum {
    LANGUAGE_ENGLISH,
    LANGUAGE_GUJARATI
} Language;

typedef enum {
    MESSAGE_UNSUPPORTED_STRING_ESCAPE,
    MESSAGE_UNTERMINATED_STRING,
    MESSAGE_INVALID_NUMBER,
    MESSAGE_UNEXPECTED_CHARACTER,
    MESSAGE_EXPECTED_RIGHT_PAREN,
    MESSAGE_EXPECTED_VALUE,
    MESSAGE_UNARY_NUMBER_REQUIRED,
    MESSAGE_ARITHMETIC_NUMBERS_REQUIRED,
    MESSAGE_DIVISION_BY_ZERO,
    MESSAGE_EXPECTED_BLOCK_OPEN,
    MESSAGE_EXPECTED_BLOCK_CLOSE,
    MESSAGE_EXPECTED_LIST_CLOSE,
    MESSAGE_EXPECTED_IF_OPEN,
    MESSAGE_EXPECTED_WHILE_OPEN,
    MESSAGE_EXPECTED_CONDITION_CLOSE,
    MESSAGE_CONDITION_TYPE,
    MESSAGE_EXPECTED_QUOTED_MESSAGE,
    MESSAGE_EXPECTED_DIAGNOSTIC_SEMICOLON,
    MESSAGE_WRITE_DIAGNOSTIC,
    MESSAGE_EXPECTED_STATEMENT,
    MESSAGE_EXPECTED_EXPRESSION_SEMICOLON,
    MESSAGE_WRITE_OUTPUT,
    MESSAGE_COMPARISON_NUMBERS_REQUIRED,
    MESSAGE_EXPECTED_ASSIGNMENT,
    MESSAGE_UNDEFINED_VARIABLE,
    MESSAGE_OUT_OF_MEMORY_FOR_VARIABLE,
    MESSAGE_LOGICAL_OPERANDS_REQUIRED,
    MESSAGE_EXPECTED_FUNCTION_NAME,
    MESSAGE_EXPECTED_FUNCTION_OPEN,
    MESSAGE_EXPECTED_PARAMETER,
    MESSAGE_EXPECTED_FUNCTION_CLOSE,
    MESSAGE_EXPECTED_FUNCTION_BODY,
    MESSAGE_DUPLICATE_FUNCTION,
    MESSAGE_UNDEFINED_FUNCTION,
    MESSAGE_WRONG_ARGUMENT_COUNT,
    MESSAGE_DUPLICATE_PARAMETER,
    MESSAGE_RETURN_OUTSIDE_FUNCTION,
    MESSAGE_OUT_OF_MEMORY_FOR_FUNCTION,
    MESSAGE_OUT_OF_MEMORY_FOR_ARGUMENTS,
    MESSAGE_EXPECTED_INPUT_PROMPT,
    MESSAGE_EXPECTED_LENGTH_STRING,
    MESSAGE_COULD_NOT_READ_INPUT,
    MESSAGE_OUT_OF_MEMORY_FOR_INPUT,
    MESSAGE_OUT_OF_MEMORY_FOR_STRING,
    MESSAGE_RESERVED_FUNCTION_NAME,
    MESSAGE_EXPECTED_SINGLE_COMMAND,
    MESSAGE_EXPECTED_PROGRAM_START,
    MESSAGE_EXPECTED_PROGRAM_END,
    MESSAGE_EXPECTED_END_OF_FILE,
    MESSAGE_COULD_NOT_OPEN_FILE,
    MESSAGE_COULD_NOT_READ_FILE,
    MESSAGE_OUT_OF_MEMORY,
    MESSAGE_FILE_CONTAINS_NUL,
    MESSAGE_SET_CONSOLE_ENCODING,
    MESSAGE_EXPECTED_LIST_INDEX,
    MESSAGE_INDEXED_VALUE_NOT_LIST,
    MESSAGE_LIST_INDEX_MUST_BE_INTEGER,
    MESSAGE_LIST_INDEX_OUT_OF_RANGE,
    MESSAGE_OUT_OF_MEMORY_FOR_LIST,
    MESSAGE_EXPECTED_FOR_OPEN,
    MESSAGE_EXPECTED_FOR_VARIABLE,
    MESSAGE_EXPECTED_IN,
    MESSAGE_EXPECTED_RANGE_END,
    MESSAGE_RANGE_NUMBERS_REQUIRED,
    MESSAGE_EXPECTED_LIST_FOR_LOOP,
    MESSAGE_EXPECTED_IMPORT_PATH,
    MESSAGE_EXPECTED_IMPORT_SEMICOLON,
    MESSAGE_CIRCULAR_IMPORT,
    MESSAGE_EXPECTED_SANKHYA_STRING,
    MESSAGE_COULD_NOT_PARSE_NUMBER,
    MESSAGE_EXPECTED_LIST_FOR_UMERO,
    MESSAGE_EXPECTED_STRING_FOR_KAPO,
    MESSAGE_EXPECTED_KAPO_INTEGER,
    MESSAGE_EXPECTED_STRING_FOR_SHODHO,
    MESSAGE_EXPECTED_SHODHO_INTEGER,
    MESSAGE_EXPECTED_LIST_FOR_KADHO,
    MESSAGE_KADHO_EMPTY_LIST,
    MESSAGE_EXPECTED_STRING_FOR_CASE,
    MESSAGE_EXPECTED_NUMERIC_MATH_ARGUMENT,
    MESSAGE_EXPECTED_LIST_FOR_ULTAVO,
    MESSAGE_EXPECTED_STRING_FOR_BHAG,
    MESSAGE_EXPECTED_LIST_AND_STRING_FOR_JODO,
    MESSAGE_EXPECTED_STRING_FOR_SAF,
    MESSAGE_NEGATIVE_SQUARE_ROOT,
    MESSAGE_EXPECTED_LIST_FOR_GOTHVO,
    MESSAGE_EXPECTED_STRING_FOR_BADLO,
    MESSAGE_EXPECTED_STRING_FOR_PREFIX_SUFFIX,
    MESSAGE_EXPECTED_LIST_FOR_SAMAVE_CHHE,
    MESSAGE_EXPECTED_STRING_FOR_PUNRAVARTAN,
    MESSAGE_EXPECTED_PUNRAVARTAN_INTEGER,
    MESSAGE_EXPECTED_LIST_FOR_TUKDO,
    MESSAGE_EXPECTED_TUKDO_INTEGER,
    MESSAGE_EXPECTED_LIST_FOR_STHAN,
    MESSAGE_EXPECTED_STHAN_INTEGER,
    MESSAGE_EXPECTED_LIST_FOR_MUKO,
    MESSAGE_EXPECTED_MUKO_INTEGER,
    MESSAGE_MUKO_INDEX_OUT_OF_RANGE,
    MESSAGE_EXPECTED_STRING_FOR_PADDING,
    MESSAGE_EXPECTED_PADDING_WIDTH_INTEGER,
    MESSAGE_EXPECTED_PAD_STRING,
    MESSAGE_SIMA_MIN_GREATER_THAN_MAX,
    MESSAGE_YADACHHIK_MIN_GREATER_THAN_MAX,
    MESSAGE_EXPECTED_INTEGER_YADACHHIK,
    MESSAGE_EXPECTED_LIST_FOR_VISTARO,
    MESSAGE_LAGHUGANAK_DOMAIN_ERROR,
    MESSAGE_LAGHUGANAK_BASE_ERROR,
    MESSAGE_EXPECTED_STRING_FOR_AKSHAR_KOD,
    MESSAGE_EXPECTED_AKSHAR_KOD_INTEGER,
    MESSAGE_AKSHAR_KOD_INDEX_OUT_OF_RANGE,
    MESSAGE_INVALID_UNICODE_CODEPOINT,
    MESSAGE_EXPECTED_YADI_BHARO_COUNT_INTEGER,
    MESSAGE_EXPECTED_LIST_FOR_SARVALO_YADI,
    MESSAGE_EXPECTED_NUMERIC_LIST_ELEMENTS,
    MESSAGE_EXPECTED_LIST_FOR_YADI_NYUNATAM,
    MESSAGE_EMPTY_LIST_FOR_YADI_NYUNATAM,
    MESSAGE_EXPECTED_NUMERIC_LIST_FOR_YADI_NYUNATAM,
    MESSAGE_EXPECTED_LIST_FOR_YADI_MAHATAM,
    MESSAGE_EMPTY_LIST_FOR_YADI_MAHATAM,
    MESSAGE_EXPECTED_NUMERIC_LIST_FOR_YADI_MAHATAM,
    MESSAGE_EXPECTED_LIST_OR_STRING_FOR_GANATARI,
    MESSAGE_EXPECTED_STRING_SECOND_FOR_GANATARI,
    MESSAGE_EXPECTED_STRING_FOR_DABE_KAPO,
    MESSAGE_EXPECTED_STRING_FOR_JAMNE_KAPO,
    MESSAGE_EXPECTED_STRING_FOR_VIBHAAJAN_PANKTI,
    MESSAGE_EXPECTED_STRING_FOR_AKSHARO,
    MESSAGE_EXPECTED_STRING_FOR_PARYAVARAN,
    MESSAGE_EXPECTED_EXIT_CODE_INTEGER,
    MESSAGE_EXPECTED_STRING_ASSERTION_MESSAGE,
    MESSAGE_ASSERTION_FAILED,
    MESSAGE_EXPECTED_STRING_FOR_SAMAVE_LAKHAN,
    MESSAGE_EXPECTED_STRING_FOR_FILE_PATH,
    MESSAGE_EXPECTED_STRING_FOR_FILE_CONTENT,
    MESSAGE_EXPECTED_COLON_AFTER_DICT_KEY,
    MESSAGE_EXPECTED_DICT_KEY_STRING,
    MESSAGE_EXPECTED_EVEN_DICT_ARGS,
    MESSAGE_EXPECTED_DICT_FOR_OPERATION,
    MESSAGE_BREAK_OUTSIDE_LOOP,
    MESSAGE_CONTINUE_OUTSIDE_LOOP,
    MESSAGE_EXPECTED_CATCH_AFTER_TRY,
    MESSAGE_EXPECTED_STRING_FOR_PHENKO,
    MESSAGE_EXPECTED_STRING_FOR_TARIKH,
    MESSAGE_EXPECTED_TIMESTAMP_NUMBER,
    MESSAGE_EXPECTED_SLEEP_MILLISECONDS,
    MESSAGE_EXPECTED_COLON_IN_TERNARY,
    MESSAGE_CANNOT_REASSIGN_CONSTANT,
    MESSAGE_VARIABLE_ALREADY_DECLARED,
    MESSAGE_EXPECTED_JSON_STRING,
    MESSAGE_INVALID_JSON,
    MESSAGE_EXPECTED_RADIX_INTEGER,
    MESSAGE_EXPECTED_RADIX_STRING,
    MESSAGE_EXPECTED_FUNCTION_FOR_MAP,
    MESSAGE_EXPECTED_FUNCTION_FOR_FILTER,
    MESSAGE_EXPECTED_FUNCTION_FOR_REDUCE,
    MESSAGE_EXPECTED_FUNCTION_FOR_FIND,
    MESSAGE_EXPECTED_LIST_FOR_FLATTEN,
    MESSAGE_EXPECTED_LISTS_FOR_ZIP,
    MESSAGE_EXPECTED_BASE64_STRING,
    MESSAGE_INVALID_BASE64,
    MESSAGE_EXPECTED_STRING_FOR_PATTERN,
    MESSAGE_EXPECTED_STRING_FOR_DISTANCE,
    MESSAGE_EXPECTED_MATRIX_LISTS,
    MESSAGE_EXPECTED_CLASS_NAME,
    MESSAGE_EXPECTED_PROPERTY_NAME,
    MESSAGE_UNDEFINED_CLASS,
    MESSAGE_USAGE
} MessageId;

typedef struct Value Value;
typedef struct Dict Dict;

typedef struct {
    Value *items;
    size_t count;
    size_t capacity;
} List;

struct Value {
    ValueKind kind;
    double number;
    size_t string_offset;
    size_t string_length;
    char *owned_string;
    const char *string_source;
    List *list;
    Dict *dict;
};

typedef struct {
    char *key;
    size_t key_length;
    Value value;
} DictEntry;

struct Dict {
    DictEntry *entries;
    size_t count;
    size_t capacity;
};

typedef struct {
    char **items;
    size_t count;
    size_t capacity;
    List **lists;
    size_t list_count;
    size_t list_capacity;
    Dict **dicts;
    size_t dict_count;
    size_t dict_capacity;
} StringStorage;

typedef struct {
    char *name;
    size_t name_length;
    Value value;
    int is_constant;
} Variable;

typedef struct Environment {
    Variable *variables;
    size_t variable_count;
    size_t variable_capacity;
    struct Environment *parent;
} Environment;

typedef struct {
    char *name;
    size_t name_length;
    size_t declaration_offset;
    const char *source;
    const char *filename;
    Token *parameters;
    size_t parameter_count;
    Token body_open;
} Function;

typedef struct {
    Function *items;
    size_t count;
    size_t capacity;
} FunctionTable;

typedef struct {
    char *name;
    size_t name_length;
    char *parent_name;
    size_t parent_length;
    FunctionTable methods;
    Function *constructor;
} Class;

typedef struct {
    Class *items;
    size_t count;
    size_t capacity;
} ClassTable;

typedef struct {
    char *path;
    char *source;
    int loading;
} Module;

typedef struct {
    Module *items;
    size_t count;
    size_t capacity;
} ModuleStorage;

typedef struct {
    const char *source;
    size_t offset;
    size_t line;
    size_t column;
    const char *filename;
    Language language;
    Environment *environment;
    Environment *globals;
    FunctionTable *function_table;
    ClassTable *class_table;
    StringStorage *string_storage;
    ModuleStorage *modules;
    Token current;
    int failed;
    int in_function;
    int returned;
    Value return_value;
    int loop_depth;
    int loop_broken;
    int loop_continued;
    int in_try;
    int error_caught;
    char *last_error_message;
} Parser;


#define GJC_MAGIC "\x7fGJC1"
#define GJ_PERM_NONE  0
#define GJ_PERM_READ  1
#define GJ_PERM_WRITE 2
#define GJ_PERM_NET   4
#define GJ_PERM_PROC  8
#define GJ_PERM_ALL   15

typedef struct {
    char *data;
    size_t length;
    size_t capacity;
    int failed;
} StringBuffer;


/* --- SHA-256 Implementation --- */
typedef struct {
    uint8_t data[64];
    uint32_t datalen;
    unsigned long long bitlen;
    uint32_t state[8];
} SHA256Context;

#define SHA256_ROTR(a,b) (((a) >> (b)) | ((a) << (32-(b))))
#define SHA256_CH(x,y,z) (((x) & (y)) ^ (~(x) & (z)))
#define SHA256_MAJ(x,y,z) (((x) & (y)) ^ ((x) & (z)) ^ ((y) & (z)))
#define SHA256_EP0(x) (SHA256_ROTR(x,2) ^ SHA256_ROTR(x,13) ^ SHA256_ROTR(x,22))
#define SHA256_EP1(x) (SHA256_ROTR(x,6) ^ SHA256_ROTR(x,11) ^ SHA256_ROTR(x,25))
#define SHA256_SIG0(x) (SHA256_ROTR(x,7) ^ SHA256_ROTR(x,18) ^ ((x) >> 3))
#define SHA256_SIG1(x) (SHA256_ROTR(x,17) ^ SHA256_ROTR(x,19) ^ ((x) >> 10))


typedef struct {
    uint32_t state[5];
    uint32_t count[2];
    unsigned char buffer[64];
} GJ_SHA1_CTX;

#define SHA1_ROTL(bits, word) (((word) << (bits)) | ((word) >> (32 - (bits))))


typedef struct {
    int width;
    int height;
    unsigned char *pixels; /* RGBA 4 bytes per pixel */
    unsigned char fill_r, fill_g, fill_b, fill_a;
    unsigned char stroke_r, stroke_g, stroke_b, stroke_a;
} GjCanvas;

#define MAX_GJ_CANVASES 32

enum {
    VEG_OP_HALT = 0,
    VEG_OP_CONST = 1,
    VEG_OP_LOAD = 2,
    VEG_OP_STORE = 3,
    VEG_OP_ADD = 4,
    VEG_OP_SUB = 5,
    VEG_OP_MUL = 6,
    VEG_OP_DIV = 7,
    VEG_OP_LT = 8,
    VEG_OP_GT = 9,
    VEG_OP_EQ = 10,
    VEG_OP_JMP = 11,
    VEG_OP_JMP_IF_FALSE = 12,
    VEG_OP_POP = 13,
    VEG_OP_CALL = 14,
    VEG_OP_RET = 15,
    VEG_OP_CALL_BUILTIN = 16,
    VEG_OP_NULL = 17,
    VEG_OP_STR_CONST = 18,
    VEG_OP_LIST = 19,
    VEG_OP_DICT = 20,
    VEG_OP_INDEX_GET = 21,
    VEG_OP_INDEX_SET = 22,
    VEG_OP_NEW = 23,
    VEG_OP_PROP_GET = 24,
    VEG_OP_PROP_SET = 25,
    VEG_OP_METHOD_CALL = 26,
    VEG_OP_CLOSURE = 27,
    VEG_OP_CALL_CLOSURE = 28,
    VEG_OP_PRINT = 29,
    VEG_OP_LE = 30,
    VEG_OP_GE = 31,
    VEG_OP_NE = 32,
    VEG_OP_NOT = 33,
    VEG_OP_MOD = 34,
    VEG_OP_CALL_N = 35
};

#define V51_MAX_WINDOWS 8
typedef struct {
    int used;
    int width;
    int height;
    int open;
    int headless;
    int quit_requested;
    unsigned long frame_count;
    double dt_sec;
    uint64_t last_tick_ms;
    char title[128];
#ifdef _WIN32
    HWND hwnd;
    unsigned char *bgra_buf;
    size_t bgra_cap;
#else
    void *x11_lib;
    void *x11_dpy;
    unsigned long x11_win;
    void *x11_gc;
    void *x11_img;
    unsigned char *x11_buf;
    size_t x11_cap;
    int x11_active;
#endif
} V51GameWindow;


/* Shared Cross-Module Globals */
extern int g_debug_trace;
extern int g_opt_constant_folds_count;
extern int g_opt_dead_branches_count;
extern int g_opt_enabled;
extern int g_sandbox_active;
extern unsigned int g_sandbox_perms;
extern int g_script_argc;
extern char **g_script_argv;
extern int g_sec_safe_exec_mode;
extern int g_sec_taint_check_mode;
extern int g_v47_dry_run_scaffold;

/* Shared Cross-Module Function Prototypes */
void advance_token(Parser *parser);
Value aes_decrypt_helper(Parser *parser, Token name, Value hex_v, Value key_v);
Value aes_encrypt_helper(Parser *parser, Token name, Value text_v, Value key_v);
Value ai_chat_helper(Parser *parser, Token name, Value msgs_v, Value model_v);
Value ai_completion_helper(Parser *parser, Token name, Value prompt_v, Value model_v);
Value ai_cosine_similarity_helper(Parser *parser, Token name, Value v1_v, Value v2_v);
Value ai_embedding_helper(Parser *parser, Token name, Value text_v, Value model_v);
Value ai_prompt_template_helper(Parser *parser, Token name, Value tpl_v, Value vars_v);
Value ai_tokenize_estimate_helper(Parser *parser, Token name, Value text_v);
int append_list_item(Parser *parser, List *list, Value value, Token token);
Value assert_eq_helper(Parser *parser, Token name, Value actual, Value expected, Value msg_v);
Value assert_throws_helper(Parser *parser, Token name, Value fn_v, Value msg_v);
Value assert_true_helper(Parser *parser, Token name, Value cond, Value msg_v);
int assign_variable(Parser *parser, Token name, Value value);
Value async_all_helper(Parser *parser, Token name, Value tasks_v);
Value async_await_helper(Parser *parser, Token name, Value task_v);
Value async_chalao_helper(Parser *parser, Token name, Value kary_val, Value arg_val, int has_arg);
Value async_parinam_helper(Parser *parser, Token name, Value handle_val, Value timeout_val, int has_timeout);
Value async_sleep_helper(Parser *parser, Token name, Value ms_v);
Value async_task_helper(Parser *parser, Token name, Value fn_v, Value args_v);
Value audio_beep_helper(Parser *parser, Token name, Value freq_v, Value dur_v);
Value audio_play_helper(Parser *parser, Token name, Value file_v);
char *base64_decode_str(const char *data, size_t input_length, size_t *output_length);
char *base64_encode_str(const unsigned char *data, size_t input_length, size_t *output_length);
Value bench_run_helper(Parser *parser, Token name, Value fn_v, Value iter_v);
Value buffer_create_helper(Parser *parser, Token name, Value size_v);
Value buffer_read_u8_helper(Parser *parser, Token name, Value buf_v, Value offset_v);
Value buffer_write_bytes_helper(Parser *parser, Token name, Value buf_v, Value offset_v, Value val_v);
Value bundle_info_helper(Parser *parser, Token name, Value path_v);
Value cache_create_helper(Parser *parser, Token name, Value ttl_v);
Value cache_del_helper(Parser *parser, Token name, Value cache_v, Value key_v);
Value cache_get_helper(Parser *parser, Token name, Value cache_v, Value key_v);
Value cache_set_helper(Parser *parser, Token name, Value cache_v, Value key_v, Value val_v, Value ttl_v);
Value cache_stats_helper(Parser *parser, Token name, Value cache_v);
size_t calc_levenshtein(const char *s1, size_t len1, const char *s2, size_t len2);
Value call_function(Parser *parser, Function function, const Value *arguments);
Value canvas_create_helper(Parser *parser, Token name, Value w_v, Value h_v);
Value canvas_draw_circle_helper(Parser *parser, Token name, Value cv_v, Value cx_v, Value cy_v, Value r_v);
Value canvas_draw_line_helper(Parser *parser, Token name, Value cv_v, Value x1_v, Value y1_v, Value x2_v, Value y2_v);
Value canvas_draw_rect_helper(Parser *parser, Token name, Value cv_v, Value x_v, Value y_v, Value w_v, Value h_v);
Value canvas_draw_text_helper(Parser *parser, Token name, Value cv_v, Value txt_v, Value x_v, Value y_v, Value sz_v);
Value canvas_fill_color_helper(Parser *parser, Token name, Value cv_v, Value hex_v);
Value canvas_info_helper(Parser *parser, Token name, Value cv_v);
Value canvas_save_bmp_helper(Parser *parser, Token name, Value cv_v, Value path_v);
Value canvas_stroke_color_helper(Parser *parser, Token name, Value cv_v, Value hex_v);
Value chart_terminal_bar_helper(Parser *parser, Token name, Value labels_val, Value values_val, Value max_w_val, int has_w);
Value chart_terminal_box_helper(Parser *parser, Token name, Value list_val);
Value chart_terminal_histogram_helper(Parser *parser, Token name, Value list_val, Value bins_val, int has_bins);
Value chart_terminal_scatter_helper(Parser *parser, Token name, Value x_val, Value y_val, Value w_val, Value h_val);
Value cloud_edge_kv_helper(Parser *parser, Token name, Value edge_v, Value key_v, Value val_v);
int compare_doubles_asc(const void *a, const void *b);
int compare_sort_values(Parser *parser, Value a, Value b);
int concatenate_strings(Parser *parser, Token operation, Value left, Value right, Value *result);
char *copy_string(const char *text);
char *copy_string_range(const char *src, size_t len);
char *copy_token_string(Parser *parser, Token token);
size_t copy_value_string(Parser *parser, Value value, char *output);
Dict *create_dict(Parser *parser, Token token);
List *create_list(Parser *parser, Token token);
Value cron_create_helper(Parser *parser, Token name, Value expr_v, Value handler_v);
Value cron_next_run_helper(Parser *parser, Token name, Value cron_v);
Value cron_start_helper(Parser *parser, Token name, Value cron_v);
Value cron_stop_helper(Parser *parser, Token name, Value cron_v);
Value db_bandh_helper(Parser *parser, Token name, Value db_id_val);
Value db_chalao_helper(Parser *parser, Token name, Value db_id_val, Value sql_val, Value params_val, int has_params);
Value db_count_helper(Parser *parser, Token name, Value db_id_val, Value table_val);
Value db_delete_helper(Parser *parser, Token name, Value tbl_v, Value where_v);
Value db_find_helper(Parser *parser, Token name, Value tbl_v, Value filter_v);
Value db_get_helper(Parser *parser, Token name, Value tbl_v);
Value db_insert_helper(Parser *parser, Token name, Value tbl_v, Value data_v);
Value db_kholo_helper(Parser *parser, Token name, Value filename_val);
Value db_pool_acquire_helper(Parser *parser, Token name, Value pool_v);
Value db_pool_create_helper(Parser *parser, Token name, Value conn_v, Value size_v);
Value db_shodho_helper(Parser *parser, Token name, Value db_id_val, Value sql_val, Value params_val, int has_params);
Value db_table_count_helper(Parser *parser, Token name, Value tbl_v);
Value db_update_helper(Parser *parser, Token name, Value tbl_v, Value data_v, Value where_v);
Value db_where_helper(Parser *parser, Token name, Value tbl_v, Value filter_v);
Value debug_breakpoint_helper(Parser *parser, Token name, Value msg_v);
Value debug_trace_helper(Parser *parser, Token name, Value flag_v);
int declare_variable(Parser *parser, Token name, Value value);
int declare_variable_ex(Parser *parser, Token name, Value value, int is_constant);
int declare_variable_raw(Parser *parser, const char *name, size_t name_length, Value value);
size_t decoded_string_length(Parser *parser, Value value);
Value df_describe_helper(Parser *parser, Token name, Value df_val);
Value df_filter_helper(Parser *parser, Token name, Value df_val, Value col_val, Value op_val, Value val_val);
Value df_group_by_helper(Parser *parser, Token name, Value df_val, Value grp_col_val, Value agg_col_val, Value agg_fn_val);
Value df_kholo_helper(Parser *parser, Token name, Value data_val);
Value df_to_csv_helper(Parser *parser, Token name, Value df_val);
Value dhwani_engine_init_helper(Parser *parser, Token name, Value sr_v, Value ch_v);
Value dhwani_mix_tracks_helper(Parser *parser, Token name, Value tr_v);
Value dhwani_reverb_apply_helper(Parser *parser, Token name, Value clip_v, Value room_v, Value damp_v);
Value dhwani_spatial_position_helper(Parser *parser, Token name, Value clip_v, Value lis_v, Value em_v);
Value dhwani_tone_generate_helper(Parser *parser, Token name, Value wave_v, Value freq_v, Value dur_v, Value vol_v);
int dict_delete(Dict *dict, const char *key, size_t key_len);
Value *dict_get(Dict *dict, const char *key, size_t key_len);
int dict_set(Parser *parser, Dict *dict, const char *key, size_t key_len, Value val, Token token);
Value dom_on_event_helper(Parser *parser, Token name, Value elem_v, Value ev_v, Value cb_v);
Value dom_select_helper(Parser *parser, Token name, Value sel_v);
Value dom_set_html_helper(Parser *parser, Token name, Value elem_v, Value html_v);
Value dom_set_style_helper(Parser *parser, Token name, Value elem_v, Value style_v);
Value dtree_fit_helper(Parser *parser, Token name, Value X_v, Value y_v);
Value dtree_predict_helper(Parser *parser, Token name, Value model_v, Value X_v);
Value ecs_entity_spawn_helper(Parser *parser, Token name, Value world_v, Value comp_v);
Value ecs_query_helper(Parser *parser, Token name, Value world_v, Value req_v);
Value ecs_system_register_helper(Parser *parser, Token name, Value world_v, Value sname_v, Value fn_v);
Value ecs_world_create_helper(Parser *parser, Token name);
Value event_emitter_helper(Parser *parser, Token name);
char *expand_env_string(const char *src, size_t len);
Value ffi_call_helper(Parser *parser, Token name, Value dll_val, Value func_val, Value args_val, int has_args);
Value file_picker_open_helper(Parser *parser, Token name);
Value file_picker_save_helper(Parser *parser, Token name);
Class *find_class(Parser *parser, Token name);
Class *find_class_by_name(Parser *parser, const char *name, size_t length);
Function *find_class_constructor(Parser *parser, Class *cls);
Function *find_class_method(Parser *parser, Class *cls, Token method_name);
Function *find_function(Parser *parser, Token name);
Variable *find_variable(Parser *parser, Token name);
void format_code(const char *source, const char *filename, int write_back);
char *format_template(Parser *parser, const char *fmt, size_t fmt_len, const Value *args, size_t arg_count, size_t *out_len);
int format_value_as_string(Parser *parser, Token name, Value value, Value *result);
void format_value_to_buffer(Parser *parser, Value value, StringBuffer *sb, List **ancestors, size_t depth);
void format_value_to_sb(Parser *parser, Value value, StringBuffer *sb, List **ancestors, size_t depth);
Value fs_is_symlink_safe_helper(Parser *parser, Token name, Value path_v);
Value fs_secure_delete_helper(Parser *parser, Token name, Value path_v, Value passes_v);
Value fs_temp_file_helper(Parser *parser, Token name, Value prefix_v);
Value fs_touch_helper(Parser *parser, Token name, Value path_v);
Value fs_unwatch_helper(Parser *parser, Token name, Value wid_v);
Value fs_watch_helper(Parser *parser, Token name, Value path_v, Value cb_v);
Value gati_body_add_helper(Parser *parser, Token name, Value world_v, Value type_v, Value mass_v, Value pos_v);
Value gati_collide_aabb_helper(Parser *parser, Token name, Value box_a_v, Value box_b_v);
Value gati_raycast_helper(Parser *parser, Token name, Value world_v, Value orig_v, Value dir_v, Value max_d_v);
Value gati_step_helper(Parser *parser, Token name, Value world_v, Value dt_v);
Value gati_world_create_helper(Parser *parser, Token name, Value grav_v);
char *generate_uuid_v4(void);
Value gj_dict(Dict *d);
Value gj_dict_get(Dict *d, const char *key);
void gj_dict_set(Parser *parser, Dict *d, const char *key, Value val, Token token);
Value gj_list(List *l);
void gj_sha1_final(unsigned char digest[20], GJ_SHA1_CTX *context);
void gj_sha1_init(GJ_SHA1_CTX *context);
void gj_sha1_update(GJ_SHA1_CTX *context, const unsigned char *data, size_t len);
Value gj_string(Parser *parser, Token name, const char *s);
Value gui_button_helper(Parser *parser, Token name, Value win_v, Value txt_v, Value x_v, Value y_v, Value w_v, Value h_v, Value cb_v);
Value gui_canvas_draw_helper(Parser *parser, Token name, Value win_v, Value shape_v, Value coords_v, Value color_v);
Value gui_event_loop_helper(Parser *parser, Token name, Value win_v, Value max_ticks_v);
Value gui_text_helper(Parser *parser, Token name, Value win_v, Value txt_v, Value x_v, Value y_v);
Value gui_window_create_helper(Parser *parser, Token name, Value title_v, Value w_v, Value h_v, Value flags_v);
Value gui_window_helper(Parser *parser, Token name, Value title_v, Value w_v, Value h_v);
Value hash_md5_helper(Parser *parser, Token name, Value data_v);
Value hex_decode_helper(Parser *parser, Token name, Value hex_v);
Value hex_encode_helper(Parser *parser, Token name, Value str_v);
char *hex_to_string(const char *hex, size_t len, size_t *out_len);
void hmac_sha256(const unsigned char *key, size_t key_len, const unsigned char *data, size_t data_len, unsigned char out[32]);
Value hmac_sha256_helper(Parser *parser, Token name, Value data_v, Value key_v);
Value html_saf_helper(Parser *parser, Token name, Value text_val);
Value http_get_helper(Parser *parser, Token name, Value url_v, Value headers_v);
Value http_post_helper(Parser *parser, Token name, Value url_v, Value body_v, Value headers_v);
Value image_create_helper(Parser *parser, Token name, Value w_v, Value h_v, Value fill_v);
Value image_filter_helper(Parser *parser, Token name, Value img_v, Value filter_v);
Value image_read_bmp_helper(Parser *parser, Token name, Value path_v);
Value image_resize_helper(Parser *parser, Token name, Value img_v, Value w_v, Value h_v);
Value image_terminal_helper(Parser *parser, Token name, Value img_v, Value w_v, Value h_v);
Value image_write_bmp_helper(Parser *parser, Token name, Value img_v, Value path_v);
Value ini_parse_string(Parser *parser, Token token, const char *ini, size_t len);
void init_network_if_needed(void);
char *int_to_bin_string(long long num);
char *int_to_hex_string(long long num);
int interpret(const char *source, const char *filename, Language language);
Value ipc_pipe_close_helper(Parser *parser, Token name, Value pipe_v);
Value ipc_pipe_connect_helper(Parser *parser, Token name, Value pipe_name_v);
Value ipc_pipe_create_helper(Parser *parser, Token name, Value pipe_name_v);
Value ipc_pipe_read_helper(Parser *parser, Token name, Value pipe_v, Value max_bytes_v);
Value ipc_pipe_write_helper(Parser *parser, Token name, Value pipe_v, Value data_v);
int is_builtin_function_name(Parser *parser, Token name);
void json_format_value(Parser *parser, Value value, StringBuffer *sb, List **ancestors, size_t depth);
Value jwt_banao_helper(Parser *parser, Token name, Value payload_val, Value secret_val);
Value jwt_tapas_helper(Parser *parser, Token name, Value token_val, Value secret_val);
Value kasauti_diff_visual_helper(Parser *parser, Token name, Value img1_v, Value img2_v, Value thresh_v);
Value kasauti_emulate_device_helper(Parser *parser, Token name, Value dev_v);
Value kasauti_har_export_helper(Parser *parser, Token name, Value sess_v, Value file_v);
Value kasauti_intercept_request_helper(Parser *parser, Token name, Value matcher_v, Value handler_v);
Value kasauti_lighthouse_audit_helper(Parser *parser, Token name, Value url_v);
Value kasauti_mock_http_helper(Parser *parser, Token name, Value url_v, Value resp_v);
Value khel3d_camera_set_helper(Parser *parser, Token name, Value scene_v, Value eye_v, Value target_v, Value up_v, Value fov_v);
Value khel3d_mesh_create_helper(Parser *parser, Token name, Value prim_v, Value params_v);
Value khel3d_node_transform_helper(Parser *parser, Token name, Value mesh_v, Value tr_v, Value rot_v, Value sc_v);
Value khel3d_render_wireframe_helper(Parser *parser, Token name, Value scene_v, Value w_v, Value h_v);
Value khel3d_scene_create_helper(Parser *parser, Token name, Value scene_name_v);
Value kmeans_fit_helper(Parser *parser, Token name, Value data_v, Value k_v);
Value kmeans_predict_helper(Parser *parser, Token name, Value model_v, Value point_v);
const char *localized_message(Language language, MessageId message);
Value lsp_hover_doc_helper(Parser *parser, Token name, Value sym_v);
Value lsp_lint_code_helper(Parser *parser, Token name, Value src_v);
Value lsp_semantic_tokens_helper(Parser *parser, Token name, Value src_v);
Value make_owned_string_value(Parser *parser, Token name, char *data, size_t length);
Token make_token(TokenKind kind, size_t line, size_t column);
Value math_eval_helper(Parser *parser, Token name, Value expr_val);
Value math_leaky_relu_helper(Parser *parser, Token name, Value x_val, Value alpha_val, int has_alpha);
Value math_tanh_helper(Parser *parser, Token name, Value x_val);
Value matrix_add(Parser *parser, Token name, Value m1, Value m2);
Value matrix_det_helper(Parser *parser, Token name, Value m_v);
Value matrix_determinant_helper(Parser *parser, Token name, Value mat_val);
Value matrix_dot_helper(Parser *parser, Token name, Value m1_v, Value m2_v);
Value matrix_eigen_helper(Parser *parser, Token name, Value m_v);
Value matrix_identity_helper(Parser *parser, Token name, Value size_val);
Value matrix_inv_helper(Parser *parser, Token name, Value m_v);
Value matrix_multiply(Parser *parser, Token name, Value m1, Value m2);
Value matrix_svd_helper(Parser *parser, Token name, Value m_v);
Value matrix_transpose_helper(Parser *parser, Token name, Value mat_val);
Value mem_canary_check_helper(Parser *parser, Token name, Value handle_v);
Value mem_guard_alloc_helper(Parser *parser, Token name, Value size_v);
Value mem_secure_free_helper(Parser *parser, Token name, Value handle_v);
Value mem_zero_helper(Parser *parser, Token name, Value target_v);
Value memory_info_helper(Parser *parser, Token name);
Value ml_accuracy_score_helper(Parser *parser, Token name, Value yt_v, Value yp_v);
Value ml_kmeans_clustering(Parser *parser, Token token, const List *data, size_t k, size_t max_iters);
Value ml_linear_regression(Parser *parser, Token token, const List *x, const List *y);
Value ml_naive_bayes_predict_helper(Parser *parser, Token name, Value model_val, Value test_val);
Value ml_naive_bayes_train_helper(Parser *parser, Token name, Value features_val, Value labels_val);
Value ml_tfidf_helper(Parser *parser, Token name, Value docs_val);
Value mutex_create_helper(Parser *parser, Token name);
Value mutex_lock_helper(Parser *parser, Token name, Value m_v);
Value mutex_unlock_helper(Parser *parser, Token name, Value m_v);
Value mysql_connect_helper(Parser *parser, Token name, Value conn_v);
Value mysql_query_helper(Parser *parser, Token name, Value conn_v, Value sql_v, Value params_v);
double next_random_double(void);
Value nlp_gujarati_token_helper(Parser *parser, Token name, Value text_val);
Value nlp_matra_kadho_helper(Parser *parser, Token name, Value text_val);
Value nlp_shabda_aavrutti_helper(Parser *parser, Token name, Value list_val);
Value nn_create_helper(Parser *parser, Token name, Value layers_val);
Value nn_forward_helper(Parser *parser, Token name, Value model_val, Value input_val);
Value nn_train_helper(Parser *parser, Token name, Value model_val, Value X_val, Value y_val, Value epochs_val, Value lr_val);
Value null_value(void);
Value number_value(double number);
Value opt_constant_fold_helper(Parser *parser, Token name, Value expr_v);
Value opt_dead_code_strip_helper(Parser *parser, Token name, Value code_v);
Value opt_inline_heuristic_helper(Parser *parser, Token name, Value fn_name_v);
Value opt_peephole_helper(Parser *parser, Token name, Value bc_v);
char *pad_string(const char *src, size_t src_len, size_t target_len, char pad_char, int is_left, size_t *out_len);
Value pad_string_value(Parser *parser, Token name, Value str_val, Value width_val, Value *opt_pad_val, int is_left);
Value parse_additive(Parser *parser, int execute);
int parse_block(Parser *parser, int execute);
Value parse_csv_string(Parser *parser, Token name, const char *csv, size_t len);
Value parse_expression(Parser *parser, int execute);
Value parse_json_value(Parser *parser, Token token, const char **p, int *err);
Value parse_v210_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v390_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v400_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v410_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v420_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v430_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v440_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v450_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v460_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v470_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v480_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v490_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v500_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v510_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
const char *path_basename(const char *path, size_t len);
Value path_canonical_helper(Parser *parser, Token name, Value path_v);
char *path_dirname(const char *path, size_t len);
const char *path_extension(const char *path, size_t len);
Value path_is_safe_helper(Parser *parser, Token name, Value path_v, Value base_v);
char *path_join(const char *a, size_t a_len, const char *b, size_t b_len);
Value path_safe_join_helper(Parser *parser, Token name, Value base_v, Value rel_v);
Value pg_connect_helper(Parser *parser, Token name, Value conn_v);
Value pg_query_helper(Parser *parser, Token name, Value conn_v, Value sql_v, Value params_v);
Value pkg_info_helper(Parser *parser, Token name, Value pkg_name_v);
Value pkg_load_helper(Parser *parser, Token name, Value pkg_name_v);
int platform_folder_create(const char *path);
int platform_folder_exists(const char *path);
List *platform_folder_list(Parser *parser, Token name, const char *path);
Value pravah_commit_helper(Parser *parser, Token name, Value cons_v);
Value pravah_poll_helper(Parser *parser, Token name, Value cons_v, Value timeout_v);
Value pravah_send_helper(Parser *parser, Token name, Value prod_v, Value topic_v, Value msg_v, Value key_v);
void print_ast(const char *source, const char *filename, Language language);
void print_tokens(const char *source, const char *filename, Language language);
Value process_run_helper(Parser *parser, Token name, Value cmd_v);
Value profile_cpu_start_helper(Parser *parser, Token name);
Value profile_cpu_stop_helper(Parser *parser, Token name);
Value punycode_decode_helper(Parser *parser, Token name, Value puny_v);
Value punycode_encode_helper(Parser *parser, Token name, Value domain_v);
Value raft_log_append_helper(Parser *parser, Token name, Value clust_v, Value entry_v);
Value read_file_lines(Parser *parser, Token name, const char *path);
int read_input_line(Parser *parser, Token name, Value prompt, Value *result);
char *read_source_file(const char *filename, Language language);
Value regex_all_helper(Parser *parser, Token name, Value pat_v, Value txt_v);
Value regex_find_helper(Parser *parser, Token name, Value pat_v, Value txt_v);
Value regex_match_helper(Parser *parser, Token name, Value pat_v, Value txt_v);
Value regex_replace_helper(Parser *parser, Token name, Value pat_v, Value repl_v, Value txt_v);
Value regex_split_helper(Parser *parser, Token name, Value pat_v, Value txt_v);
Value render_template_helper(Parser *parser, Token name, Value tmpl_val, Value ctx_val);
void report_error(Parser *parser, size_t line, size_t column, MessageId message);
void report_runtime_error(Parser *parser, Token token, MessageId message, int execute);
Function *resolve_callee_function(Parser *parser, Value func_val);
int resolve_list_index(Parser *parser, Value list_value, Value index_value, Token token, size_t *index);
Value router_create_helper(Parser *parser, Token name);
Value router_get_helper(Parser *parser, Token name, Value router_v, Value path_v, Value handler_v);
Value router_match_helper(Parser *parser, Token name, Value router_v, Value method_v, Value path_v);
Value router_post_helper(Parser *parser, Token name, Value router_v, Value path_v, Value handler_v);
Value router_use_helper(Parser *parser, Token name, Value router_v, Value mw_v);
Value rpc_call_helper(Parser *parser, Token name, Value client_v, Value method_v, Value args_v);
Value rpc_client_close_helper(Parser *parser, Token name, Value client_v);
Value rpc_client_connect_helper(Parser *parser, Token name, Value host_v, Value port_v);
Value rpc_server_create_helper(Parser *parser, Token name, Value port_v, Value methods_v);
Value rpc_server_listen_helper(Parser *parser, Token name, Value srv_v);
int run_cli_android_build(const char *format);
int run_cli_android_bundle(const char *keystore_file);
int run_cli_android_doctor(void);
int run_cli_android_init(const char *app_name);
int run_cli_android_live(void);
int run_cli_android_run(void);
int run_cli_aot_compile(const char *src_file, const char *out_file);
int run_cli_api_bench(const char *url_str, const char *reqs_str);
int run_cli_api_bridge(const char *port_str);
int run_cli_api_mock(const char *spec_path, const char *port_str);
int run_cli_api_run(const char *col_path);
int run_cli_arrow_ipc(const char *ipc_f);
int run_cli_assets_cook(const char *target);
int run_cli_ast_dump(const char *target_file);
int run_cli_audio_play(const char *target);
int run_cli_audio_synth(const char *score_f, const char *out_wav);
int run_cli_blender_check(void);
int run_cli_blender_render(const char *py_path, const char *out_mp4, int dry_run);
int run_cli_bundle(const char *src_file, const char *out_file);
int run_cli_cas_solve(const char *expr_s);
int run_cli_cfd_simulate(const char *cfg_f);
int run_cli_check_borrow(const char *target);
int run_cli_check_race(const char *target);
int run_cli_climate_model(const char *scenario_f);
int run_cli_cloud_deploy(const char *entry);
int run_cli_cloud_status(void);
int run_cli_columnar_query(const char *target);
int run_cli_compile(const char *source_filename, const char *out_filename);
int run_cli_compile_bc(const char *in_file, const char *out_file);
int run_cli_contract_check(const char *target);
int run_cli_cron(const char *file);
int run_cli_crypto_hash(const char *target);
int run_cli_desktop_build(void);
int run_cli_desktop_init(const char *name);
int run_cli_did_resolve(const char *target);
int run_cli_disasm(const char *filename);
int run_cli_drishti_flamegraph(const char *target);
int run_cli_drishti_trace(const char *target);
int run_cli_drone_telemetry(const char *target);
int run_cli_dsp_fft(const char *sig_f);
int run_cli_dtn_route(const char *target);
int run_cli_erp_balance(const char *target);
int run_cli_etl_pipeline(const char *target);
int run_cli_ffi_inspect(const char *target);
int run_cli_fmt(const char *fpath, int write_in_place, int check_only);
int run_cli_game_run(const char *target);
int run_cli_garvi_watch(const char *target_file);
int run_cli_gguf_inspect(const char *gguf_path);
int run_cli_gguf_run(const char *model_path);
int run_cli_gjbc_exec(const char *path);
int run_cli_gjx(const char *target, int allow_remote, int dry_run);
int run_cli_graph_query(const char *ttl_f);
int run_cli_grid_flow(const char *net_f);
int run_cli_gst_calc(const char *amt_str, const char *rate_str, const char *inter_str);
int run_cli_http_serve(const char *port_str);
int run_cli_ipfs_hash(const char *target);
int run_cli_kasauti(const char *test_path);
int run_cli_kasauti_chrome(void);
int run_cli_kasauti_make(const char *name);
int run_cli_kasauti_mock(const char *port_str);
int run_cli_kasauti_visual(const char *path);
int run_cli_kavach_audit(void);
int run_cli_kavach_monitor(void);
int run_cli_kernel_audit(void);
int run_cli_kosh_add(const char *pkg, const char *ver);
int run_cli_kosh_init(const char *name);
int run_cli_kosh_install(void);
int run_cli_kosh_run_script(const char *script_name, const char *manifest_path, int dry_run);
int run_cli_kosh_verify(void);
int run_cli_ledger_audit(const char *target);
int run_cli_llm_chat(const char *target);
int run_cli_llm_eval(const char *model_path);
int run_cli_llm_finetune(const char *dataset_path);
int run_cli_llm_infer(const char *model_path);
int run_cli_llm_serve(const char *model_path, const char *port_str);
int run_cli_lsp(const char *arg);
int run_cli_mandhan_migrate(void);
int run_cli_mandhan_rollback(void);
int run_cli_mandhan_seed(void);
int run_cli_mapreduce_job(const char *target);
int run_cli_mesh_drain(const char *target);
int run_cli_mesh_simulate(const char *target);
int run_cli_mesh_status(void);
int run_cli_motor_tune(const char *target);
int run_cli_new_starter_kit(const char *proj_name, const char *kit_type);
int run_cli_nn_train(const char *model_f, const char *data_f);
int run_cli_nyay_deploy(const char *target);
int run_cli_ocean_tide(const char *station_f);
int run_cli_orbit_track(const char *tle_file, const char *station_coords);
int run_cli_orderbook_trade(const char *target);
int run_cli_p2p_join(const char *target);
int run_cli_pavan_ps(void);
int run_cli_pavan_spawn(const char *target);
int run_cli_pdf_generate(const char *in_file, const char *out_file);
int run_cli_physics_simulate(const char *target);
int run_cli_pq_audit(const char *url, int live);
int run_cli_pq_proxy(const char *port_str, int listen_mode, int once_mode);
int run_cli_pqc_genkey(void);
int run_cli_pqc_keypair(const char *algo);
int run_cli_pravah_consume(const char *topic);
int run_cli_pravah_stream(const char *topic);
int run_cli_process_kill(int pid);
int run_cli_process_list(void);
int run_cli_prover_prove(const char *fol_f);
int run_cli_quantum_simulate(const char *circuit_f);
int run_cli_raft_quorum(void);
int run_cli_raft_stepdown(void);
int run_cli_rag_index(const char *target);
int run_cli_rag_query(const char *query_text);
int run_cli_ros2_node(const char *target);
int run_cli_rtos_profile(const char *script_f);
int run_cli_saransh_apk(const char *src_file, const char *out_file);
int run_cli_saransh_exe(const char *src_file, const char *out_file);
int run_cli_sarthi_boot(const char *profile_path);
int run_cli_sarthi_hud(const char *port_str);
int run_cli_sarthi_status(void);
int run_cli_scan_parallel(const char *target, int threads);
int run_cli_seismic_locate(const char *stations_f);
int run_cli_service_run(const char *script_file, int cluster_size);
int run_cli_service_status(void);
int run_cli_setu_schema(const char *schema_file);
int run_cli_shilp_render(const char *file, const char *out);
int run_cli_simd_bench(const char *size_str);
int run_cli_slam_map(const char *target);
int run_cli_speech_mfcc(const char *audio_f);
int run_cli_swarm_run(const char *goal);
int run_cli_swarm_status(const char *state_file);
int run_cli_swaroop_cluster(void);
int run_cli_swaroop_top(void);
int run_cli_tarang_serve(const char *port_str);
int run_cli_template_android(const char *app_name);
int run_cli_template_desktop(const char *app_name);
int run_cli_template_web(const char *app_name);
int run_cli_tokenizer_encode(const char *text_target);
int run_cli_ts_aggregate(const char *target);
int run_cli_underbash_serve(int port, int listen_mode, int once_mode);
int run_cli_vault_seal(void);
int run_cli_vault_unseal(const char *key);
int run_cli_verify_formal(const char *target);
int run_cli_vidya_lsp(const char *arg);
int run_cli_vidyut_join(const char *peer);
int run_cli_vidyut_status(const char *node);
int run_cli_vision_detect(const char *img_f);
int run_cli_vision_scan(const char *target);
int run_cli_vm_bench(const char *iters_str);
int run_cli_vm_disasm(const char *path);
int run_cli_wasm(const char *in_file, const char *out_file);
int run_cli_wasm_compile(const char *in_file, const char *out_file);
int run_cli_watch(const char *file);
int run_cli_watch_dir(const char *target);
int run_cli_weather_forecast(const char *grid_f);
int run_cli_web_bundle_ex(const char *src_path, const char *out_html, const char *title, int is_game);
int run_cli_yantra_search(const char *idx, const char *query);
int run_cli_zk_prove(const char *sec_str, const char *min_str, const char *max_str);
int run_cli_zk_verify(const char *proof);
char *run_curl_command(const char *cmd);
Value run_micro_web_server(Parser *parser, Token name, Value port_val, Value router_val, Value max_req_val);
int run_repl(Language language);
Value samay_antare_helper(Parser *parser, Token name, Value ms_val, Value kary_val, Value count_val, Value arg_val, int has_arg);
Value samay_pachhi_helper(Parser *parser, Token name, Value ms_val, Value kary_val, Value arg_val, int has_arg);
Value samvad_chat_helper(Parser *parser, Token name, Value model_v, Value msgs_v);
Value samvad_stream_helper(Parser *parser, Token name, Value model_v, Value prompt_v, Value cb_v);
Value samvad_tool_register_helper(Parser *parser, Token name, Value tool_name_v, Value fn_v, Value schema_v);
Value sandbox_check_perm_helper(Parser *parser, Token name, Value perm_v);
Value sandbox_enter_helper(Parser *parser, Token name, Value perm_v);
Value sandbox_set_max_memory_helper(Parser *parser, Token name, Value mem_v);
Value sandbox_set_timeout_helper(Parser *parser, Token name, Value timeout_v);
void sb_append(StringBuffer *sb, const char *str, size_t len);
void sb_init(StringBuffer *sb);
Token scan_token(Parser *parser);
Value sec_audit_log_helper(Parser *parser, Token name, Value event_v, Value sev_v);
Value sec_crc32_helper(Parser *parser, Token name, Value data_v);
Value sec_exec_restricted_helper(Parser *parser, Token name, Value cmd_v);
Value sec_json_safe_helper(Parser *parser, Token name, Value json_v, Value max_depth_v);
Value sec_mask_sensitive_helper(Parser *parser, Token name, Value text_v, Value mask_v, Value keep_v);
Value sec_sanitize_shell_helper(Parser *parser, Token name, Value cmd_v);
Value sec_shell_escape_helper(Parser *parser, Token name, Value arg_v);
Value sec_token_compare_helper(Parser *parser, Token name, Value a_v, Value b_v);
Value sec_validate_binary_helper(Parser *parser, Token name, Value bin_v);
Value sec_verify_hmac_helper(Parser *parser, Token name, Value data_v, Value key_v, Value exp_v);
Value server_close_helper(Parser *parser, Token name, Value server_v);
Value server_create_helper(Parser *parser, Token name, Value port_v, Value handler_v);
Value server_listen_helper(Parser *parser, Token name, Value server_v, Value max_reqs_v);
void set_prng_seed(unsigned long long seed);
Value setu_dataloader_helper(Parser *parser, Token name, Value batch_fn_v);
Value setu_federation_helper(Parser *parser, Token name, Value services_v);
Value setu_graphiql_html_helper(Parser *parser, Token name);
Value setu_mutation_helper(Parser *parser, Token name, Value schema_v, Value m_v, Value vars_v);
Value setu_query_helper(Parser *parser, Token name, Value schema_v, Value q_v, Value vars_v);
Value setu_schema_helper(Parser *parser, Token name, Value type_defs_v, Value resolvers_v);
Value setu_subscription_helper(Parser *parser, Token name, Value schema_v, Value sub_v, Value cb_v);
Value sha1_hash_helper(Parser *parser, Token name, Value text_val);
void sha256_final(SHA256Context *ctx, uint8_t hash[]);
char *sha256_hash_string(const char *input, size_t len);
void sha256_init(SHA256Context *ctx);
void sha256_update(SHA256Context *ctx, const uint8_t data[], size_t len);
Value shilp_draw_path_helper(Parser *parser, Token name, Value scene_v, Value path_v, Value style_v);
Value shilp_draw_text_helper(Parser *parser, Token name, Value scene_v, Value text_v, Value x_v, Value y_v, Value font_v);
Value shilp_export_png_helper(Parser *parser, Token name, Value scene_v, Value path_v);
Value shilp_export_svg_helper(Parser *parser, Token name, Value scene_v, Value path_v);
Value signal_trap_helper(Parser *parser, Token name, Value sig_v, Value cb_v);
void skip_json_whitespace(const char **p);
Value sound_beep_helper(Parser *parser, Token name, Value freq_v, Value dur_v);
Value sound_melody_helper(Parser *parser, Token name, Value notes_v, Value tempo_v);
Value sound_play_file_helper(Parser *parser, Token name, Value path_v);
Value sovereign_task_decompose_helper(Parser *parser, Token name, Value goal_v);
Value sql_prepare_helper(Parser *parser, Token name, Value sql_v, Value params_v);
Value stat_correlation_helper(Parser *parser, Token name, Value l1_v, Value l2_v);
Value stat_median_helper(Parser *parser, Token name, Value list_v);
Value stat_normal_cdf_helper(Parser *parser, Token name, Value x_v, Value mu_v, Value sig_v);
Value stat_pearson_helper(Parser *parser, Token name, Value x_val, Value y_val);
Value stat_quartiles_helper(Parser *parser, Token name, Value list_v);
Value stat_stdev_helper(Parser *parser, Token name, Value list_v);
Value stat_zscore_helper(Parser *parser, Token name, Value list_val);
int store_input_string(Parser *parser, Token name, char *input);
int store_owned_string(Parser *parser, Token operation, char *string);
char *string_capitalize_first(const char *src, size_t len);
size_t string_codepoint_length(Parser *parser, Value value);
size_t string_count_substring(const char *src, size_t src_len, const char *sub, size_t sub_len);
char *string_repeat(const char *src, size_t src_len, size_t count, size_t *out_len);
char *string_replace_all(const char *src, const char *target, const char *replacement);
char *string_to_title_case(const char *src, size_t len);
int string_values_equal(Parser *parser, Value left, Value right);
Value suraksha_api_key_rotate_helper(Parser *parser, Token name, Value key_id_v);
Value suraksha_oauth_provider_helper(Parser *parser, Token name, Value cfg_v);
Value suraksha_rbac_can_helper(Parser *parser, Token name, Value role_v, Value perm_v);
Value suraksha_rbac_role_helper(Parser *parser, Token name, Value role_v, Value perms_v);
Value suraksha_vault_decrypt_helper(Parser *parser, Token name, Value key_id_v, Value cipher_v);
Value suraksha_vault_encrypt_helper(Parser *parser, Token name, Value key_id_v, Value payload_v);
Value swaroop_actor_send_helper(Parser *parser, Token name, Value actor_v, Value msg_v);
Value sys_cpu_cores_helper(Parser *parser, Token name);
Value sys_disk_space_helper(Parser *parser, Token name, Value path_v);
Value sys_lts_info_helper(Parser *parser, Token name);
Value sys_memory_usage_helper(Parser *parser, Token name);
Value taint_check_helper(Parser *parser, Token name, Value val_v);
Value taint_cleanse_helper(Parser *parser, Token name, Value val_v);
Value taint_mark_helper(Parser *parser, Token name, Value val_v, Value tag_v);
Value taint_report_helper(Parser *parser, Token name);
Value tarang_room_join_helper(Parser *parser, Token name, Value client_v, Value room_v);
Value tarang_room_leave_helper(Parser *parser, Token name, Value client_v, Value room_v);
Value tarang_sse_stream_helper(Parser *parser, Token name, Value resp_v, Value ev_v, Value data_v);
Value tarang_ws_broadcast_helper(Parser *parser, Token name, Value chan_v, Value msg_v);
Value tarang_ws_client_helper(Parser *parser, Token name, Value url_v);
Value tarang_ws_send_helper(Parser *parser, Token name, Value client_v, Value msg_v);
Value tarang_ws_server_helper(Parser *parser, Token name, Value port_v, Value on_conn_v);
Value thread_id_helper(void);
Value thread_join_helper(Parser *parser, Token name, Value th_v);
Value thread_pool_helper(Parser *parser, Token name, Value count_v);
Value thread_spawn_helper(Parser *parser, Token name, Value fn_v, Value args_v);
int token_matches(Parser *parser, Token token, const char *text);
Value totp_generate_helper(Parser *parser, Token name, Value secret_v, Value time_v);
Value totp_verify_helper(Parser *parser, Token name, Value code_v, Value secret_v, Value win_v, Value tm_v);
Value tx_begin_helper(Parser *parser, Token name, Value conn_v);
Value tx_commit_helper(Parser *parser, Token name, Value conn_v);
Value tx_rollback_helper(Parser *parser, Token name, Value conn_v);
Value ui_dispatch_event_helper(Parser *parser, Token name, Value comp_v, Value ev_v, Value data_v);
Value ui_navigate_helper(Parser *parser, Token name, Value screen_v, Value args_v);
Value ui_pop_helper(Parser *parser, Token name);
Value ui_state_helper(Parser *parser, Token name, Value init_v);
Value url_banao_helper(Parser *parser, Token name, Value base_val, Value params_val);
char *url_decode(const char *src, size_t len);
char *url_encode(const char *src, size_t len);
size_t utf8_codepoint_to_byte_offset(const char *str, size_t str_len, size_t target_cp);
unsigned int utf8_decode_codepoint(const char *bytes, size_t len);
size_t utf8_encode_codepoint(unsigned int cp, char *out_bytes);
Value utf8_normalize_helper(Parser *parser, Token name, Value str_v, Value form_v);
size_t utf8_total_codepoints(const char *str, size_t str_len);
int v47_extract_json_string(const char *json, const char *key, char *out, size_t out_sz);
void v47_mkdir_p(const char *path);
char *v47_read_file_text(const char *path, size_t *out_len);
int v47_scaffold_kit_files(const char *proj_dir, const char *kit_name, int write_disk, int *files_written);
int v47_write_file_text(const char *path, const char *content);
Value v48_audio_live_tone_helper(Parser *parser, Token name, Value freq_v, Value dur_v);
Value v48_gguf_parse_binary_helper(Parser *parser, Token name, Value path_v);
Value v48_gguf_run_forward_helper(Parser *parser, Token name, Value path_v, Value in_v, Value quant_v);
Value v48_gguf_write_synthetic_helper(Parser *parser, Token name, Value path_v, Value hdim_v, Value vocab_v);
Value v48_lsp_extract_symbols_helper(Parser *parser, Token name, Value src_v);
double v48_micros_now(void);
uint32_t v48_read_u32_le(const unsigned char *b);
uint64_t v48_read_u64_le(const unsigned char *b);
Value v48_sarthi_hud_serve_step_helper(Parser *parser, Token name, Value port_v, Value title_v);
Value v48_sys_live_telemetry_helper(Parser *parser, Token name);
Value v48_vm_benchmark_helper(Parser *parser, Token name, Value iters_v);
Value v48_vm_compile_helper(Parser *parser, Token name, Value src_v);
Value v48_vm_exec_helper(Parser *parser, Token name, Value bc_v);
void v48_write_u32_le(unsigned char *b, uint32_t v);
void v48_write_u64_le(unsigned char *b, uint64_t v);
int v49_argv_has_flag(int argc, char **argv, const char *flag);
Value v49_audio_play_pcm_helper(Parser *parser, Token name, Value freq_v, Value dur_v, Value out_v);
Value v49_blender_add_object_helper(Parser *parser, Token name, Value scene_v, Value kind_v, Value obj_v, Value x_v, Value y_v, Value z_v, Value col_v);
Value v49_blender_animate_keyframe_helper(Parser *parser, Token name, Value scene_v, Value obj_v, Value frame_v, Value prop_v, Value x_v, Value y_v, Value z_v);
Value v49_blender_animate_preset_helper(Parser *parser, Token name, Value scene_v, Value obj_v, Value preset_v, Value sf_v, Value ef_v);
Value v49_blender_camera_track_helper(Parser *parser, Token name, Value scene_v, Value x_v, Value y_v, Value z_v, Value target_v);
Value v49_blender_export_script_helper(Parser *parser, Token name, Value scene_v, Value py_v, Value mp4_v);
Value v49_blender_prompt_to_scene_helper(Parser *parser, Token name, Value prompt_v, Value fps_v, Value sec_v);
Value v49_blender_scene_create_helper(Parser *parser, Token name, Value sname_v, Value fps_v, Value frames_v, Value rx_v, Value ry_v);
Value v49_gguf_read_metadata_helper(Parser *parser, Token name, Value path_v);
int v49_http_serve_socket(int port, const char *body, int max_requests, int timeout_ms, const char *ctype, int *out_bound_port, int *out_served);
Value v49_vision_capture_screen_helper(Parser *parser, Token name, Value path_v);
Value v49_vm_load_bc_helper(Parser *parser, Token name, Value path_v);
Value v49_vm_save_bc_helper(Parser *parser, Token name, Value bc_v, Value path_v);
Value v50_blender_add_text3d_helper(Parser *parser, Token name, Value scene_v, Value obj_v, Value text_v, Value x_v, Value y_v, Value z_v, Value col_v);
Value v50_blender_audio_sync_helper(Parser *parser, Token name, Value scene_v, Value obj_v, Value wav_v, Value sf_v, Value ef_v, Value inten_v);
Value v50_blender_camera_orbit_helper(Parser *parser, Token name, Value scene_v, Value rad_v, Value h_v, Value sf_v, Value ef_v, Value target_v);
Value v50_blender_set_engine_helper(Parser *parser, Token name, Value scene_v, Value eng_v, Value samp_v);
Value v50_gguf_generate_tokens_helper(Parser *parser, Token name, Value path_v, Value seed_v, Value max_v, Value quant_v);
void v50_hmac_sha256(const uint8_t *key, size_t key_len, const uint8_t *msg, size_t msg_len, uint8_t out[32]);
int v50_kosh_add_impl(const char *pkg_or_url, const char *ver, const char *manifest_path, int allow_remote, char *out_mod_path, size_t mp_sz, char *out_sha, size_t sha_sz, int *out_remote);
int v50_run_test_blocks(const char *src, const char *label, int *out_total, int *out_passed, int *out_failed);
Value v50_vm_disasm_helper(Parser *parser, Token name, Value target_v);
Value v50_web_bundle_html_helper(Parser *parser, Token name, Value src_v, Value out_v, Value title_v);
double v51_dict_num(Dict *d, const char *k, double def_v);
Value v51_game_bundle_html_helper(Parser *parser, Token name, Value src_v, Value out_v, Value title_v);
Value v51_ub_arena_create_helper(Parser *parser, Token name, Value id_v, Value name_v, Value opts_v);
Value v51_ub_coop_sync_helper(Parser *parser, Token name, Value room_v, Value st_v);
Value v51_ub_daily_seed_helper(Parser *parser, Token name, Value date_v);
Value v51_ub_export_levels_js_helper(Parser *parser, Token name, Value arenas_v, Value out_v);
Value v51_ub_replay_verify_helper(Parser *parser, Token name, Value rep_v);
Value v51_ub_serve_once_helper(Parser *parser, Token name, Value port_v, Value opts_v);
int value_is_truthy(Value value);
char *value_to_c_string(Parser *parser, Value value);
int values_are_equal(Parser *parser, Value a, Value b);
double vector_cosine_similarity(const List *a, const List *b);
double vector_dot_product(const List *a, const List *b);
double vector_euclidean_distance(const List *a, const List *b);
double vector_norm(const List *a);
Value vidyut_actor_send_helper(Parser *parser, Token name, Value actor_v, Value msg_v);
Value vidyut_dlock_acquire_helper(Parser *parser, Token name, Value cluster_v, Value lock_name_v, Value ttl_v);
Value vidyut_dlock_release_helper(Parser *parser, Token name, Value cluster_v, Value lock_name_v);
Value vidyut_raft_state_helper(Parser *parser, Token name, Value cluster_v);
Value wasm_compile_helper(Parser *parser, Token name, Value code_v);
Value wasm_disassemble_helper(Parser *parser, Token name, Value bytes_v);
Value wasm_dom_bind_helper(Parser *parser, Token name, Value sel_v, Value ev_v, Value fn_v);
Value wasm_emit_binary_helper(Parser *parser, Token name, Value mod_v);
Value wasm_export_html_helper(Parser *parser, Token name, Value title_v, Value code_v);
Value wasm_export_symbol_helper(Parser *parser, Token name, Value mod_v, Value int_v, Value exp_v, Value kind_v);
Value wasm_func_add_helper(Parser *parser, Token name, Value mod_v, Value fn_v, Value p_v, Value r_v, Value inst_v);
Value wasm_inspect_wat_helper(Parser *parser, Token name, Value wasm_v);
Value wasm_memory_define_helper(Parser *parser, Token name, Value mod_v, Value min_v, Value max_v);
Value wasm_memory_grow_helper(Parser *parser, Token name, Value pages_v);
Value wasm_module_create_helper(Parser *parser, Token name, Value name_v);
Value wasm_validate_helper(Parser *parser, Token name, Value bytes_v);
Value wav_create_helper(Parser *parser, Token name, Value path_v, Value rate_v, Value samples_v);
Value wav_read_helper(Parser *parser, Token name, Value path_v);
Value web_static_file_helper(Parser *parser, Token name, Value path_val);
Value websocket_bandh_helper(Parser *parser, Token name, Value client_val);
Value websocket_client_helper(Parser *parser, Token name, Value url_val, Value on_msg_val, Value max_msg_val);
Value websocket_moklo_helper(Parser *parser, Token name, Value client_val, Value msg_val);
Value websocket_server_helper(Parser *parser, Token name, Value port_val, Value on_msg_val, Value max_msg_val);
int wildcard_match(const char *pat, const char *str);
Value window_message_box_helper(Parser *parser, Token name, Value title_v, Value txt_v);
Value window_open_helper(Parser *parser, Token name, Value title_v, Value w_v, Value h_v);
Value winsock_client_recv_helper(Parser *parser, Token name, Value cl_v, Value max_bytes_v);
Value winsock_client_send_helper(Parser *parser, Token name, Value cl_v, Value msg_v);
Value winsock_server_accept_helper(Parser *parser, Token name, Value srv_v);
Value winsock_server_close_helper(Parser *parser, Token name, Value h_v);
Value winsock_server_init_helper(Parser *parser, Token name, Value host_v, Value port_v, Value backlog_v);
Value winsock_server_poll_helper(Parser *parser, Token name, Value srv_v, Value timeout_v);
void write_source_context(Parser *parser, size_t line, size_t column);
int write_string(Parser *parser, FILE *output, const char *source, size_t offset, size_t length);
Value yantra_insert_helper(Parser *parser, Token name, Value vdb_v, Value id_v, Value vec_v, Value meta_v);
Value yantra_search_helper(Parser *parser, Token name, Value vdb_v, Value qvec_v, Value top_k_v);
Value zip_compress_helper(Parser *parser, Token name, Value text_v);
Value zip_create_helper(Parser *parser, Token name, Value path_v, Value files_v);
Value zip_decompress_helper(Parser *parser, Token name, Value comp_v);
Value zip_extract_helper(Parser *parser, Token name, Value path_v, Value dest_v);
Value zip_list_helper(Parser *parser, Token name, Value path_v);

/* === GujaratiLang v5.2.0 Shared Prototypes === */
uint64_t v51_now_ms(void);
int v51_extract_handle(Value v, int fallback);
void v48_parse_url_parts(const char *url, char *scheme, size_t ssz, char *host, size_t hsz, int *port, char *path, size_t psz);
void v49_ensure_wsa(void);
void v50_hex_encode(const uint8_t *in, size_t len, char *out);
int v50_hex_decode(const char *hex, uint8_t *out, size_t max_bytes, size_t *out_len);
void v50_random_bytes(uint8_t *out, size_t len);
void v52_ws_compute_accept(const char *client_key, char out_accept[64]);
size_t v52_ws_encode_frame(uint8_t opcode, int fin, int masked, const uint8_t *payload, size_t len, uint8_t *out, size_t cap);
int v52_ws_decode_frame(const uint8_t *buf, size_t buf_len, int *out_fin, int *out_opcode, uint8_t **out_payload, size_t *out_len, size_t *out_consumed);
int v52_ws_send_raw(socket_t sock, uint8_t opcode, int masked, const void *data, size_t len);
int v52_ws_recv_raw(socket_t sock, int timeout_ms, int *out_opcode, uint8_t **out_data, size_t *out_len);
int v52_extract_http_header(const char *req, const char *header_name, char *out, size_t out_sz);
int v52_ws_server_handshake(socket_t cli, const char *req_buf, size_t req_len);
Value parse_v520_net_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v520_underbash_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
int run_cli_underbash_studio(const char *out_html);
extern GjCanvas g_gj_canvases[MAX_GJ_CANVASES];
extern int g_gj_canvas_count;
extern V51GameWindow g_v51_windows[V51_MAX_WINDOWS];
extern unsigned char g_v51_keys[256];
extern unsigned char g_v51_injected_keys[256];
Value parse_v520_vm_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v520_game_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v520_ai_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
int run_cli_wasm_game(const char *src_path, const char *out_wasm, const char *bundle_html);

/* === GujaratiLang v5.3.0 Shared Prototypes (Veg-VM v5, Vidya-IDE v2, AOT Stdlib) === */
Value v53_vm_run_helper(Parser *parser, Token name, Value src_v);
Value v53_vm_status_helper(Parser *parser, Token name);
int v53_vm_try_run_cli(const char *src, const char *filename, Language language, int *handled);
Value parse_v530_vm_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v530_ai_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v530_aot_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
int run_cli_aot_v53(const char *src_file, const char *out_file, const char *emit_c_file);

/* === GujaratiLang v5.4.0 Shared Prototypes (Satya-GGUF v4, S.A.R.T.H.I. v2, HPApiClient v2) === */
Value parse_v540_ai_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v540_net_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
int run_cli_llm_sse(const char *model_path, const char *prompt_str, const char *port_str, int once_mode, int listen_mode);
int run_cli_sarthi_agent(const char *goal_str, int dry_run, const char *out_bmp);
int run_cli_api_test(const char *target, const char *proto);
int run_cli_api_sync(const char *col_path, const char *secret, const char *endpoint);

/* === GujaratiLang v5.5.0 Shared Prototypes (Veg-VM Actor Pool, Vidya-DAP, Packaging & Win32 Hardware/API) === */
Value parse_v550_vm_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v550_ai_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v550_pkg_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v550_hw_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
int run_cli_vm_actors(const char *src_file, const char *workers_str);
int run_cli_vidya_dap(const char *src_file, const char *break_str, int once_mode);
int run_cli_android_package(const char *app_name, const char *entry_gj, const char *out_dir);
int run_cli_wasm_package(const char *entry_gj, const char *out_dir);
int run_cli_hw_scan(void);
int run_cli_win_rpa(const char *action, const char *arg1, const char *arg2, int dry_run);

/* === GujaratiLang v5.6.0 Shared Prototypes (Supervision/Channels, Live DAP Server, GPU Compute, UIA/Camera/Unix) === */
Value parse_v560_vm_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v560_ai_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v560_gpu_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v560_hw_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
int run_cli_vm_supervise(const char *src_file, const char *strategy_str);
int run_cli_vidya_dap_server(const char *src_file, const char *port_str, int stdio_mode, int once_mode);
int run_cli_gpu_info_or_bench(int is_bench);

/* === GujaratiLang v5.7.0 Shared Prototypes (Distributed Actors, SPIR-V Compute, Cross-OS RPA, VM Profiler) === */
Value parse_v570_vm_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v570_gpu_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v570_hw_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
int run_cli_vm_cluster(const char *port_str, const char *join_addr, int once_mode);
int run_cli_vm_profile(const char *src_file, const char *out_json);

/* === GujaratiLang v5.8.0 Shared Prototypes (Hybrid RAG, Multi-Turn AI Agents, GPU Attention & Native HPixel Runtime) === */
Value parse_v580_ai_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v580_gpu_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v580_net_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
int run_cli_ai_serve(const char *port_str, const char *model_path, int once_mode, int listen_mode);
int run_cli_hpixel_serve(const char *dist_dir, const char *port_str, int once_mode, int listen_mode);

/* === GujaratiLang v5.9.0 Shared Prototypes (Raft Replication, Live Vulkan Caps & Reductions, Wayland/Camera & Method IC) === */
Value parse_v590_vm_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v590_gpu_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v590_hw_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);

/* === GujaratiLang v6.0.0 Shared Prototypes (Zero-Copy GGUF mmap, Agentic Guardrails, HPixel Studio, Vulkan Compute DAG, Raft Snapshots, AOT OOP/Closures, Veg-VM v6, HID/Wayland, DAP Watchpoints) === */
Value parse_v600_ai_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v600_net_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v600_gpu_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v600_vm_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
Value parse_v600_hw_builtins(Parser *parser, Token name, Value *arguments, size_t argument_count, int execute, int *handled);
int run_cli_hpixel_dev(const char *app_hp, const char *port_str, int once_mode);
int run_cli_hw_scan_deep(void);

#endif /* GJ_INTERNAL_H */
