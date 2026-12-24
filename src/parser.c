#include "gj_internal.h"

static int insert_list_item(Parser *parser, List *list, size_t index,
                            Value value, Token token);
static int import_module(Parser *parser, Token keyword, Value path_value);

Value call_function(Parser *parser, Function function,
                           const Value *arguments)
{
    Environment local_environment;
    Parser callee = *parser;
    size_t index;
    Value result = null_value();

    memset(&local_environment, 0, sizeof(local_environment));
    local_environment.parent = parser->globals;
    callee.environment = &local_environment;
    callee.source = function.source;
    callee.filename = function.filename;
    callee.in_function = 1;
    callee.returned = 0;
    callee.return_value = null_value();
    callee.failed = 0;
    callee.offset = function.body_open.source_offset;
    callee.line = function.body_open.line;
    callee.column = function.body_open.column;
    callee.current = make_token(TOKEN_EOF, callee.line, callee.column);
    advance_token(&callee);

    for (index = 0; index < function.parameter_count; index++) {
        if (!declare_variable(&callee, function.parameters[index],
                              arguments[index])) {
            break;
        }
    }
    if (!callee.failed) {
        parse_block(&callee, 1);
    }
    if (callee.failed) {
        parser->failed = 1;
    } else if (callee.returned) {
        result = callee.return_value;
    }
    while (local_environment.variable_count > 0) {
        free(local_environment.variables[
            --local_environment.variable_count].name);
    }
    free(local_environment.variables);
    return result;
}

static Value call_method(Parser *parser, Function function, Value instance,
                         const Value *arguments, size_t argument_count, Token call_token)
{
    Environment local_environment;
    Parser callee = *parser;
    size_t index;
    Value result = null_value();

    if (function.parameter_count != argument_count) {
        report_error(parser, call_token.line, call_token.column,
                     MESSAGE_WRONG_ARGUMENT_COUNT);
        return null_value();
    }

    memset(&local_environment, 0, sizeof(local_environment));
    local_environment.parent = parser->globals;
    callee.environment = &local_environment;
    callee.source = function.source;
    callee.filename = function.filename;
    callee.in_function = 1;
    callee.returned = 0;
    callee.return_value = null_value();
    callee.failed = 0;
    callee.offset = function.body_open.source_offset;
    callee.line = function.body_open.line;
    callee.column = function.body_open.column;
    callee.current = make_token(TOKEN_EOF, callee.line, callee.column);
    advance_token(&callee);

    declare_variable_raw(&callee, "a_pote", 6, instance);
    declare_variable_raw(&callee, "આ_પોતે", strlen("આ_પોતે"), instance);
    declare_variable_raw(&callee, "this", 4, instance);
    declare_variable_raw(&callee, "self", 4, instance);

    for (index = 0; index < function.parameter_count; index++) {
        if (!declare_variable(&callee, function.parameters[index], arguments[index])) {
            break;
        }
    }
    if (!callee.failed) {
        parse_block(&callee, 1);
    }
    if (callee.failed) {
        parser->failed = 1;
        parser->error_caught = callee.error_caught;
        if (callee.last_error_message && !parser->last_error_message) {
            parser->last_error_message = copy_string(callee.last_error_message);
        }
    } else if (callee.returned) {
        result = callee.return_value;
    }
    while (local_environment.variable_count > 0) {
        free(local_environment.variables[--local_environment.variable_count].name);
    }
    free(local_environment.variables);
    return result;
}

static Value parse_function_call(Parser *parser, Token name, int execute)
{
    Value *arguments = NULL;
    size_t argument_count = 0;
    size_t argument_capacity = 0;
    Value result = null_value();

    advance_token(parser);
    while (!parser->failed &&
           parser->current.kind != TOKEN_RIGHT_PAREN) {
        Value argument = parse_expression(parser, execute);
        if (parser->failed) {
            break;
        }
        if (execute) {
            if (argument_count == argument_capacity) {
                size_t capacity = argument_capacity == 0 ? 4 :
                                  argument_capacity * 2;
                Value *new_arguments;
                if (capacity < argument_capacity ||
                    capacity > (size_t)-1 / sizeof(*arguments)) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_OUT_OF_MEMORY_FOR_ARGUMENTS);
                    break;
                }
                new_arguments = (Value *)realloc(
                    arguments, capacity * sizeof(*arguments));
                if (new_arguments == NULL) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_OUT_OF_MEMORY_FOR_ARGUMENTS);
                    break;
                }
                arguments = new_arguments;
                argument_capacity = capacity;
            }
            arguments[argument_count] = argument;
        }
        argument_count++;
        if (parser->current.kind != TOKEN_COMMA) {
            break;
        }
        advance_token(parser);
        if (parser->current.kind == TOKEN_RIGHT_PAREN) {
            report_error(parser, parser->current.line, parser->current.column,
                         MESSAGE_EXPECTED_VALUE);
            break;
        }
    }
    if (!parser->failed && parser->current.kind != TOKEN_RIGHT_PAREN) {
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_RIGHT_PAREN);
    }
    if (!parser->failed) {
        advance_token(parser);
        if (execute) {
            int handled = 0;
            Value res;
            res = parse_v600_ai_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v600_net_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v600_gpu_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v600_vm_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v600_hw_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v590_vm_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v590_gpu_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v590_hw_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v580_ai_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v580_gpu_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v580_net_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v570_vm_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v570_gpu_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v570_hw_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v560_vm_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v560_ai_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v560_gpu_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v560_hw_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v550_vm_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v550_ai_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v550_pkg_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v550_hw_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v540_ai_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v540_net_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v530_vm_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v530_ai_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v530_aot_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v520_net_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v520_underbash_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v520_vm_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v520_game_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v520_ai_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v510_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v500_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v490_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v480_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v470_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v460_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v450_builtins(parser, name, arguments, argument_count, execute, &handled);
    if (handled) return res;
    res = parse_v440_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v430_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v420_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v410_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v400_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v390_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }
            res = parse_v210_builtins(parser, name, arguments, argument_count, execute, &handled);
            if (handled) { free(arguments); return res; }

            if (token_matches(parser, name, "વાંચો") ||
                token_matches(parser, name, "vancho")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_INPUT_PROMPT);
                } else {
                    read_input_line(parser, name, arguments[0], &result);
                }
            } else if (token_matches(parser, name, "લંબાઈ") ||
                       token_matches(parser, name, "lambai")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind == VALUE_STRING) {
                    result = number_value((double)string_codepoint_length(
                        parser, arguments[0]));
                } else if (arguments[0].kind == VALUE_LIST) {
                    result = number_value((double)arguments[0].list->count);
                } else if (arguments[0].kind == VALUE_DICT) {
                    result = number_value((double)arguments[0].dict->count);
                } else {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_LENGTH_STRING);
                }
            } else if (token_matches(parser, name, "સંખ્યા") ||
                       token_matches(parser, name, "sankhya")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_SANKHYA_STRING);
                } else {
                    size_t length = decoded_string_length(parser, arguments[0]);
                    char *buffer = (char *)malloc(length + 1);
                    if (buffer == NULL) {
                        report_error(parser, name.line, name.column,
                                     MESSAGE_OUT_OF_MEMORY);
                    } else {
                        char *ptr;
                        char *endptr;
                        double num;
                        copy_value_string(parser, arguments[0], buffer);
                        buffer[length] = '\0';
                        ptr = buffer;
                        while (*ptr == ' ' || *ptr == '\t' ||
                               *ptr == '\r' || *ptr == '\n') {
                            ptr++;
                        }
                        if (*ptr == '\0') {
                            free(buffer);
                            report_error(parser, name.line, name.column,
                                         MESSAGE_COULD_NOT_PARSE_NUMBER);
                        } else {
                            errno = 0;
                            num = strtod(ptr, &endptr);
                            while (*endptr == ' ' || *endptr == '\t' ||
                                   *endptr == '\r' || *endptr == '\n') {
                                endptr++;
                            }
                            if (endptr == ptr || *endptr != '\0' || errno == ERANGE) {
                                free(buffer);
                                report_error(parser, name.line, name.column,
                                             MESSAGE_COULD_NOT_PARSE_NUMBER);
                            } else {
                                free(buffer);
                                result = number_value(num);
                            }
                        }
                    }
                }
            } else if (token_matches(parser, name, "લખાણ") ||
                       token_matches(parser, name, "lakhan")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    format_value_as_string(parser, name, arguments[0], &result);
                }
            } else if (token_matches(parser, name, "પ્રકાર") ||
                       token_matches(parser, name, "prakar")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    const char *type_name = "null";
                    if (arguments[0].kind == VALUE_NUMBER) {
                        type_name = "number";
                    } else if (arguments[0].kind == VALUE_STRING) {
                        type_name = "string";
                    } else if (arguments[0].kind == VALUE_LIST) {
                        type_name = "list";
                    } else if (arguments[0].kind == VALUE_DICT) {
                        type_name = "dict";
                    }
                    size_t len = strlen(type_name);
                    char *str = (char *)malloc(len + 1);
                    if (str == NULL) {
                        report_error(parser, name.line, name.column,
                                     MESSAGE_OUT_OF_MEMORY);
                    } else {
                        memcpy(str, type_name, len + 1);
                        if (store_owned_string(parser, name, str)) {
                            result = number_value(0.0);
                            result.kind = VALUE_STRING;
                            result.string_length = len;
                            result.owned_string = str;
                        }
                    }
                }
            } else if (token_matches(parser, name, "સમાવે_લખાણ") ||
                       token_matches(parser, name, "samave_lakhan")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING ||
                           arguments[1].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_STRING_FOR_SAMAVE_LAKHAN);
                } else {
                    size_t h_len = decoded_string_length(parser, arguments[0]);
                    size_t n_len = decoded_string_length(parser, arguments[1]);
                    if (n_len == 0) {
                        result = number_value(1.0);
                    } else if (h_len < n_len) {
                        result = number_value(0.0);
                    } else {
                        char *h_buf = (char *)malloc(h_len + 1);
                        char *n_buf = (char *)malloc(n_len + 1);
                        if (h_buf == NULL || n_buf == NULL) {
                            free(h_buf);
                            free(n_buf);
                            report_error(parser, name.line, name.column,
                                         MESSAGE_OUT_OF_MEMORY);
                        } else {
                            copy_value_string(parser, arguments[0], h_buf);
                            h_buf[h_len] = '\0';
                            copy_value_string(parser, arguments[1], n_buf);
                            n_buf[n_len] = '\0';
                            int found = 0;
                            size_t limit = h_len - n_len;
                            for (size_t i = 0; i <= limit; i++) {
                                if (memcmp(h_buf + i, n_buf, n_len) == 0) {
                                    found = 1;
                                    break;
                                }
                            }
                            free(h_buf);
                            free(n_buf);
                            result = number_value(found ? 1.0 : 0.0);
                        }
                    }
                }
            } else if (token_matches(parser, name, "ફાઇલ_વાંચો") ||
                       token_matches(parser, name, "file_vancho")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_STRING_FOR_FILE_PATH);
                } else if (execute) {
                    char *path_buf = value_to_c_string(parser, arguments[0]);
                    if (path_buf == NULL) {
                        report_error(parser, name.line, name.column,
                                     MESSAGE_OUT_OF_MEMORY);
                    } else {
                        FILE *f = fopen(path_buf, "rb");
                        free(path_buf);
                        if (f == NULL) {
                            result = null_value();
                        } else {
                            if (fseek(f, 0, SEEK_END) != 0) {
                                fclose(f);
                                result = null_value();
                            } else {
                                long fsize = ftell(f);
                                if (fsize < 0 || fseek(f, 0, SEEK_SET) != 0) {
                                    fclose(f);
                                    result = null_value();
                                } else if (fsize == 0) {
                                    fclose(f);
                                    char *empty_str = (char *)malloc(1);
                                    if (empty_str == NULL) {
                                        report_error(parser, name.line, name.column,
                                                     MESSAGE_OUT_OF_MEMORY);
                                    } else {
                                        empty_str[0] = '\0';
                                        if (!store_owned_string(parser, name, empty_str)) {
                                            result = number_value(0.0);
                                        } else {
                                            result.kind = VALUE_STRING;
                                            result.string_offset = 0;
                                            result.string_length = 0;
                                            result.owned_string = empty_str;
                                        }
                                    }
                                } else {
                                    char *content_buf = (char *)malloc((size_t)fsize + 1);
                                    if (content_buf == NULL) {
                                        fclose(f);
                                        report_error(parser, name.line, name.column,
                                                     MESSAGE_OUT_OF_MEMORY);
                                    } else {
                                        size_t read_bytes = fread(content_buf, 1, (size_t)fsize, f);
                                        fclose(f);
                                        content_buf[read_bytes] = '\0';
                                        if (!store_owned_string(parser, name, content_buf)) {
                                            result = number_value(0.0);
                                        } else {
                                            result.kind = VALUE_STRING;
                                            result.string_offset = 0;
                                            result.string_length = read_bytes;
                                            result.owned_string = content_buf;
                                        }
                                    }
                                }
                            }
                        }
                    }
                } else {
                    result = null_value();
                }
            } else if (token_matches(parser, name, "ફાઇલ_લખો") ||
                       token_matches(parser, name, "file_lakho")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_STRING_FOR_FILE_PATH);
                } else if (arguments[1].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_STRING_FOR_FILE_CONTENT);
                } else if (execute) {
                    char *path_buf = value_to_c_string(parser, arguments[0]);
                    size_t c_len = decoded_string_length(parser, arguments[1]);
                    char *c_buf = (char *)malloc(c_len + 1);
                    if (path_buf == NULL || c_buf == NULL) {
                        free(path_buf);
                        free(c_buf);
                        report_error(parser, name.line, name.column,
                                     MESSAGE_OUT_OF_MEMORY);
                    } else {
                        copy_value_string(parser, arguments[1], c_buf);
                        c_buf[c_len] = '\0';
                        FILE *f = fopen(path_buf, "wb");
                        free(path_buf);
                        if (f == NULL) {
                            free(c_buf);
                            result = number_value(0.0);
                        } else {
                            size_t written = 0;
                            if (c_len > 0) {
                                written = fwrite(c_buf, 1, c_len, f);
                            }
                            fclose(f);
                            free(c_buf);
                            result = number_value(written == c_len ? 1.0 : 0.0);
                        }
                    }
                } else {
                    result = number_value(0.0);
                }
            } else if (token_matches(parser, name, "ફાઇલ_ઉમેરો") ||
                       token_matches(parser, name, "file_umero")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_STRING_FOR_FILE_PATH);
                } else if (arguments[1].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_STRING_FOR_FILE_CONTENT);
                } else if (execute) {
                    char *path_buf = value_to_c_string(parser, arguments[0]);
                    size_t c_len = decoded_string_length(parser, arguments[1]);
                    char *c_buf = (char *)malloc(c_len + 1);
                    if (path_buf == NULL || c_buf == NULL) {
                        free(path_buf);
                        free(c_buf);
                        report_error(parser, name.line, name.column,
                                     MESSAGE_OUT_OF_MEMORY);
                    } else {
                        copy_value_string(parser, arguments[1], c_buf);
                        c_buf[c_len] = '\0';
                        FILE *f = fopen(path_buf, "ab");
                        free(path_buf);
                        if (f == NULL) {
                            free(c_buf);
                            result = number_value(0.0);
                        } else {
                            size_t written = 0;
                            if (c_len > 0) {
                                written = fwrite(c_buf, 1, c_len, f);
                            }
                            fclose(f);
                            free(c_buf);
                            result = number_value(written == c_len ? 1.0 : 0.0);
                        }
                    }
                } else {
                    result = number_value(0.0);
                }
            } else if (token_matches(parser, name, "ફાઇલ_છે") ||
                       token_matches(parser, name, "file_chhe")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_STRING_FOR_FILE_PATH);
                } else if (execute) {
                    char *path_buf = value_to_c_string(parser, arguments[0]);
                    if (path_buf == NULL) {
                        report_error(parser, name.line, name.column,
                                     MESSAGE_OUT_OF_MEMORY);
                    } else {
                        FILE *f = fopen(path_buf, "rb");
                        free(path_buf);
                        if (f != NULL) {
                            fclose(f);
                            result = number_value(1.0);
                        } else {
                            result = number_value(0.0);
                        }
                    }
                } else {
                    result = number_value(0.0);
                }
            } else if (token_matches(parser, name, "ફાઇલ_કાઢો") ||
                       token_matches(parser, name, "file_kadho") ||
                       token_matches(parser, name, "ફાઇલ_હટાવો") ||
                       token_matches(parser, name, "file_hatao")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_STRING_FOR_FILE_PATH);
                } else if (execute) {
                    char *path_buf = value_to_c_string(parser, arguments[0]);
                    if (path_buf == NULL) {
                        report_error(parser, name.line, name.column,
                                     MESSAGE_OUT_OF_MEMORY);
                    } else {
                        int rc = remove(path_buf);
                        free(path_buf);
                        result = number_value(rc == 0 ? 1.0 : 0.0);
                    }
                } else {
                    result = number_value(0.0);
                }
            } else if (token_matches(parser, name, "ફાઇલ_કદ") ||
                       token_matches(parser, name, "file_kad")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_STRING_FOR_FILE_PATH);
                } else if (execute) {
                    char *path_buf = value_to_c_string(parser, arguments[0]);
                    if (path_buf == NULL) {
                        report_error(parser, name.line, name.column,
                                     MESSAGE_OUT_OF_MEMORY);
                    } else {
                        FILE *f = fopen(path_buf, "rb");
                        free(path_buf);
                        if (f == NULL) {
                            result = null_value();
                        } else {
                            if (fseek(f, 0, SEEK_END) != 0) {
                                fclose(f);
                                result = null_value();
                            } else {
                                long fsize = ftell(f);
                                fclose(f);
                                if (fsize < 0) {
                                    result = null_value();
                                } else {
                                    result = number_value((double)fsize);
                                }
                            }
                        }
                    }
                } else {
                    result = null_value();
                }
            } else if (token_matches(parser, name, "શબ્દકોશ") || token_matches(parser, name, "shabdakosh") ||
                       token_matches(parser, name, "કોશ") || token_matches(parser, name, "kosh")) {
                if (argument_count % 2 != 0) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_EVEN_DICT_ARGS);
                } else if (execute) {
                    Dict *dict = create_dict(parser, name);
                    if (dict != NULL) {
                        for (size_t i = 0; i < argument_count; i += 2) {
                            if (arguments[i].kind != VALUE_STRING) {
                                report_error(parser, name.line, name.column, MESSAGE_EXPECTED_DICT_KEY_STRING);
                                break;
                            }
                            char *k = value_to_c_string(parser, arguments[i]);
                            if (k == NULL) {
                                report_error(parser, name.line, name.column, MESSAGE_OUT_OF_MEMORY);
                                break;
                            }
                            dict_set(parser, dict, k, strlen(k), arguments[i + 1], name);
                            free(k);
                        }
                        result = number_value(0.0);
                        result.kind = VALUE_DICT;
                        result.dict = dict;
                    }
                } else {
                    result = number_value(0.0);
                }
            } else if (token_matches(parser, name, "ચાવીઓ") || token_matches(parser, name, "chavio") ||
                       token_matches(parser, name, "ચાવી") || token_matches(parser, name, "chavi")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_DICT) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_DICT_FOR_OPERATION);
                } else if (execute) {
                    List *list = create_list(parser, name);
                    if (list != NULL) {
                        for (size_t i = 0; i < arguments[0].dict->count; i++) {
                            char *k = arguments[0].dict->entries[i].key;
                            size_t k_len = arguments[0].dict->entries[i].key_length;
                            char *k_copy = (char *)malloc(k_len + 1);
                            if (k_copy != NULL) {
                                memcpy(k_copy, k, k_len + 1);
                                if (store_owned_string(parser, name, k_copy)) {
                                    Value k_val = number_value(0.0);
                                    k_val.kind = VALUE_STRING;
                                    k_val.string_offset = 0;
                                    k_val.string_length = k_len;
                                    k_val.owned_string = k_copy;
                                    append_list_item(parser, list, k_val, name);
                                }
                            }
                        }
                        result = number_value(0.0);
                        result.kind = VALUE_LIST;
                        result.list = list;
                    }
                } else {
                    result = number_value(0.0);
                }
            } else if (token_matches(parser, name, "મૂલ્યો") || token_matches(parser, name, "mulyo")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_DICT) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_DICT_FOR_OPERATION);
                } else if (execute) {
                    List *list = create_list(parser, name);
                    if (list != NULL) {
                        for (size_t i = 0; i < arguments[0].dict->count; i++) {
                            append_list_item(parser, list, arguments[0].dict->entries[i].value, name);
                        }
                        result = number_value(0.0);
                        result.kind = VALUE_LIST;
                        result.list = list;
                    }
                } else {
                    result = number_value(0.0);
                }
            } else if (token_matches(parser, name, "દૂર_કરો") || token_matches(parser, name, "dur_karo") ||
                       token_matches(parser, name, "કોશ_દૂર") || token_matches(parser, name, "kosh_dur")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_DICT) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_DICT_FOR_OPERATION);
                } else if (arguments[1].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_DICT_KEY_STRING);
                } else if (execute) {
                    char *k = value_to_c_string(parser, arguments[1]);
                    int rc = 0;
                    if (k != NULL) {
                        rc = dict_delete(arguments[0].dict, k, strlen(k));
                        free(k);
                    }
                    result = number_value(rc ? 1.0 : 0.0);
                } else {
                    result = number_value(0.0);
                }
            } else if (token_matches(parser, name, "સમય") ||
                       token_matches(parser, name, "samay")) {
                if (argument_count != 0) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    time_t now = time(NULL);
                    result = number_value((double)now);
                } else {
                    result = number_value(0.0);
                }
            } else if (token_matches(parser, name, "તારીખ") ||
                       token_matches(parser, name, "tarikh")) {
                if (argument_count > 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (argument_count >= 1 && arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_STRING_FOR_TARIKH);
                } else if (argument_count == 2 && arguments[1].kind != VALUE_NUMBER) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_TIMESTAMP_NUMBER);
                } else if (execute) {
                    time_t ts = time(NULL);
                    if (argument_count == 2) {
                        ts = (time_t)arguments[1].number;
                    }
                    struct tm *tm_info = localtime(&ts);
                    char buf[128];
                    const char *fmt = "%Y-%m-%d %H:%M:%S";
                    char *custom_fmt = NULL;
                    if (argument_count >= 1) {
                        custom_fmt = value_to_c_string(parser, arguments[0]);
                        if (custom_fmt != NULL) {
                            fmt = custom_fmt;
                        }
                    }
                    size_t formatted_len = strftime(buf, sizeof(buf), fmt, tm_info);
                    free(custom_fmt);
                    char *out_str = (char *)malloc(formatted_len + 1);
                    if (out_str == NULL) {
                        report_error(parser, name.line, name.column, MESSAGE_OUT_OF_MEMORY);
                    } else {
                        memcpy(out_str, buf, formatted_len + 1);
                        if (!store_owned_string(parser, name, out_str)) {
                            result = number_value(0.0);
                        } else {
                            result.kind = VALUE_STRING;
                            result.string_offset = 0;
                            result.string_length = formatted_len;
                            result.owned_string = out_str;
                        }
                    }
                } else {
                    result = number_value(0.0);
                }
            } else if (token_matches(parser, name, "વર્ષ") || token_matches(parser, name, "varsh") ||
                       token_matches(parser, name, "મહિનો") || token_matches(parser, name, "mahino") ||
                       token_matches(parser, name, "દિવસ") || token_matches(parser, name, "divas") ||
                       token_matches(parser, name, "કલાક") || token_matches(parser, name, "kalak") ||
                       token_matches(parser, name, "મિનિટ") || token_matches(parser, name, "minute") ||
                       token_matches(parser, name, "સેકન્ડ") || token_matches(parser, name, "second")) {
                if (argument_count > 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (argument_count == 1 && arguments[0].kind != VALUE_NUMBER) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_TIMESTAMP_NUMBER);
                } else if (execute) {
                    time_t ts = time(NULL);
                    if (argument_count == 1) {
                        ts = (time_t)arguments[0].number;
                    }
                    struct tm *tm_info = localtime(&ts);
                    double val = 0.0;
                    if (token_matches(parser, name, "વર્ષ") || token_matches(parser, name, "varsh")) {
                        val = (double)(tm_info->tm_year + 1900);
                    } else if (token_matches(parser, name, "મહિનો") || token_matches(parser, name, "mahino")) {
                        val = (double)(tm_info->tm_mon + 1);
                    } else if (token_matches(parser, name, "દિવસ") || token_matches(parser, name, "divas")) {
                        val = (double)tm_info->tm_mday;
                    } else if (token_matches(parser, name, "કલાક") || token_matches(parser, name, "kalak")) {
                        val = (double)tm_info->tm_hour;
                    } else if (token_matches(parser, name, "મિનિટ") || token_matches(parser, name, "minute")) {
                        val = (double)tm_info->tm_min;
                    } else {
                        val = (double)tm_info->tm_sec;
                    }
                    result = number_value(val);
                } else {
                    result = number_value(0.0);
                }
            } else if (token_matches(parser, name, "શાંત") || token_matches(parser, name, "shant") ||
                       token_matches(parser, name, "રાહ_જુઓ") || token_matches(parser, name, "raah_juo")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_NUMBER || arguments[0].number < 0.0) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_SLEEP_MILLISECONDS);
                } else if (execute) {
                    double ms = arguments[0].number;
#ifdef _WIN32
                    Sleep((DWORD)ms);
#else
                    usleep((useconds_t)(ms * 1000));
#endif
                    result = number_value(1.0);
                } else {
                    result = number_value(0.0);
                }
            } else if (token_matches(parser, name, "ફેંકો") || token_matches(parser, name, "phenko")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_STRING_FOR_PHENKO);
                } else if (execute) {
                    char *msg = value_to_c_string(parser, arguments[0]);
                    if (msg == NULL) {
                        report_error(parser, name.line, name.column, MESSAGE_OUT_OF_MEMORY);
                    } else {
                        if (parser->in_try) {
                            if (!parser->error_caught) {
                                free(parser->last_error_message);
                                parser->last_error_message = msg;
                                parser->error_caught = 1;
                            } else {
                                free(msg);
                            }
                        } else {
                            const char *label = parser->language == LANGUAGE_GUJARATI ? "ભૂલ" : "error";
                            fprintf(stderr, "%s:%zu:%zu: %s: %s\n",
                                    parser->filename, name.line, name.column, label, msg);
                            write_source_context(parser, name.line, name.column);
                            parser->failed = 1;
                            free(msg);
                        }
                    }
                }
                result = number_value(0.0);
            } else if (token_matches(parser, name, "ચકાસો") ||
                       token_matches(parser, name, "chakaso")) {
                if (argument_count != 1 && argument_count != 2) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (argument_count == 2 && arguments[1].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_STRING_ASSERTION_MESSAGE);
                } else if (execute && !value_is_truthy(arguments[0])) {
                    if (argument_count == 2) {
                        size_t msg_len = decoded_string_length(parser, arguments[1]);
                        char *msg_buf = (char *)malloc(msg_len + 1);
                        if (msg_buf == NULL) {
                            report_error(parser, name.line, name.column,
                                         MESSAGE_OUT_OF_MEMORY);
                        } else {
                            copy_value_string(parser, arguments[1], msg_buf);
                            msg_buf[msg_len] = '\0';
                            if (!parser->failed) {
                                const char *label = parser->language == LANGUAGE_GUJARATI ?
                                                    "ભૂલ" : "error";
                                fprintf(stderr, "%s:%zu:%zu: %s: %s\n",
                                        parser->filename, name.line, name.column, label, msg_buf);
                                write_source_context(parser, name.line, name.column);
                                parser->failed = 1;
                            }
                            free(msg_buf);
                        }
                    } else {
                        report_error(parser, name.line, name.column,
                                     MESSAGE_ASSERTION_FAILED);
                    }
                    result = number_value(0.0);
                } else {
                    result = number_value(1.0);
                }
            } else if (token_matches(parser, name, "બહાર") ||
                       token_matches(parser, name, "bahar")) {
                if (argument_count > 1) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (argument_count == 1 &&
                           (arguments[0].kind != VALUE_NUMBER ||
                            arguments[0].number < 0.0 ||
                            arguments[0].number > 255.0 ||
                            arguments[0].number != (double)(int)arguments[0].number)) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_EXIT_CODE_INTEGER);
                } else {
                    int exit_code = 0;
                    if (argument_count == 1) {
                        exit_code = (int)arguments[0].number;
                    }
                    if (execute) {
                        exit(exit_code);
                    }
                    result = number_value(0.0);
                }
            } else if (token_matches(parser, name, "પર્યાવરણ") ||
                       token_matches(parser, name, "paryavaran")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_STRING_FOR_PARYAVARAN);
                } else {
                    size_t name_len = decoded_string_length(parser, arguments[0]);
                    char *name_buf = (char *)malloc(name_len + 1);
                    if (name_buf == NULL) {
                        report_error(parser, name.line, name.column,
                                     MESSAGE_OUT_OF_MEMORY);
                    } else {
                        copy_value_string(parser, arguments[0], name_buf);
                        name_buf[name_len] = '\0';
                        const char *env_val = getenv(name_buf);
                        free(name_buf);
                        if (env_val == NULL) {
                            result = null_value();
                        } else {
                            size_t val_len = strlen(env_val);
                            char *out_val = (char *)malloc(val_len + 1);
                            if (out_val == NULL) {
                                report_error(parser, name.line, name.column,
                                             MESSAGE_OUT_OF_MEMORY);
                            } else {
                                memcpy(out_val, env_val, val_len + 1);
                                if (!store_owned_string(parser, name, out_val)) {
                                    result = number_value(0.0);
                                } else {
                                    result.kind = VALUE_STRING;
                                    result.string_offset = 0;
                                    result.string_length = val_len;
                                    result.owned_string = out_val;
                                }
                            }
                        }
                    }
                }
            } else if (token_matches(parser, name, "અક્ષરો") ||
                       token_matches(parser, name, "aksharo")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_STRING_FOR_AKSHARO);
                } else {
                    List *list = create_list(parser, name);
                    if (list != NULL) {
                        size_t src_len = decoded_string_length(parser, arguments[0]);
                        char *src_buf = (char *)malloc(src_len + 1);
                        if (src_buf == NULL) {
                            report_error(parser, name.line, name.column,
                                         MESSAGE_OUT_OF_MEMORY);
                        } else {
                            copy_value_string(parser, arguments[0], src_buf);
                            src_buf[src_len] = '\0';
                            size_t total_cp = utf8_total_codepoints(src_buf, src_len);
                            size_t cp;
                            int ok = 1;
                            for (cp = 0; cp < total_cp; cp++) {
                                size_t b_start = utf8_codepoint_to_byte_offset(src_buf, src_len, cp);
                                size_t b_end = utf8_codepoint_to_byte_offset(src_buf, src_len, cp + 1);
                                size_t piece_len = b_end - b_start;
                                char *piece = (char *)malloc(piece_len + 1);
                                if (piece == NULL) {
                                    report_error(parser, name.line, name.column,
                                                 MESSAGE_OUT_OF_MEMORY);
                                    ok = 0;
                                    break;
                                }
                                memcpy(piece, src_buf + b_start, piece_len);
                                piece[piece_len] = '\0';
                                if (!store_owned_string(parser, name, piece)) {
                                    ok = 0;
                                    break;
                                }
                                Value piece_val = number_value(0.0);
                                piece_val.kind = VALUE_STRING;
                                piece_val.string_length = piece_len;
                                piece_val.owned_string = piece;
                                if (!append_list_item(parser, list, piece_val, name)) {
                                    ok = 0;
                                    break;
                                }
                            }
                            free(src_buf);
                            if (ok) {
                                result = number_value(0.0);
                                result.kind = VALUE_LIST;
                                result.list = list;
                            }
                        }
                    }
                }
            } else if (token_matches(parser, name, "વિભાજન_પંક્તિ") ||
                       token_matches(parser, name, "vibhaajan_pankti") ||
                       token_matches(parser, name, "પંક્તિઓ") ||
                       token_matches(parser, name, "panktiyo") ||
                       token_matches(parser, name, "પંક્તિ_ભાગ") ||
                       token_matches(parser, name, "pankti_bhag")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_STRING_FOR_VIBHAAJAN_PANKTI);
                } else {
                    List *list = create_list(parser, name);
                    if (list != NULL) {
                        size_t length = decoded_string_length(parser, arguments[0]);
                        char *buffer = (char *)malloc(length + 1);
                        if (buffer == NULL) {
                            report_error(parser, name.line, name.column,
                                         MESSAGE_OUT_OF_MEMORY);
                        } else {
                            copy_value_string(parser, arguments[0], buffer);
                            buffer[length] = '\0';
                            int ok = 1;
                            if (length > 0) {
                                size_t line_start = 0;
                                size_t i = 0;
                                while (i < length) {
                                    if (buffer[i] == '\r' || buffer[i] == '\n') {
                                        size_t line_len = i - line_start;
                                        char *line = (char *)malloc(line_len + 1);
                                        if (line == NULL) {
                                            report_error(parser, name.line, name.column,
                                                         MESSAGE_OUT_OF_MEMORY);
                                            ok = 0;
                                            break;
                                        }
                                        memcpy(line, buffer + line_start, line_len);
                                        line[line_len] = '\0';
                                        if (!store_owned_string(parser, name, line)) {
                                            ok = 0;
                                            break;
                                        }
                                        Value item = number_value(0.0);
                                        item.kind = VALUE_STRING;
                                        item.string_length = line_len;
                                        item.owned_string = line;
                                        if (!append_list_item(parser, list, item, name)) {
                                            ok = 0;
                                            break;
                                        }
                                        if (buffer[i] == '\r' && i + 1 < length && buffer[i + 1] == '\n') {
                                            i += 2;
                                        } else {
                                            i += 1;
                                        }
                                        line_start = i;
                                    } else {
                                        i++;
                                    }
                                }
                                if (ok && line_start < length) {
                                    size_t line_len = length - line_start;
                                    char *line = (char *)malloc(line_len + 1);
                                    if (line == NULL) {
                                        report_error(parser, name.line, name.column,
                                                     MESSAGE_OUT_OF_MEMORY);
                                        ok = 0;
                                    } else {
                                        memcpy(line, buffer + line_start, line_len);
                                        line[line_len] = '\0';
                                        if (!store_owned_string(parser, name, line)) {
                                            ok = 0;
                                        } else {
                                            Value item = number_value(0.0);
                                            item.kind = VALUE_STRING;
                                            item.string_length = line_len;
                                            item.owned_string = line;
                                            if (!append_list_item(parser, list, item, name)) {
                                                ok = 0;
                                            }
                                        }
                                    }
                                }
                            }
                            free(buffer);
                            if (ok) {
                                result = number_value(0.0);
                                result.kind = VALUE_LIST;
                                result.list = list;
                            }
                        }
                    }
                }
            } else if (token_matches(parser, name, "જમણે_કાપો") ||
                       token_matches(parser, name, "jamne_kapo") ||
                       token_matches(parser, name, "જમણે_સાફ") ||
                       token_matches(parser, name, "jamne_saf")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_STRING_FOR_JAMNE_KAPO);
                } else {
                    size_t length = decoded_string_length(parser, arguments[0]);
                    char *buffer = (char *)malloc(length + 1);
                    if (buffer == NULL) {
                        report_error(parser, name.line, name.column,
                                     MESSAGE_OUT_OF_MEMORY);
                    } else {
                        size_t end = length;
                        char *trimmed;

                        copy_value_string(parser, arguments[0], buffer);
                        buffer[length] = '\0';

                        while (end > 0 &&
                               (buffer[end - 1] == ' ' || buffer[end - 1] == '\t' ||
                                buffer[end - 1] == '\r' || buffer[end - 1] == '\n')) {
                            end--;
                        }
                        trimmed = (char *)malloc(end + 1);
                        if (trimmed == NULL) {
                            free(buffer);
                            report_error(parser, name.line, name.column,
                                         MESSAGE_OUT_OF_MEMORY);
                        } else {
                            memcpy(trimmed, buffer, end);
                            trimmed[end] = '\0';
                            free(buffer);
                            if (!store_input_string(parser, name, trimmed)) {
                                result = number_value(0.0);
                            } else {
                                result.kind = VALUE_STRING;
                                result.string_offset = 0;
                                result.string_length = end;
                                result.owned_string = trimmed;
                            }
                        }
                    }
                }
            } else if (token_matches(parser, name, "ડાબે_કાપો") ||
                       token_matches(parser, name, "dabe_kapo") ||
                       token_matches(parser, name, "ડાબે_સાફ") ||
                       token_matches(parser, name, "dabe_saf")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_STRING_FOR_DABE_KAPO);
                } else {
                    size_t length = decoded_string_length(parser, arguments[0]);
                    char *buffer = (char *)malloc(length + 1);
                    if (buffer == NULL) {
                        report_error(parser, name.line, name.column,
                                     MESSAGE_OUT_OF_MEMORY);
                    } else {
                        size_t start = 0;
                        size_t trimmed_len;
                        char *trimmed;

                        copy_value_string(parser, arguments[0], buffer);
                        buffer[length] = '\0';

                        while (start < length &&
                               (buffer[start] == ' ' || buffer[start] == '\t' ||
                                buffer[start] == '\r' || buffer[start] == '\n')) {
                            start++;
                        }
                        trimmed_len = length - start;
                        trimmed = (char *)malloc(trimmed_len + 1);
                        if (trimmed == NULL) {
                            free(buffer);
                            report_error(parser, name.line, name.column,
                                         MESSAGE_OUT_OF_MEMORY);
                        } else {
                            memcpy(trimmed, buffer + start, trimmed_len);
                            trimmed[trimmed_len] = '\0';
                            free(buffer);
                            if (!store_input_string(parser, name, trimmed)) {
                                result = number_value(0.0);
                            } else {
                                result.kind = VALUE_STRING;
                                result.string_offset = 0;
                                result.string_length = trimmed_len;
                                result.owned_string = trimmed;
                            }
                        }
                    }
                }
            } else if (token_matches(parser, name, "ગણતરી") ||
                       token_matches(parser, name, "ganatari") ||
                       token_matches(parser, name, "ગણતરી_વસ્તુ") ||
                       token_matches(parser, name, "ganatari_vastu")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST &&
                           arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_LIST_OR_STRING_FOR_GANATARI);
                } else if (arguments[0].kind == VALUE_STRING &&
                           arguments[1].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_STRING_SECOND_FOR_GANATARI);
                } else if (arguments[0].kind == VALUE_LIST) {
                    List *list = arguments[0].list;
                    double count = 0.0;
                    size_t i;
                    for (i = 0; i < list->count; i++) {
                        if (values_are_equal(parser, list->items[i], arguments[1])) {
                            count += 1.0;
                        }
                    }
                    result = number_value(count);
                } else {
                    size_t h_len = decoded_string_length(parser, arguments[0]);
                    size_t n_len = decoded_string_length(parser, arguments[1]);
                    if (n_len == 0) {
                        result = number_value(0.0);
                    } else {
                        char *h_buf = (char *)malloc(h_len + 1);
                        char *n_buf = (char *)malloc(n_len + 1);
                        if (h_buf == NULL || n_buf == NULL) {
                            free(h_buf);
                            free(n_buf);
                            report_error(parser, name.line, name.column,
                                         MESSAGE_OUT_OF_MEMORY);
                        } else {
                            size_t pos = 0;
                            double count = 0.0;
                            copy_value_string(parser, arguments[0], h_buf);
                            h_buf[h_len] = '\0';
                            copy_value_string(parser, arguments[1], n_buf);
                            n_buf[n_len] = '\0';
                            if (h_len >= n_len) {
                                size_t max_pos = h_len - n_len;
                                while (pos <= max_pos) {
                                    if (memcmp(h_buf + pos, n_buf, n_len) == 0) {
                                        count += 1.0;
                                        pos += n_len;
                                    } else {
                                        pos++;
                                    }
                                }
                            }
                            free(h_buf);
                            free(n_buf);
                            result = number_value(count);
                        }
                    }
                }
            } else if (token_matches(parser, name, "યાદી_મહત્તમ") ||
                       token_matches(parser, name, "yadi_mahatam")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_LIST_FOR_YADI_MAHATAM);
                } else if (arguments[0].list->count == 0) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EMPTY_LIST_FOR_YADI_MAHATAM);
                } else {
                    List *list = arguments[0].list;
                    double max_val = 0.0;
                    int ok = 1;
                    for (size_t i = 0; i < list->count; i++) {
                        if (list->items[i].kind != VALUE_NUMBER) {
                            report_error(parser, name.line, name.column,
                                         MESSAGE_EXPECTED_NUMERIC_LIST_FOR_YADI_MAHATAM);
                            ok = 0;
                            break;
                        }
                        if (i == 0 || list->items[i].number > max_val) {
                            max_val = list->items[i].number;
                        }
                    }
                    if (ok) {
                        result = number_value(max_val);
                    }
                }
            } else if (token_matches(parser, name, "યાદી_ન્યૂનતમ") ||
                       token_matches(parser, name, "yadi_nyunatam")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_LIST_FOR_YADI_NYUNATAM);
                } else if (arguments[0].list->count == 0) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EMPTY_LIST_FOR_YADI_NYUNATAM);
                } else {
                    List *list = arguments[0].list;
                    double min_val = 0.0;
                    int ok = 1;
                    for (size_t i = 0; i < list->count; i++) {
                        if (list->items[i].kind != VALUE_NUMBER) {
                            report_error(parser, name.line, name.column,
                                         MESSAGE_EXPECTED_NUMERIC_LIST_FOR_YADI_NYUNATAM);
                            ok = 0;
                            break;
                        }
                        if (i == 0 || list->items[i].number < min_val) {
                            min_val = list->items[i].number;
                        }
                    }
                    if (ok) {
                        result = number_value(min_val);
                    }
                }
            } else if (token_matches(parser, name, "સરવાળો_યાદી") ||
                       token_matches(parser, name, "sarvalo_yadi")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_LIST_FOR_SARVALO_YADI);
                } else {
                    List *list = arguments[0].list;
                    double sum = 0.0;
                    int ok = 1;
                    for (size_t i = 0; i < list->count; i++) {
                        if (list->items[i].kind != VALUE_NUMBER) {
                            report_error(parser, name.line, name.column,
                                         MESSAGE_EXPECTED_NUMERIC_LIST_ELEMENTS);
                            ok = 0;
                            break;
                        }
                        sum += list->items[i].number;
                    }
                    if (ok) {
                        result = number_value(sum);
                    }
                }
            } else if (token_matches(parser, name, "યાદી_ભરો") ||
                       token_matches(parser, name, "yadi_bharo")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_NUMBER ||
                           arguments[0].number < 0.0 ||
                           arguments[0].number >= (double)(size_t)-1 ||
                           arguments[0].number != (double)(size_t)arguments[0].number) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_YADI_BHARO_COUNT_INTEGER);
                } else {
                    size_t count = (size_t)arguments[0].number;
                    List *list = create_list(parser, name);
                    if (list != NULL) {
                        int ok = 1;
                        for (size_t i = 0; i < count; i++) {
                            if (!append_list_item(parser, list, arguments[1], name)) {
                                ok = 0;
                                break;
                            }
                        }
                        if (ok) {
                            result.kind = VALUE_LIST;
                            result.list = list;
                        }
                    }
                }
            } else if (token_matches(parser, name, "કોડ_થી_અક્ષર") ||
                       token_matches(parser, name, "kod_thi_akshar")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_NUMBER) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_NUMERIC_MATH_ARGUMENT);
                } else {
                    double num = arguments[0].number;
                    if (num < 0.0 || num > 0x10FFFF || num != floor(num) || (num >= 0xD800 && num <= 0xDFFF)) {
                        report_error(parser, name.line, name.column,
                                     MESSAGE_INVALID_UNICODE_CODEPOINT);
                    } else {
                        char *str = (char *)malloc(5);
                        if (str == NULL) {
                            report_error(parser, name.line, name.column, MESSAGE_OUT_OF_MEMORY);
                        } else {
                            size_t byte_len = utf8_encode_codepoint((unsigned int)num, str);
                            str[byte_len] = '\0';
                            if (!store_owned_string(parser, name, str)) {
                                free(str);
                            } else {
                                result.kind = VALUE_STRING;
                                result.string_length = byte_len;
                                result.owned_string = str;
                            }
                        }
                    }
                }
            } else if (token_matches(parser, name, "અક્ષર_કોડ") ||
                       token_matches(parser, name, "akshar_kod")) {
                if (argument_count != 1 && argument_count != 2) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_STRING_FOR_AKSHAR_KOD);
                } else if (argument_count == 2 && (arguments[1].kind != VALUE_NUMBER ||
                           arguments[1].number < 0.0 ||
                           arguments[1].number >= (double)(size_t)-1 ||
                           arguments[1].number != (double)(size_t)arguments[1].number)) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_AKSHAR_KOD_INTEGER);
                } else {
                    size_t length = decoded_string_length(parser, arguments[0]);
                    char *buffer = (char *)malloc(length + 1);
                    if (buffer == NULL) {
                        report_error(parser, name.line, name.column, MESSAGE_OUT_OF_MEMORY);
                    } else {
                        copy_value_string(parser, arguments[0], buffer);
                        buffer[length] = '\0';
                        size_t total_cp = utf8_total_codepoints(buffer, length);
                        size_t target_idx = 0;
                        if (argument_count == 2) {
                            target_idx = (size_t)arguments[1].number;
                        }
                        if (target_idx >= total_cp) {
                            free(buffer);
                            report_error(parser, name.line, name.column,
                                         MESSAGE_AKSHAR_KOD_INDEX_OUT_OF_RANGE);
                        } else {
                            size_t b_start = utf8_codepoint_to_byte_offset(buffer, length, target_idx);
                            size_t b_end = utf8_codepoint_to_byte_offset(buffer, length, target_idx + 1);
                            unsigned int cp = utf8_decode_codepoint(buffer + b_start, b_end - b_start);
                            free(buffer);
                            result = number_value((double)cp);
                        }
                    }
                }
            } else if (token_matches(parser, name, "લઘુગણક") ||
                       token_matches(parser, name, "laghuganak")) {
                if (argument_count != 1 && argument_count != 2) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_NUMBER ||
                           (argument_count == 2 && arguments[1].kind != VALUE_NUMBER)) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_NUMERIC_MATH_ARGUMENT);
                } else if (arguments[0].number <= 0.0) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_LAGHUGANAK_DOMAIN_ERROR);
                } else if (argument_count == 2 && (arguments[1].number <= 0.0 || arguments[1].number == 1.0)) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_LAGHUGANAK_BASE_ERROR);
                } else {
                    double n = arguments[0].number;
                    if (argument_count == 1) {
                        result = number_value(log(n));
                    } else {
                        double base = arguments[1].number;
                        result = number_value(log(n) / log(base));
                    }
                }
            } else if (token_matches(parser, name, "ચિહ્ન") ||
                       token_matches(parser, name, "chihna")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_NUMBER) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_NUMERIC_MATH_ARGUMENT);
                } else {
                    double n = arguments[0].number;
                    if (n > 0.0) {
                        result = number_value(1.0);
                    } else if (n < 0.0) {
                        result = number_value(-1.0);
                    } else {
                        result = number_value(0.0);
                    }
                }
            } else if (token_matches(parser, name, "ઈ") ||
                       token_matches(parser, name, "e")) {
                if (argument_count != 0) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = number_value(GUJARATI_E);
                }
            } else if (token_matches(parser, name, "પાઈ") ||
                       token_matches(parser, name, "pi")) {
                if (argument_count != 0) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = number_value(GUJARATI_PI);
                }
            } else if (token_matches(parser, name, "વિસ્તારો") ||
                       token_matches(parser, name, "vistaro")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST ||
                           arguments[1].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_LIST_FOR_VISTARO);
                } else {
                    List *dst = arguments[0].list;
                    List *src = arguments[1].list;
                    size_t count = src->count;
                    int success = 1;
                    for (size_t i = 0; i < count; i++) {
                        if (!append_list_item(parser, dst, src->items[i], name)) {
                            success = 0;
                            break;
                        }
                    }
                    if (success) {
                        result = arguments[0];
                    }
                }
            } else if (token_matches(parser, name, "ઉમેરો") ||
                       token_matches(parser, name, "umero")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_LIST_FOR_UMERO);
                } else {
                    if (append_list_item(parser, arguments[0].list, arguments[1], name)) {
                        result = arguments[0];
                    }
                }
            } else if (token_matches(parser, name, "કાપો") ||
                       token_matches(parser, name, "kapo")) {
                if (argument_count != 2 && argument_count != 3) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_STRING_FOR_KAPO);
                } else if (arguments[1].kind != VALUE_NUMBER ||
                           arguments[1].number < 0.0 ||
                           arguments[1].number >= (double)(size_t)-1 ||
                           arguments[1].number != (double)(size_t)arguments[1].number ||
                           (argument_count == 3 &&
                            (arguments[2].kind != VALUE_NUMBER ||
                             arguments[2].number < 0.0 ||
                             arguments[2].number >= (double)(size_t)-1 ||
                             arguments[2].number != (double)(size_t)arguments[2].number))) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_KAPO_INTEGER);
                } else {
                    size_t length = decoded_string_length(parser, arguments[0]);
                    char *buffer = (char *)malloc(length + 1);
                    if (buffer == NULL) {
                        report_error(parser, name.line, name.column,
                                     MESSAGE_OUT_OF_MEMORY);
                    } else {
                        size_t total_cp;
                        size_t start_cp;
                        size_t end_cp;
                        size_t start_byte;
                        size_t end_byte;
                        size_t slice_bytes;
                        char *slice;

                        copy_value_string(parser, arguments[0], buffer);
                        buffer[length] = '\0';
                        total_cp = utf8_total_codepoints(buffer, length);
                        start_cp = (size_t)arguments[1].number;
                        if (start_cp >= total_cp) {
                            free(buffer);
                            slice = (char *)malloc(1);
                            if (slice == NULL) {
                                report_error(parser, name.line, name.column,
                                             MESSAGE_OUT_OF_MEMORY);
                            } else {
                                slice[0] = '\0';
                                if (store_owned_string(parser, name, slice)) {
                                    result = number_value(0.0);
                                    result.kind = VALUE_STRING;
                                    result.string_length = 0;
                                    result.owned_string = slice;
                                }
                            }
                        } else {
                            if (argument_count == 2) {
                                end_cp = total_cp;
                            } else {
                                size_t req_len = (size_t)arguments[2].number;
                                end_cp = (start_cp + req_len > total_cp) ?
                                         total_cp : start_cp + req_len;
                            }
                            start_byte = utf8_codepoint_to_byte_offset(buffer, length, start_cp);
                            end_byte = utf8_codepoint_to_byte_offset(buffer, length, end_cp);
                            slice_bytes = end_byte - start_byte;
                            slice = (char *)malloc(slice_bytes + 1);
                            if (slice == NULL) {
                                free(buffer);
                                report_error(parser, name.line, name.column,
                                             MESSAGE_OUT_OF_MEMORY);
                            } else {
                                memcpy(slice, buffer + start_byte, slice_bytes);
                                slice[slice_bytes] = '\0';
                                free(buffer);
                                if (store_owned_string(parser, name, slice)) {
                                    result = number_value(0.0);
                                    result.kind = VALUE_STRING;
                                    result.string_length = slice_bytes;
                                    result.owned_string = slice;
                                }
                            }
                        }
                    }
                }
            } else if (token_matches(parser, name, "શોધો") ||
                       token_matches(parser, name, "shodho")) {
                if (argument_count != 2 && argument_count != 3) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING ||
                           arguments[1].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_STRING_FOR_SHODHO);
                } else if (argument_count == 3 &&
                           (arguments[2].kind != VALUE_NUMBER ||
                            arguments[2].number < 0.0 ||
                            arguments[2].number >= (double)(size_t)-1 ||
                            arguments[2].number != (double)(size_t)arguments[2].number)) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_SHODHO_INTEGER);
                } else {
                    size_t h_len = decoded_string_length(parser, arguments[0]);
                    size_t n_len = decoded_string_length(parser, arguments[1]);
                    char *h_buf = (char *)malloc(h_len + 1);
                    char *n_buf = (char *)malloc(n_len + 1);
                    if (h_buf == NULL || n_buf == NULL) {
                        free(h_buf);
                        free(n_buf);
                        report_error(parser, name.line, name.column,
                                     MESSAGE_OUT_OF_MEMORY);
                    } else {
                        size_t start_cp;
                        size_t total_h_cp;
                        copy_value_string(parser, arguments[0], h_buf);
                        h_buf[h_len] = '\0';
                        copy_value_string(parser, arguments[1], n_buf);
                        n_buf[n_len] = '\0';
                        start_cp = (argument_count == 3) ? (size_t)arguments[2].number : 0;
                        total_h_cp = utf8_total_codepoints(h_buf, h_len);
                        if (start_cp > total_h_cp) {
                            free(h_buf);
                            free(n_buf);
                            result = number_value(-1.0);
                        } else if (n_len == 0) {
                            free(h_buf);
                            free(n_buf);
                            result = number_value((double)start_cp);
                        } else {
                            size_t start_byte = utf8_codepoint_to_byte_offset(h_buf, h_len, start_cp);
                            double found = -1.0;
                            if (start_byte + n_len <= h_len) {
                                size_t max_pos = h_len - n_len;
                                size_t pos = start_byte;
                                while (pos <= max_pos) {
                                    if (memcmp(h_buf + pos, n_buf, n_len) == 0) {
                                        size_t cp_idx = 0;
                                        size_t k;
                                        for (k = 0; k < pos; k++) {
                                            if (((unsigned char)h_buf[k] & 0xC0) != 0x80) {
                                                cp_idx++;
                                            }
                                        }
                                        found = (double)cp_idx;
                                        break;
                                    }
                                    pos++;
                                    while (pos <= max_pos && ((unsigned char)h_buf[pos] & 0xC0) == 0x80) {
                                        pos++;
                                    }
                                }
                            }
                            free(h_buf);
                            free(n_buf);
                            result = number_value(found);
                        }
                    }
                }
            } else if (token_matches(parser, name, "કાઢો") ||
                       token_matches(parser, name, "kadho")) {
                if (argument_count != 1 && argument_count != 2) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_LIST_FOR_KADHO);
                } else if (arguments[0].list->count == 0) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_KADHO_EMPTY_LIST);
                } else {
                    size_t target_idx = 0;
                    int valid = 1;
                    if (argument_count == 1) {
                        target_idx = arguments[0].list->count - 1;
                    } else {
                        if (arguments[1].kind != VALUE_NUMBER ||
                            arguments[1].number < 0.0 ||
                            arguments[1].number >= (double)(size_t)-1 ||
                            arguments[1].number != (double)(size_t)arguments[1].number) {
                            report_error(parser, name.line, name.column,
                                         MESSAGE_LIST_INDEX_MUST_BE_INTEGER);
                            valid = 0;
                        } else if ((size_t)arguments[1].number >= arguments[0].list->count) {
                            report_error(parser, name.line, name.column,
                                         MESSAGE_LIST_INDEX_OUT_OF_RANGE);
                            valid = 0;
                        } else {
                            target_idx = (size_t)arguments[1].number;
                        }
                    }
                    if (valid) {
                        size_t i;
                        result = arguments[0].list->items[target_idx];
                        for (i = target_idx; i + 1 < arguments[0].list->count; i++) {
                            arguments[0].list->items[i] = arguments[0].list->items[i + 1];
                        }
                        arguments[0].list->count--;
                    }
                }
            } else if (token_matches(parser, name, "પહેલી_એબીસીડી") ||
                       token_matches(parser, name, "peli_abcd")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_STRING_FOR_CASE);
                } else {
                    size_t length = decoded_string_length(parser, arguments[0]);
                    char *buffer = (char *)malloc(length + 1);
                    if (buffer == NULL) {
                        report_error(parser, name.line, name.column,
                                     MESSAGE_OUT_OF_MEMORY);
                    } else {
                        size_t i;
                        copy_value_string(parser, arguments[0], buffer);
                        buffer[length] = '\0';
                        for (i = 0; i < length; i++) {
                            if (buffer[i] >= 'a' && buffer[i] <= 'z') {
                                buffer[i] = (char)(buffer[i] - ('a' - 'A'));
                            }
                        }
                        if (store_owned_string(parser, name, buffer)) {
                            result = number_value(0.0);
                            result.kind = VALUE_STRING;
                            result.string_length = length;
                            result.owned_string = buffer;
                        }
                    }
                }
            } else if (token_matches(parser, name, "બીજી_એબીસીડી") ||
                       token_matches(parser, name, "biji_abcd")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_STRING_FOR_CASE);
                } else {
                    size_t length = decoded_string_length(parser, arguments[0]);
                    char *buffer = (char *)malloc(length + 1);
                    if (buffer == NULL) {
                        report_error(parser, name.line, name.column,
                                     MESSAGE_OUT_OF_MEMORY);
                    } else {
                        size_t i;
                        copy_value_string(parser, arguments[0], buffer);
                        buffer[length] = '\0';
                        for (i = 0; i < length; i++) {
                            if (buffer[i] >= 'A' && buffer[i] <= 'Z') {
                                buffer[i] = (char)(buffer[i] + ('a' - 'A'));
                            }
                        }
                        if (store_owned_string(parser, name, buffer)) {
                            result = number_value(0.0);
                            result.kind = VALUE_STRING;
                            result.string_length = length;
                            result.owned_string = buffer;
                        }
                    }
                }
            } else if (token_matches(parser, name, "મહત્તમ") ||
                       token_matches(parser, name, "mahatam")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_NUMBER ||
                           arguments[1].kind != VALUE_NUMBER) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_NUMERIC_MATH_ARGUMENT);
                } else {
                    double a = arguments[0].number;
                    double b = arguments[1].number;
                    result = number_value(a >= b ? a : b);
                }
            } else if (token_matches(parser, name, "ન્યૂનતમ") ||
                       token_matches(parser, name, "nyunatam")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_NUMBER ||
                           arguments[1].kind != VALUE_NUMBER) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_NUMERIC_MATH_ARGUMENT);
                } else {
                    double a = arguments[0].number;
                    double b = arguments[1].number;
                    result = number_value(a <= b ? a : b);
                }
            } else if (token_matches(parser, name, "ધન_મૂલ્ય") ||
                       token_matches(parser, name, "dhan_mulya")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_NUMBER) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_NUMERIC_MATH_ARGUMENT);
                } else {
                    double val = arguments[0].number;
                    result = number_value(val < 0.0 ? -val : val);
                }
            } else if (token_matches(parser, name, "સીમા") ||
                       token_matches(parser, name, "sima")) {
                if (argument_count != 3) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_NUMBER ||
                           arguments[1].kind != VALUE_NUMBER ||
                           arguments[2].kind != VALUE_NUMBER) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_NUMERIC_MATH_ARGUMENT);
                } else if (arguments[1].number > arguments[2].number) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_SIMA_MIN_GREATER_THAN_MAX);
                } else {
                    double val = arguments[0].number;
                    double min_b = arguments[1].number;
                    double max_b = arguments[2].number;
                    if (val < min_b) {
                        result = number_value(min_b);
                    } else if (val > max_b) {
                        result = number_value(max_b);
                    } else {
                        result = number_value(val);
                    }
                }
            } else if (token_matches(parser, name, "બીજ") ||
                       token_matches(parser, name, "beej")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_NUMBER) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_NUMERIC_MATH_ARGUMENT);
                } else {
                    double s = arguments[0].number;
                    set_prng_seed((unsigned long long)(s < 0.0 ? -s : s));
                    result = null_value();
                }
            } else if (token_matches(parser, name, "યાદચ્છિક") ||
                       token_matches(parser, name, "yadachhik")) {
                if (argument_count != 0 && argument_count != 2) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (argument_count == 0) {
                    result = number_value(next_random_double());
                } else {
                    if (arguments[0].kind != VALUE_NUMBER ||
                        arguments[1].kind != VALUE_NUMBER) {
                        report_error(parser, name.line, name.column,
                                     MESSAGE_EXPECTED_NUMERIC_MATH_ARGUMENT);
                    } else if (arguments[0].number != floor(arguments[0].number) ||
                               arguments[1].number != floor(arguments[1].number)) {
                        report_error(parser, name.line, name.column,
                                     MESSAGE_EXPECTED_INTEGER_YADACHHIK);
                    } else if (arguments[0].number > arguments[1].number) {
                        report_error(parser, name.line, name.column,
                                     MESSAGE_YADACHHIK_MIN_GREATER_THAN_MAX);
                    } else {
                        long long min_val = (long long)arguments[0].number;
                        long long max_val = (long long)arguments[1].number;
                        unsigned long long range = (unsigned long long)(max_val - min_val) + 1ULL;
                        double r = next_random_double();
                        long long offset = (long long)(r * (double)range);
                        if (offset >= (long long)range) {
                            offset = (long long)range - 1;
                        }
                        result = number_value((double)(min_val + offset));
                    }
                }
            } else if (token_matches(parser, name, "ઉલટાવો") ||
                       token_matches(parser, name, "ultavo")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_LIST_FOR_ULTAVO);
                } else {
                    if (arguments[0].list->count > 1) {
                        size_t left = 0;
                        size_t right = arguments[0].list->count - 1;
                        while (left < right) {
                            Value temp = arguments[0].list->items[left];
                            arguments[0].list->items[left] = arguments[0].list->items[right];
                            arguments[0].list->items[right] = temp;
                            left++;
                            right--;
                        }
                    }
                    result = arguments[0];
                }
            } else if (token_matches(parser, name, "ભાગ") ||
                       token_matches(parser, name, "bhag")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING ||
                           arguments[1].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_STRING_FOR_BHAG);
                } else {
                    List *list = create_list(parser, name);
                    if (list != NULL) {
                        size_t src_len = decoded_string_length(parser, arguments[0]);
                        size_t delim_len = decoded_string_length(parser, arguments[1]);
                        char *src_buf = (char *)malloc(src_len + 1);
                        char *delim_buf = (char *)malloc(delim_len + 1);
                        if (src_buf == NULL || delim_buf == NULL) {
                            free(src_buf);
                            free(delim_buf);
                            report_error(parser, name.line, name.column,
                                         MESSAGE_OUT_OF_MEMORY);
                        } else {
                            copy_value_string(parser, arguments[0], src_buf);
                            src_buf[src_len] = '\0';
                            copy_value_string(parser, arguments[1], delim_buf);
                            delim_buf[delim_len] = '\0';

                            if (delim_len == 0) {
                                size_t total_cp = utf8_total_codepoints(src_buf, src_len);
                                size_t cp;
                                int ok = 1;
                                for (cp = 0; cp < total_cp; cp++) {
                                    size_t b_start = utf8_codepoint_to_byte_offset(src_buf, src_len, cp);
                                    size_t b_end = utf8_codepoint_to_byte_offset(src_buf, src_len, cp + 1);
                                    size_t piece_len = b_end - b_start;
                                    char *piece = (char *)malloc(piece_len + 1);
                                    if (piece == NULL) {
                                        report_error(parser, name.line, name.column,
                                                     MESSAGE_OUT_OF_MEMORY);
                                        ok = 0;
                                        break;
                                    }
                                    memcpy(piece, src_buf + b_start, piece_len);
                                    piece[piece_len] = '\0';
                                    if (!store_owned_string(parser, name, piece)) {
                                        ok = 0;
                                        break;
                                    }
                                    Value piece_val = number_value(0.0);
                                    piece_val.kind = VALUE_STRING;
                                    piece_val.string_length = piece_len;
                                    piece_val.owned_string = piece;
                                    if (!append_list_item(parser, list, piece_val, name)) {
                                        ok = 0;
                                        break;
                                    }
                                }
                                free(src_buf);
                                free(delim_buf);
                                if (ok) {
                                    result = number_value(0.0);
                                    result.kind = VALUE_LIST;
                                    result.list = list;
                                }
                            } else {
                                size_t cur = 0;
                                int ok = 1;
                                while (cur <= src_len) {
                                    size_t match_pos = (size_t)-1;
                                    size_t scan;
                                    for (scan = cur; scan + delim_len <= src_len; scan++) {
                                        if (memcmp(src_buf + scan, delim_buf, delim_len) == 0) {
                                            match_pos = scan;
                                            break;
                                        }
                                    }
                                    if (match_pos != (size_t)-1) {
                                        size_t part_len = match_pos - cur;
                                        char *part = (char *)malloc(part_len + 1);
                                        if (part == NULL) {
                                            report_error(parser, name.line, name.column,
                                                         MESSAGE_OUT_OF_MEMORY);
                                            ok = 0;
                                            break;
                                        }
                                        memcpy(part, src_buf + cur, part_len);
                                        part[part_len] = '\0';
                                        if (!store_owned_string(parser, name, part)) {
                                            ok = 0;
                                            break;
                                        }
                                        Value item = number_value(0.0);
                                        item.kind = VALUE_STRING;
                                        item.string_length = part_len;
                                        item.owned_string = part;
                                        if (!append_list_item(parser, list, item, name)) {
                                            ok = 0;
                                            break;
                                        }
                                        cur = match_pos + delim_len;
                                    } else {
                                        size_t part_len = src_len - cur;
                                        char *part = (char *)malloc(part_len + 1);
                                        if (part == NULL) {
                                            report_error(parser, name.line, name.column,
                                                         MESSAGE_OUT_OF_MEMORY);
                                            ok = 0;
                                            break;
                                        }
                                        memcpy(part, src_buf + cur, part_len);
                                        part[part_len] = '\0';
                                        if (!store_owned_string(parser, name, part)) {
                                            ok = 0;
                                            break;
                                        }
                                        Value item = number_value(0.0);
                                        item.kind = VALUE_STRING;
                                        item.string_length = part_len;
                                        item.owned_string = part;
                                        if (!append_list_item(parser, list, item, name)) {
                                            ok = 0;
                                            break;
                                        }
                                        break;
                                    }
                                }
                                free(src_buf);
                                free(delim_buf);
                                if (ok) {
                                    result = number_value(0.0);
                                    result.kind = VALUE_LIST;
                                    result.list = list;
                                }
                            }
                        }
                    }
                }
            } else if (token_matches(parser, name, "જોડો") ||
                       token_matches(parser, name, "jodo")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST ||
                           arguments[1].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_LIST_AND_STRING_FOR_JODO);
                } else {
                    size_t sep_len = decoded_string_length(parser, arguments[1]);
                    char *sep_buf = (char *)malloc(sep_len + 1);
                    if (sep_buf == NULL) {
                        report_error(parser, name.line, name.column,
                                     MESSAGE_OUT_OF_MEMORY);
                    } else {
                        List *ancestors[256];
                        StringBuffer sb;
                        size_t i;
                        copy_value_string(parser, arguments[1], sep_buf);
                        sep_buf[sep_len] = '\0';
                        sb_init(&sb);
                        if (sb.failed) {
                            free(sep_buf);
                            report_error(parser, name.line, name.column,
                                         MESSAGE_OUT_OF_MEMORY_FOR_STRING);
                        } else {
                            for (i = 0; i < arguments[0].list->count; i++) {
                                if (i > 0 && sep_len > 0) {
                                    sb_append(&sb, sep_buf, sep_len);
                                }
                                format_value_to_buffer(parser,
                                                       arguments[0].list->items[i],
                                                       &sb, ancestors, 0);
                            }
                            free(sep_buf);
                            if (sb.failed) {
                                free(sb.data);
                                report_error(parser, name.line, name.column,
                                             MESSAGE_OUT_OF_MEMORY_FOR_STRING);
                            } else {
                                if (store_owned_string(parser, name, sb.data)) {
                                    result = number_value(0.0);
                                    result.kind = VALUE_STRING;
                                    result.string_length = sb.length;
                                    result.owned_string = sb.data;
                                }
                            }
                        }
                    }
                }
            } else if (token_matches(parser, name, "સાફ") ||
                       token_matches(parser, name, "saf")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_STRING_FOR_SAF);
                } else {
                    size_t length = decoded_string_length(parser, arguments[0]);
                    char *buffer = (char *)malloc(length + 1);
                    if (buffer == NULL) {
                        report_error(parser, name.line, name.column,
                                     MESSAGE_OUT_OF_MEMORY);
                    } else {
                        size_t start = 0;
                        size_t end;
                        size_t trimmed_len;
                        char *trimmed;

                        copy_value_string(parser, arguments[0], buffer);
                        buffer[length] = '\0';

                        while (start < length &&
                               (buffer[start] == ' ' || buffer[start] == '\t' ||
                                buffer[start] == '\r' || buffer[start] == '\n')) {
                            start++;
                        }
                        if (start == length) {
                            free(buffer);
                            trimmed = (char *)malloc(1);
                            if (trimmed == NULL) {
                                report_error(parser, name.line, name.column,
                                             MESSAGE_OUT_OF_MEMORY);
                            } else {
                                trimmed[0] = '\0';
                                if (store_owned_string(parser, name, trimmed)) {
                                    result = number_value(0.0);
                                    result.kind = VALUE_STRING;
                                    result.string_length = 0;
                                    result.owned_string = trimmed;
                                }
                            }
                        } else {
                            end = length;
                            while (end > start &&
                                   (buffer[end - 1] == ' ' || buffer[end - 1] == '\t' ||
                                    buffer[end - 1] == '\r' || buffer[end - 1] == '\n')) {
                                end--;
                            }
                            trimmed_len = end - start;
                            trimmed = (char *)malloc(trimmed_len + 1);
                            if (trimmed == NULL) {
                                free(buffer);
                                report_error(parser, name.line, name.column,
                                             MESSAGE_OUT_OF_MEMORY);
                            } else {
                                memcpy(trimmed, buffer + start, trimmed_len);
                                trimmed[trimmed_len] = '\0';
                                free(buffer);
                                if (store_owned_string(parser, name, trimmed)) {
                                    result = number_value(0.0);
                                    result.kind = VALUE_STRING;
                                    result.string_length = trimmed_len;
                                    result.owned_string = trimmed;
                                }
                            }
                        }
                    }
                }
            } else if (token_matches(parser, name, "ઘાત") ||
                       token_matches(parser, name, "ghat")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_NUMBER ||
                           arguments[1].kind != VALUE_NUMBER) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_NUMERIC_MATH_ARGUMENT);
                } else if (arguments[0].number == 0.0 && arguments[1].number < 0.0) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_DIVISION_BY_ZERO);
                } else {
                    result = number_value(pow(arguments[0].number, arguments[1].number));
                }
            } else if (token_matches(parser, name, "મૂળ") ||
                       token_matches(parser, name, "mul")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_NUMBER) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_NUMERIC_MATH_ARGUMENT);
                } else if (arguments[0].number < 0.0) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_NEGATIVE_SQUARE_ROOT);
                } else {
                    result = number_value(sqrt(arguments[0].number));
                }
            } else if (token_matches(parser, name, "ગોઠવો") ||
                       token_matches(parser, name, "gothvo")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_LIST_FOR_GOTHVO);
                } else {
                    List *list = arguments[0].list;
                    if (list->count > 1) {
                        size_t i;
                        for (i = 1; i < list->count; i++) {
                            Value key = list->items[i];
                            size_t j = i;
                            while (j > 0 && compare_sort_values(parser, list->items[j - 1], key) > 0) {
                                list->items[j] = list->items[j - 1];
                                j--;
                            }
                            list->items[j] = key;
                        }
                    }
                    result = arguments[0];
                }
            } else if (token_matches(parser, name, "બદલો") ||
                       token_matches(parser, name, "badlo")) {
                if (argument_count != 3) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING ||
                           arguments[1].kind != VALUE_STRING ||
                           arguments[2].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_STRING_FOR_BADLO);
                } else {
                    size_t src_len = decoded_string_length(parser, arguments[0]);
                    size_t target_len = decoded_string_length(parser, arguments[1]);
                    size_t repl_len = decoded_string_length(parser, arguments[2]);
                    char *src_buf = (char *)malloc(src_len + 1);
                    char *target_buf = (char *)malloc(target_len + 1);
                    char *repl_buf = (char *)malloc(repl_len + 1);
                    if (src_buf == NULL || target_buf == NULL || repl_buf == NULL) {
                        free(src_buf);
                        free(target_buf);
                        free(repl_buf);
                        report_error(parser, name.line, name.column,
                                     MESSAGE_OUT_OF_MEMORY);
                    } else {
                        copy_value_string(parser, arguments[0], src_buf);
                        src_buf[src_len] = '\0';
                        copy_value_string(parser, arguments[1], target_buf);
                        target_buf[target_len] = '\0';
                        copy_value_string(parser, arguments[2], repl_buf);
                        repl_buf[repl_len] = '\0';

                        if (target_len == 0) {
                            free(target_buf);
                            free(repl_buf);
                            if (store_owned_string(parser, name, src_buf)) {
                                result = number_value(0.0);
                                result.kind = VALUE_STRING;
                                result.string_length = src_len;
                                result.owned_string = src_buf;
                            }
                        } else {
                            StringBuffer sb;
                            size_t cur = 0;
                            sb_init(&sb);
                            if (sb.failed) {
                                free(src_buf);
                                free(target_buf);
                                free(repl_buf);
                                report_error(parser, name.line, name.column,
                                             MESSAGE_OUT_OF_MEMORY_FOR_STRING);
                            } else {
                                while (cur < src_len) {
                                    if (cur + target_len <= src_len &&
                                        memcmp(src_buf + cur, target_buf, target_len) == 0) {
                                        if (repl_len > 0) {
                                            sb_append(&sb, repl_buf, repl_len);
                                        }
                                        cur += target_len;
                                    } else {
                                        sb_append(&sb, src_buf + cur, 1);
                                        cur++;
                                    }
                                }
                                free(src_buf);
                                free(target_buf);
                                free(repl_buf);
                                if (sb.failed) {
                                    free(sb.data);
                                    report_error(parser, name.line, name.column,
                                                 MESSAGE_OUT_OF_MEMORY_FOR_STRING);
                                } else {
                                    if (store_owned_string(parser, name, sb.data)) {
                                        result = number_value(0.0);
                                        result.kind = VALUE_STRING;
                                        result.string_length = sb.length;
                                        result.owned_string = sb.data;
                                    }
                                }
                            }
                        }
                    }
                }
            } else if (token_matches(parser, name, "શરૂઆત_સાથે") ||
                       token_matches(parser, name, "sharuat_sathe")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING ||
                           arguments[1].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_STRING_FOR_PREFIX_SUFFIX);
                } else {
                    size_t str_len = decoded_string_length(parser, arguments[0]);
                    size_t pre_len = decoded_string_length(parser, arguments[1]);
                    if (pre_len > str_len) {
                        result = number_value(0.0);
                    } else if (pre_len == 0) {
                        result = number_value(1.0);
                    } else {
                        char *str_buf = (char *)malloc(str_len + 1);
                        char *pre_buf = (char *)malloc(pre_len + 1);
                        if (str_buf == NULL || pre_buf == NULL) {
                            free(str_buf);
                            free(pre_buf);
                            report_error(parser, name.line, name.column,
                                         MESSAGE_OUT_OF_MEMORY);
                        } else {
                            copy_value_string(parser, arguments[0], str_buf);
                            copy_value_string(parser, arguments[1], pre_buf);
                            result = number_value(memcmp(str_buf, pre_buf, pre_len) == 0 ? 1.0 : 0.0);
                            free(str_buf);
                            free(pre_buf);
                        }
                    }
                }
            } else if (token_matches(parser, name, "અંત_સાથે") ||
                       token_matches(parser, name, "ant_sathe")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING ||
                           arguments[1].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_STRING_FOR_PREFIX_SUFFIX);
                } else {
                    size_t str_len = decoded_string_length(parser, arguments[0]);
                    size_t suf_len = decoded_string_length(parser, arguments[1]);
                    if (suf_len > str_len) {
                        result = number_value(0.0);
                    } else if (suf_len == 0) {
                        result = number_value(1.0);
                    } else {
                        char *str_buf = (char *)malloc(str_len + 1);
                        char *suf_buf = (char *)malloc(suf_len + 1);
                        if (str_buf == NULL || suf_buf == NULL) {
                            free(str_buf);
                            free(suf_buf);
                            report_error(parser, name.line, name.column,
                                         MESSAGE_OUT_OF_MEMORY);
                        } else {
                            copy_value_string(parser, arguments[0], str_buf);
                            copy_value_string(parser, arguments[1], suf_buf);
                            result = number_value(memcmp(str_buf + (str_len - suf_len), suf_buf, suf_len) == 0 ? 1.0 : 0.0);
                            free(str_buf);
                            free(suf_buf);
                        }
                    }
                }
            } else if (token_matches(parser, name, "સમાવે_છે") ||
                       token_matches(parser, name, "samave_chhe")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind == VALUE_DICT) {
                    if (arguments[1].kind != VALUE_STRING) {
                        result = number_value(0.0);
                    } else {
                        char *k = value_to_c_string(parser, arguments[1]);
                        int found = 0;
                        if (k != NULL) {
                            found = dict_get(arguments[0].dict, k, strlen(k)) != NULL;
                            free(k);
                        }
                        result = number_value(found ? 1.0 : 0.0);
                    }
                } else if (arguments[0].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_LIST_FOR_SAMAVE_CHHE);
                } else {
                    List *list = arguments[0].list;
                    size_t i;
                    int found = 0;
                    for (i = 0; i < list->count; i++) {
                        if (values_are_equal(parser, list->items[i], arguments[1])) {
                            found = 1;
                            break;
                        }
                    }
                    result = number_value(found ? 1.0 : 0.0);
                }
            } else if (token_matches(parser, name, "ગોળ") ||
                       token_matches(parser, name, "gol")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_NUMBER) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_NUMERIC_MATH_ARGUMENT);
                } else {
                    result = number_value(round(arguments[0].number));
                }
            } else if (token_matches(parser, name, "નીચે") ||
                       token_matches(parser, name, "niche")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_NUMBER) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_NUMERIC_MATH_ARGUMENT);
                } else {
                    result = number_value(floor(arguments[0].number));
                }
            } else if (token_matches(parser, name, "ઉપર") ||
                       token_matches(parser, name, "upar")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_NUMBER) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_NUMERIC_MATH_ARGUMENT);
                } else {
                    result = number_value(ceil(arguments[0].number));
                }
            } else if (token_matches(parser, name, "પુનરાવર્તન") ||
                       token_matches(parser, name, "punravartan")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_STRING_FOR_PUNRAVARTAN);
                } else if (arguments[1].kind != VALUE_NUMBER ||
                           arguments[1].number < 0.0 ||
                           arguments[1].number >= (double)(size_t)-1 ||
                           arguments[1].number != (double)(size_t)arguments[1].number) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_PUNRAVARTAN_INTEGER);
                } else {
                    size_t count = (size_t)arguments[1].number;
                    if (count == 0) {
                        char *empty_s = (char *)malloc(1);
                        if (empty_s == NULL) {
                            report_error(parser, name.line, name.column,
                                         MESSAGE_OUT_OF_MEMORY);
                        } else {
                            empty_s[0] = '\0';
                            if (store_owned_string(parser, name, empty_s)) {
                                result = number_value(0.0);
                                result.kind = VALUE_STRING;
                                result.string_length = 0;
                                result.owned_string = empty_s;
                            }
                        }
                    } else {
                        size_t str_len = decoded_string_length(parser, arguments[0]);
                        if (str_len > 0 && count > (size_t)-1 / str_len) {
                            report_error(parser, name.line, name.column,
                                         MESSAGE_OUT_OF_MEMORY);
                        } else {
                            size_t total_len = str_len * count;
                            char *temp = (char *)malloc(str_len + 1);
                            char *buffer = (char *)malloc(total_len + 1);
                            if (temp == NULL || buffer == NULL) {
                                free(temp);
                                free(buffer);
                                report_error(parser, name.line, name.column,
                                             MESSAGE_OUT_OF_MEMORY);
                            } else {
                                size_t i;
                                copy_value_string(parser, arguments[0], temp);
                                temp[str_len] = '\0';
                                for (i = 0; i < count; i++) {
                                    memcpy(buffer + i * str_len, temp, str_len);
                                }
                                buffer[total_len] = '\0';
                                free(temp);
                                if (store_owned_string(parser, name, buffer)) {
                                    result = number_value(0.0);
                                    result.kind = VALUE_STRING;
                                    result.string_length = total_len;
                                    result.owned_string = buffer;
                                }
                            }
                        }
                    }
                }
            } else if (token_matches(parser, name, "ટુકડો") ||
                       token_matches(parser, name, "tukdo")) {
                if (argument_count != 2 && argument_count != 3) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_LIST_FOR_TUKDO);
                } else if (arguments[1].kind != VALUE_NUMBER ||
                           arguments[1].number < 0.0 ||
                           arguments[1].number >= (double)(size_t)-1 ||
                           arguments[1].number != (double)(size_t)arguments[1].number ||
                           (argument_count == 3 &&
                            (arguments[2].kind != VALUE_NUMBER ||
                             arguments[2].number < 0.0 ||
                             arguments[2].number >= (double)(size_t)-1 ||
                             arguments[2].number != (double)(size_t)arguments[2].number))) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_TUKDO_INTEGER);
                } else {
                    List *new_list = create_list(parser, name);
                    if (new_list != NULL) {
                        size_t total_items = arguments[0].list->count;
                        size_t start_idx = (size_t)arguments[1].number;
                        int ok = 1;
                        if (start_idx < total_items) {
                            size_t end_idx;
                            size_t i;
                            if (argument_count == 2) {
                                end_idx = total_items;
                            } else {
                                size_t req_len = (size_t)arguments[2].number;
                                end_idx = (start_idx + req_len > total_items) ?
                                          total_items : start_idx + req_len;
                            }
                            for (i = start_idx; i < end_idx; i++) {
                                if (!append_list_item(parser, new_list,
                                                     arguments[0].list->items[i],
                                                     name)) {
                                    ok = 0;
                                    break;
                                }
                            }
                        }
                        if (ok) {
                            result = number_value(0.0);
                            result.kind = VALUE_LIST;
                            result.list = new_list;
                        }
                    }
                }
            } else if (token_matches(parser, name, "સ્થાન") ||
                       token_matches(parser, name, "sthan")) {
                if (argument_count != 2 && argument_count != 3) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_LIST_FOR_STHAN);
                } else if (argument_count == 3 &&
                           (arguments[2].kind != VALUE_NUMBER ||
                            arguments[2].number < 0.0 ||
                            arguments[2].number >= (double)(size_t)-1 ||
                            arguments[2].number != (double)(size_t)arguments[2].number)) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_STHAN_INTEGER);
                } else {
                    List *list = arguments[0].list;
                    size_t start = 0;
                    size_t i;
                    double index = -1.0;
                    if (argument_count == 3) {
                        start = (size_t)arguments[2].number;
                    }
                    for (i = start; i < list->count; i++) {
                        if (values_are_equal(parser, list->items[i], arguments[1])) {
                            index = (double)i;
                            break;
                        }
                    }
                    result = number_value(index);
                }
            } else if (token_matches(parser, name, "મૂકો") ||
                       token_matches(parser, name, "muko")) {
                if (argument_count != 3) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_LIST_FOR_MUKO);
                } else if (arguments[1].kind != VALUE_NUMBER ||
                           arguments[1].number < 0.0 ||
                           arguments[1].number >= (double)(size_t)-1 ||
                           arguments[1].number != (double)(size_t)arguments[1].number) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_MUKO_INTEGER);
                } else if ((size_t)arguments[1].number > arguments[0].list->count) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_MUKO_INDEX_OUT_OF_RANGE);
                } else {
                    if (insert_list_item(parser, arguments[0].list,
                                         (size_t)arguments[1].number,
                                         arguments[2], name)) {
                        result = arguments[0];
                    }
                }
            } else if (token_matches(parser, name, "ડાબે_ભરો") ||
                       token_matches(parser, name, "dabe_bharo") ||
                       token_matches(parser, name, "જમણે_ભરો") ||
                       token_matches(parser, name, "jamne_bharo")) {
                int is_left = (token_matches(parser, name, "ડાબે_ભરો") ||
                               token_matches(parser, name, "dabe_bharo"));
                if (argument_count != 2 && argument_count != 3) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_STRING_FOR_PADDING);
                } else if (arguments[1].kind != VALUE_NUMBER ||
                           arguments[1].number < 0.0 ||
                           arguments[1].number >= (double)(size_t)-1 ||
                           arguments[1].number != (double)(size_t)arguments[1].number) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_PADDING_WIDTH_INTEGER);
                } else if (argument_count == 3 && arguments[2].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_EXPECTED_PAD_STRING);
                } else {
                    Value *opt_pad = (argument_count == 3) ? &arguments[2] : NULL;
                    result = pad_string_value(parser, name, arguments[0],
                                              arguments[1], opt_pad, is_left);
                }
            } else if (token_matches(parser, name, "જેસન_વાંચો") || token_matches(parser, name, "json_vancho") ||
                       token_matches(parser, name, "json_parse")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_JSON_STRING);
                } else {
                    char *json_text = value_to_c_string(parser, arguments[0]);
                    if (json_text) {
                        const char *p = json_text;
                        int err = 0;
                        Value v = parse_json_value(parser, name, &p, &err);
                        skip_json_whitespace(&p);
                        if (err || *p != '\0') {
                            report_error(parser, name.line, name.column, MESSAGE_INVALID_JSON);
                        } else {
                            result = v;
                        }
                        free(json_text);
                    }
                }
            } else if (token_matches(parser, name, "જેસન_લખો") || token_matches(parser, name, "json_lakho") ||
                       token_matches(parser, name, "json_stringify")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    StringBuffer sb;
                    sb_init(&sb);
                    List *ancestors[256];
                    json_format_value(parser, arguments[0], &sb, ancestors, 0);
                    if (!sb.failed && sb.data) {
                        result = make_owned_string_value(parser, name, sb.data, sb.length);
                    }
                }
            } else if (token_matches(parser, name, "દલીલો") || token_matches(parser, name, "daleelo") ||
                       token_matches(parser, name, "દલીલ_યાદી") || token_matches(parser, name, "arg_yadi") ||
                       token_matches(parser, name, "process_args") || token_matches(parser, name, "આદેશ_દલીલો")) {
                if (argument_count != 0) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    List *list = create_list(parser, name);
                    for (int i = 0; i < g_script_argc; i++) {
                        char *arg_copy = copy_string(g_script_argv[i]);
                        if (arg_copy) {
                            Value item = make_owned_string_value(parser, name, arg_copy, strlen(arg_copy));
                            append_list_item(parser, list, item, name);
                        }
                    }
                    result.kind = VALUE_LIST;
                    result.list = list;
                }
            } else if (token_matches(parser, name, "દ્વિ_સંખ્યા") || token_matches(parser, name, "dvi_sankhya")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_NUMBER) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_RADIX_INTEGER);
                } else {
                    char *bin_str = int_to_bin_string((long long)arguments[0].number);
                    if (bin_str) {
                        result = make_owned_string_value(parser, name, bin_str, strlen(bin_str));
                    }
                }
            } else if (token_matches(parser, name, "દ્વિ_થી_સંખ્યા") || token_matches(parser, name, "dvi_thi_sankhya")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_RADIX_STRING);
                } else {
                    char *str = value_to_c_string(parser, arguments[0]);
                    if (str) {
                        long long val = (long long)strtoull(str, NULL, 2);
                        result = number_value((double)val);
                        free(str);
                    }
                }
            } else if (token_matches(parser, name, "હેક્સ_લખાણ") || token_matches(parser, name, "hex_lakhan")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_NUMBER) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_RADIX_INTEGER);
                } else {
                    char *hex_str = int_to_hex_string((long long)arguments[0].number);
                    if (hex_str) {
                        result = make_owned_string_value(parser, name, hex_str, strlen(hex_str));
                    }
                }
            } else if (token_matches(parser, name, "હેક્સ_થી_સંખ્યા") || token_matches(parser, name, "hex_thi_sankhya")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_RADIX_STRING);
                } else {
                    char *str = value_to_c_string(parser, arguments[0]);
                    if (str) {
                        long long val = (long long)strtoull(str, NULL, 16);
                        result = number_value((double)val);
                        free(str);
                    }
                }
            } else if (token_matches(parser, name, "ફોલ્ડર_છે") || token_matches(parser, name, "folder_chhe")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_STRING_FOR_FILE_PATH);
                } else {
                    char *path = value_to_c_string(parser, arguments[0]);
                    if (path) {
                        result = number_value(platform_folder_exists(path) ? 1.0 : 0.0);
                        free(path);
                    }
                }
            } else if (token_matches(parser, name, "ફોલ્ડર_બનાવો") || token_matches(parser, name, "folder_banao")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_STRING_FOR_FILE_PATH);
                } else {
                    char *path = value_to_c_string(parser, arguments[0]);
                    if (path) {
                        result = number_value(platform_folder_create(path) ? 1.0 : 0.0);
                        free(path);
                    }
                }
            } else if (token_matches(parser, name, "ફોલ્ડર_સૂચિ") || token_matches(parser, name, "folder_suchi")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_STRING_FOR_FILE_PATH);
                } else {
                    char *path = value_to_c_string(parser, arguments[0]);
                    if (path) {
                        List *list = platform_folder_list(parser, name, path);
                        if (list) {
                            result.kind = VALUE_LIST;
                            result.list = list;
                        }
                        free(path);
                    }
                }
            } else if (token_matches(parser, name, "કમાન્ડ_ચલાવો") || token_matches(parser, name, "command_chalao") ||
                       token_matches(parser, name, "સિસ્ટમ") || token_matches(parser, name, "system_kary")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_LENGTH_STRING);
                } else {
                    char *cmd = value_to_c_string(parser, arguments[0]);
                    if (cmd) {
                        int code = system(cmd);
                        result = number_value((double)code);
                        free(cmd);
                    }
                }
            } else if (token_matches(parser, name, "નકશો_યાદી") || token_matches(parser, name, "naksho_yadi")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_LIST_FOR_LOOP);
                } else {
                    Function *fn = resolve_callee_function(parser, arguments[1]);
                    if (!fn) {
                        report_error(parser, name.line, name.column, MESSAGE_EXPECTED_FUNCTION_FOR_MAP);
                    } else {
                        List *new_list = create_list(parser, name);
                        for (size_t i = 0; i < arguments[0].list->count; i++) {
                            Value arg = arguments[0].list->items[i];
                            Value mapped = call_function(parser, *fn, &arg);
                            append_list_item(parser, new_list, mapped, name);
                        }
                        result.kind = VALUE_LIST;
                        result.list = new_list;
                    }
                }
            } else if (token_matches(parser, name, "ગાળો_યાદી") || token_matches(parser, name, "gaalo_yadi")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_LIST_FOR_LOOP);
                } else {
                    Function *fn = resolve_callee_function(parser, arguments[1]);
                    if (!fn) {
                        report_error(parser, name.line, name.column, MESSAGE_EXPECTED_FUNCTION_FOR_FILTER);
                    } else {
                        List *new_list = create_list(parser, name);
                        for (size_t i = 0; i < arguments[0].list->count; i++) {
                            Value arg = arguments[0].list->items[i];
                            Value cond = call_function(parser, *fn, &arg);
                            if (value_is_truthy(cond)) {
                                append_list_item(parser, new_list, arg, name);
                            }
                        }
                        result.kind = VALUE_LIST;
                        result.list = new_list;
                    }
                }
            } else if (token_matches(parser, name, "સમેટો_યાદી") || token_matches(parser, name, "sameto_yadi")) {
                if (argument_count != 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_LIST_FOR_LOOP);
                } else {
                    Function *fn = resolve_callee_function(parser, arguments[1]);
                    if (!fn) {
                        report_error(parser, name.line, name.column, MESSAGE_EXPECTED_FUNCTION_FOR_REDUCE);
                    } else {
                        Value acc = arguments[2];
                        for (size_t i = 0; i < arguments[0].list->count; i++) {
                            Value args[2];
                            args[0] = acc;
                            args[1] = arguments[0].list->items[i];
                            acc = call_function(parser, *fn, args);
                        }
                        result = acc;
                    }
                }
            } else if (token_matches(parser, name, "શોધો_યાદી") || token_matches(parser, name, "shodho_yadi")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_LIST_FOR_LOOP);
                } else {
                    Function *fn = resolve_callee_function(parser, arguments[1]);
                    if (!fn) {
                        report_error(parser, name.line, name.column, MESSAGE_EXPECTED_FUNCTION_FOR_FIND);
                    } else {
                        result = null_value();
                        for (size_t i = 0; i < arguments[0].list->count; i++) {
                            Value arg = arguments[0].list->items[i];
                            Value cond = call_function(parser, *fn, &arg);
                            if (value_is_truthy(cond)) {
                                result = arg;
                                break;
                            }
                        }
                    }
                }
            } else if (token_matches(parser, name, "શોધો_સૂચક_યાદી") || token_matches(parser, name, "shodho_suchak_yadi")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_LIST_FOR_LOOP);
                } else {
                    Function *fn = resolve_callee_function(parser, arguments[1]);
                    if (!fn) {
                        report_error(parser, name.line, name.column, MESSAGE_EXPECTED_FUNCTION_FOR_FIND);
                    } else {
                        result = number_value(-1.0);
                        for (size_t i = 0; i < arguments[0].list->count; i++) {
                            Value arg = arguments[0].list->items[i];
                            Value cond = call_function(parser, *fn, &arg);
                            if (value_is_truthy(cond)) {
                                result = number_value((double)i);
                                break;
                            }
                        }
                    }
                }
            } else if (token_matches(parser, name, "ચપટી_યાદી") || token_matches(parser, name, "chapti_yadi")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_LIST_FOR_FLATTEN);
                } else {
                    List *flat = create_list(parser, name);
                    for (size_t i = 0; i < arguments[0].list->count; i++) {
                        Value item = arguments[0].list->items[i];
                        if (item.kind == VALUE_LIST) {
                            for (size_t j = 0; j < item.list->count; j++) {
                                append_list_item(parser, flat, item.list->items[j], name);
                            }
                        } else {
                            append_list_item(parser, flat, item, name);
                        }
                    }
                    result.kind = VALUE_LIST;
                    result.list = flat;
                }
            } else if (token_matches(parser, name, "ઝીપ_યાદી") || token_matches(parser, name, "zip_yadi")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST || arguments[1].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_LISTS_FOR_ZIP);
                } else {
                    size_t len1 = arguments[0].list->count;
                    size_t len2 = arguments[1].list->count;
                    size_t min_len = len1 < len2 ? len1 : len2;
                    List *zipped = create_list(parser, name);
                    for (size_t i = 0; i < min_len; i++) {
                        List *pair = create_list(parser, name);
                        append_list_item(parser, pair, arguments[0].list->items[i], name);
                        append_list_item(parser, pair, arguments[1].list->items[i], name);
                        Value pair_val = number_value(0.0);
                        pair_val.kind = VALUE_LIST;
                        pair_val.list = pair;
                        append_list_item(parser, zipped, pair_val, name);
                    }
                    result.kind = VALUE_LIST;
                    result.list = zipped;
                }
            } else if (token_matches(parser, name, "પેટર્ન_શોધો") || token_matches(parser, name, "pattern_shodho")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING || arguments[1].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_STRING_FOR_PATTERN);
                } else {
                    char *str = value_to_c_string(parser, arguments[0]);
                    char *pat = value_to_c_string(parser, arguments[1]);
                    if (str && pat) {
                        result = number_value(wildcard_match(pat, str) ? 1.0 : 0.0);
                    }
                    free(str);
                    free(pat);
                }
            } else if (token_matches(parser, name, "લખાણ_બદલો_દરેક") || token_matches(parser, name, "lakhan_badlo_darek")) {
                if (argument_count != 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING || arguments[1].kind != VALUE_STRING || arguments[2].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_STRING_FOR_BADLO);
                } else {
                    char *src = value_to_c_string(parser, arguments[0]);
                    char *tgt = value_to_c_string(parser, arguments[1]);
                    char *rep = value_to_c_string(parser, arguments[2]);
                    if (src && tgt && rep) {
                        char *replaced = string_replace_all(src, tgt, rep);
                        if (replaced) {
                            result = make_owned_string_value(parser, name, replaced, strlen(replaced));
                        }
                    }
                    free(src);
                    free(tgt);
                    free(rep);
                }
            } else if (token_matches(parser, name, "બેઝ૬૪_કોડ") || token_matches(parser, name, "base64_kod") ||
                       token_matches(parser, name, "base64_encode") || token_matches(parser, name, "બેઝ૬૪_એન્કોડ")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_BASE64_STRING);
                } else {
                    char *str = value_to_c_string(parser, arguments[0]);
                    if (str) {
                        size_t out_len = 0;
                        char *encoded = base64_encode_str((const unsigned char *)str, strlen(str), &out_len);
                        if (encoded) {
                            result = make_owned_string_value(parser, name, encoded, out_len);
                        }
                        free(str);
                    }
                }
            } else if (token_matches(parser, name, "બેઝ૬૪_ડીકોડ") || token_matches(parser, name, "base64_decode")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_BASE64_STRING);
                } else {
                    char *str = value_to_c_string(parser, arguments[0]);
                    if (str) {
                        size_t out_len = 0;
                        char *decoded = base64_decode_str(str, strlen(str), &out_len);
                        if (decoded) {
                            result = make_owned_string_value(parser, name, decoded, out_len);
                        } else {
                            report_error(parser, name.line, name.column, MESSAGE_INVALID_BASE64);
                        }
                        free(str);
                    }
                }
            } else if (token_matches(parser, name, "શીર્ષક_લખાણ") || token_matches(parser, name, "shirshak_lakhan")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_STRING_FOR_CASE);
                } else {
                    char *str = value_to_c_string(parser, arguments[0]);
                    if (str) {
                        char *tc = string_to_title_case(str, strlen(str));
                        if (tc) {
                            result = make_owned_string_value(parser, name, tc, strlen(tc));
                        }
                        free(str);
                    }
                }
            } else if (token_matches(parser, name, "પ્રથમ_મોટી") || token_matches(parser, name, "pratham_moti")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_STRING_FOR_CASE);
                } else {
                    char *str = value_to_c_string(parser, arguments[0]);
                    if (str) {
                        char *cf = string_capitalize_first(str, strlen(str));
                        if (cf) {
                            result = make_owned_string_value(parser, name, cf, strlen(cf));
                        }
                        free(str);
                    }
                }
            } else if (token_matches(parser, name, "સ્વરૂપ") || token_matches(parser, name, "swaroop")) {
                if (argument_count < 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_STRING_FOR_CASE);
                } else {
                    char *fmt = value_to_c_string(parser, arguments[0]);
                    if (fmt) {
                        size_t out_len = 0;
                        char *formatted = format_template(parser, fmt, strlen(fmt), arguments, argument_count, &out_len);
                        if (formatted) {
                            result = make_owned_string_value(parser, name, formatted, out_len);
                        }
                        free(fmt);
                    }
                }
            } else if (token_matches(parser, name, "લખાણ_અંતર") || token_matches(parser, name, "lakhan_antar")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING || arguments[1].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_STRING_FOR_DISTANCE);
                } else {
                    char *s1 = value_to_c_string(parser, arguments[0]);
                    char *s2 = value_to_c_string(parser, arguments[1]);
                    if (s1 && s2) {
                        size_t dist = calc_levenshtein(s1, strlen(s1), s2, strlen(s2));
                        result = number_value((double)dist);
                    }
                    free(s1);
                    free(s2);
                }
            } else if (token_matches(parser, name, "શા૨૫૬_હેશ") || token_matches(parser, name, "sha256_hash") ||
                       token_matches(parser, name, "hash_sha256") || token_matches(parser, name, "હેશ_૨૫૬")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_STRING) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_LENGTH_STRING);
                } else {
                    char *str = value_to_c_string(parser, arguments[0]);
                    if (str) {
                        char *hex = sha256_hash_string(str, strlen(str));
                        if (hex) {
                            result = make_owned_string_value(parser, name, hex, 64);
                        }
                        free(str);
                    }
                }
            } else if (token_matches(parser, name, "સાઇન") || token_matches(parser, name, "sine")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_NUMBER) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_NUMERIC_MATH_ARGUMENT);
                } else {
                    result = number_value(sin(arguments[0].number));
                }
            } else if (token_matches(parser, name, "કોસાઇન") || token_matches(parser, name, "cosine")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_NUMBER) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_NUMERIC_MATH_ARGUMENT);
                } else {
                    result = number_value(cos(arguments[0].number));
                }
            } else if (token_matches(parser, name, "ટેન્જન્ટ") || token_matches(parser, name, "tangent")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_NUMBER) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_NUMERIC_MATH_ARGUMENT);
                } else {
                    result = number_value(tan(arguments[0].number));
                }
            } else if (token_matches(parser, name, "આર્કસાઇન") || token_matches(parser, name, "arcsin")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_NUMBER) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_NUMERIC_MATH_ARGUMENT);
                } else {
                    result = number_value(asin(arguments[0].number));
                }
            } else if (token_matches(parser, name, "આર્કકોસ") || token_matches(parser, name, "arccos")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_NUMBER) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_NUMERIC_MATH_ARGUMENT);
                } else {
                    result = number_value(acos(arguments[0].number));
                }
            } else if (token_matches(parser, name, "આર્કટેન") || token_matches(parser, name, "arctan")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_NUMBER) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_NUMERIC_MATH_ARGUMENT);
                } else {
                    result = number_value(atan(arguments[0].number));
                }
            } else if (token_matches(parser, name, "ગુરુ_તમ") || token_matches(parser, name, "guru_tam")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_NUMBER || arguments[1].kind != VALUE_NUMBER) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_NUMERIC_MATH_ARGUMENT);
                } else {
                    long long x = llabs((long long)arguments[0].number);
                    long long y = llabs((long long)arguments[1].number);
                    while (y != 0) {
                        long long t = y;
                        y = x % y;
                        x = t;
                    }
                    result = number_value((double)x);
                }
            } else if (token_matches(parser, name, "લઘુ_તમ") || token_matches(parser, name, "laghu_tam")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_NUMBER || arguments[1].kind != VALUE_NUMBER) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_NUMERIC_MATH_ARGUMENT);
                } else {
                    long long x = llabs((long long)arguments[0].number);
                    long long y = llabs((long long)arguments[1].number);
                    if (x == 0 || y == 0) {
                        result = number_value(0.0);
                    } else {
                        long long a = x, b = y;
                        while (b != 0) {
                            long long t = b;
                            b = a % b;
                            a = t;
                        }
                        result = number_value((double)((x / a) * y));
                    }
                }
            } else if (token_matches(parser, name, "અંશ_થી_રેડિયન") || token_matches(parser, name, "ansha_thi_radian")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_NUMBER) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_NUMERIC_MATH_ARGUMENT);
                } else {
                    result = number_value(arguments[0].number * (GUJARATI_PI / 180.0));
                }
            } else if (token_matches(parser, name, "રેડિયન_થી_અંશ") || token_matches(parser, name, "radian_thi_ansha")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_NUMBER) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_NUMERIC_MATH_ARGUMENT);
                } else {
                    result = number_value(arguments[0].number * (180.0 / GUJARATI_PI));
                }
            } else if (token_matches(parser, name, "મેટ્રિક્સ_સરવાળો") || token_matches(parser, name, "matrix_sarvalo")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = matrix_add(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "મેટ્રિક્સ_ગુણાકાર") || token_matches(parser, name, "matrix_gunakar")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = matrix_multiply(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "ભાષા_આવૃત્તિ") || token_matches(parser, name, "bhasha_avrutti")) {
                if (argument_count != 0) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    char *ver = copy_string("6.0.0");
                    if (ver) {
                        result = make_owned_string_value(parser, name, ver, strlen(ver));
                    }
                }
            } else if (token_matches(parser, name, "પ્લેટફોર્મ_નામ") || token_matches(parser, name, "platform_nam")) {
                if (argument_count != 0) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
#if defined(_WIN32)
                    char *pname = copy_string("windows");
#elif defined(__APPLE__)
                    char *pname = copy_string("macos");
#else
                    char *pname = copy_string("linux");
#endif
                    if (pname) {
                        result = make_owned_string_value(parser, name, pname, strlen(pname));
                    }
                }
            } else if (token_matches(parser, name, "પર્યાવરણ") || token_matches(parser, name, "paryavaran") ||
                       token_matches(parser, name, "env_get") || token_matches(parser, name, "પર્યાવરણ_મેળવો")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    char *ename = value_to_c_string(parser, arguments[0]);
                    if (ename) {
                        char *eval = getenv(ename);
                        free(ename);
                        if (eval) {
                            char *copy = copy_string(eval);
                            if (copy) result = make_owned_string_value(parser, name, copy, strlen(copy));
                        } else {
                            result = null_value();
                        }
                    }
                }
            } else if (token_matches(parser, name, "પર્યાવરણ_લખો") || token_matches(parser, name, "paryavaran_lakho") ||
                       token_matches(parser, name, "env_set") || token_matches(parser, name, "પર્યાવરણ_ગોઠવો")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    char *ename = value_to_c_string(parser, arguments[0]);
                    char *eval = value_to_c_string(parser, arguments[1]);
                    if (ename && eval) {
#if defined(_WIN32)
                        _putenv_s(ename, eval);
#else
                        setenv(ename, eval, 1);
#endif
                        result = number_value(1.0);
                    }
                    if (ename) free(ename);
                    if (eval) free(eval);
                }
            } else if (token_matches(parser, name, "પાથ_જોડો") || token_matches(parser, name, "path_jodo")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    char *a = value_to_c_string(parser, arguments[0]);
                    char *b = value_to_c_string(parser, arguments[1]);
                    if (a && b) {
                        char *pjoin_res = path_join(a, strlen(a), b, strlen(b));
                        if (pjoin_res) result = make_owned_string_value(parser, name, pjoin_res, strlen(pjoin_res));
                    }
                    if (a) free(a);
                    if (b) free(b);
                }
            } else if (token_matches(parser, name, "પાથ_વિસ્તરણ") || token_matches(parser, name, "path_vistaran")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    char *p = value_to_c_string(parser, arguments[0]);
                    if (p) {
                        const char *ext = path_extension(p, strlen(p));
                        char *copy = copy_string(ext);
                        free(p);
                        if (copy) result = make_owned_string_value(parser, name, copy, strlen(copy));
                    }
                }
            } else if (token_matches(parser, name, "પાથ_મુખ્ય") || token_matches(parser, name, "path_mukhya")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    char *p = value_to_c_string(parser, arguments[0]);
                    if (p) {
                        const char *base = path_basename(p, strlen(p));
                        char *copy = copy_string(base);
                        free(p);
                        if (copy) result = make_owned_string_value(parser, name, copy, strlen(copy));
                    }
                }
            } else if (token_matches(parser, name, "પાથ_ફોલ્ડર") || token_matches(parser, name, "path_folder")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    char *p = value_to_c_string(parser, arguments[0]);
                    if (p) {
                        char *dir = path_dirname(p, strlen(p));
                        free(p);
                        if (dir) result = make_owned_string_value(parser, name, dir, strlen(dir));
                    }
                }
            } else if (token_matches(parser, name, "યુયુઆઈડી_બનાવો") || token_matches(parser, name, "uuid_banao") ||
                       token_matches(parser, name, "crypto_uuid") || token_matches(parser, name, "યાદચ્છિક_આઈડી")) {
                if (argument_count != 0) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    char *u = generate_uuid_v4();
                    if (u) result = make_owned_string_value(parser, name, u, strlen(u));
                }
            } else if (token_matches(parser, name, "યુઆરએલ_કોડ") || token_matches(parser, name, "url_kod")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    char *s = value_to_c_string(parser, arguments[0]);
                    if (s) {
                        char *enc = url_encode(s, strlen(s));
                        free(s);
                        if (enc) result = make_owned_string_value(parser, name, enc, strlen(enc));
                    }
                }
            } else if (token_matches(parser, name, "યુઆરએલ_ડીકોડ") || token_matches(parser, name, "url_decode")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    char *s = value_to_c_string(parser, arguments[0]);
                    if (s) {
                        char *dec = url_decode(s, strlen(s));
                        free(s);
                        if (dec) result = make_owned_string_value(parser, name, dec, strlen(dec));
                    }
                }
            } else if (token_matches(parser, name, "યાદી_સરવાળો") || token_matches(parser, name, "yadi_sarvalo")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_LIST_FOR_LOOP);
                } else {
                    List *l = arguments[0].list;
                    double sum = 0.0;
                    if (l) {
                        for (size_t i = 0; i < l->count; i++) {
                            if (l->items[i].kind == VALUE_NUMBER) sum += l->items[i].number;
                        }
                    }
                    result = number_value(sum);
                }
            } else if (token_matches(parser, name, "યાદી_સરેરાશ") || token_matches(parser, name, "yadi_sareras")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_LIST_FOR_LOOP);
                } else {
                    List *l = arguments[0].list;
                    double sum = 0.0;
                    size_t cnt = 0;
                    if (l) {
                        for (size_t i = 0; i < l->count; i++) {
                            if (l->items[i].kind == VALUE_NUMBER) {
                                sum += l->items[i].number;
                                cnt++;
                            }
                        }
                    }
                    result = number_value(cnt > 0 ? (sum / (double)cnt) : 0.0);
                }
            } else if (token_matches(parser, name, "યાદી_મધ્યસ્થ") || token_matches(parser, name, "yadi_madhyastha")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_LIST_FOR_LOOP);
                } else {
                    List *l = arguments[0].list;
                    if (!l || l->count == 0) {
                        result = number_value(0.0);
                    } else {
                        double *arr = (double *)malloc(l->count * sizeof(double));
                        if (arr) {
                            size_t cnt = 0;
                            for (size_t i = 0; i < l->count; i++) {
                                if (l->items[i].kind == VALUE_NUMBER) arr[cnt++] = l->items[i].number;
                            }
                            if (cnt == 0) {
                                result = number_value(0.0);
                            } else {
                                qsort(arr, cnt, sizeof(double), compare_doubles_asc);
                                if (cnt % 2 == 1) {
                                    result = number_value(arr[cnt / 2]);
                                } else {
                                    result = number_value((arr[cnt / 2 - 1] + arr[cnt / 2]) / 2.0);
                                }
                            }
                            free(arr);
                        }
                    }
                }
            } else if (token_matches(parser, name, "લેખન_પૂર્ણ_ડાબી") || token_matches(parser, name, "lakhan_purn_dabi")) {
                if (argument_count != 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    char *s = value_to_c_string(parser, arguments[0]);
                    char *p = value_to_c_string(parser, arguments[2]);
                    char pch = (p && p[0] != '\0') ? p[0] : ' ';
                    size_t out_len = 0;
                    if (s) {
                        char *lpad_res = pad_string(s, strlen(s), (size_t)arguments[1].number, pch, 1, &out_len);
                        if (lpad_res) result = make_owned_string_value(parser, name, lpad_res, out_len);
                        free(s);
                    }
                    if (p) free(p);
                }
            } else if (token_matches(parser, name, "લેખન_પૂર્ણ_જમણી") || token_matches(parser, name, "lakhan_purn_jamni")) {
                if (argument_count != 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    char *s = value_to_c_string(parser, arguments[0]);
                    char *p = value_to_c_string(parser, arguments[2]);
                    char pch = (p && p[0] != '\0') ? p[0] : ' ';
                    size_t out_len = 0;
                    if (s) {
                        char *rpad_res = pad_string(s, strlen(s), (size_t)arguments[1].number, pch, 0, &out_len);
                        if (rpad_res) result = make_owned_string_value(parser, name, rpad_res, out_len);
                        free(s);
                    }
                    if (p) free(p);
                }
            } else if (token_matches(parser, name, "બીટ_અને") || token_matches(parser, name, "bit_ane")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    int64_t a = (int64_t)arguments[0].number;
                    int64_t b = (int64_t)arguments[1].number;
                    result = number_value((double)(a & b));
                }
            } else if (token_matches(parser, name, "બીટ_અથવા") || token_matches(parser, name, "bit_athva")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    int64_t a = (int64_t)arguments[0].number;
                    int64_t b = (int64_t)arguments[1].number;
                    result = number_value((double)(a | b));
                }
            } else if (token_matches(parser, name, "બીટ_એક્સઓર") || token_matches(parser, name, "bit_xor")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    int64_t a = (int64_t)arguments[0].number;
                    int64_t b = (int64_t)arguments[1].number;
                    result = number_value((double)(a ^ b));
                }
            } else if (token_matches(parser, name, "બીટ_નહિ") || token_matches(parser, name, "bit_nahi")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    int64_t a = (int64_t)arguments[0].number;
                    result = number_value((double)(~a));
                }
            } else if (token_matches(parser, name, "બીટ_શિફ્ટ_ડાબી") || token_matches(parser, name, "bit_shifte_dabi")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    int64_t a = (int64_t)arguments[0].number;
                    int64_t b = (int64_t)arguments[1].number;
                    result = number_value((double)(a << b));
                }
            } else if (token_matches(parser, name, "બીટ_શિફ્ટ_જમણી") || token_matches(parser, name, "bit_shifte_jamni")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    int64_t a = (int64_t)arguments[0].number;
                    int64_t b = (int64_t)arguments[1].number;
                    result = number_value((double)(a >> b));
                }
            } else if (token_matches(parser, name, "યાદી_અનન્ય") || token_matches(parser, name, "yadi_ananya")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_LIST_FOR_LOOP);
                } else {
                    List *src_list = arguments[0].list;
                    List *dst_list = create_list(parser, name);
                    if (src_list && dst_list) {
                        for (size_t i = 0; i < src_list->count; i++) {
                            int exists = 0;
                            for (size_t j = 0; j < dst_list->count; j++) {
                                if (values_are_equal(parser, src_list->items[i], dst_list->items[j])) {
                                    exists = 1;
                                    break;
                                }
                            }
                            if (!exists) append_list_item(parser, dst_list, src_list->items[i], name);
                        }
                    }
                    result = number_value(0.0);
                    result.kind = VALUE_LIST;
                    result.list = dst_list;
                }
            } else if (token_matches(parser, name, "યાદી_મેળ") || token_matches(parser, name, "yadi_mel")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST || arguments[1].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_LIST_FOR_LOOP);
                } else {
                    List *l1 = arguments[0].list;
                    List *l2 = arguments[1].list;
                    List *dst = create_list(parser, name);
                    if (l1 && dst) {
                        for (size_t i = 0; i < l1->count; i++) {
                            int exists = 0;
                            for (size_t j = 0; j < dst->count; j++) {
                                if (values_are_equal(parser, l1->items[i], dst->items[j])) { exists = 1; break; }
                            }
                            if (!exists) append_list_item(parser, dst, l1->items[i], name);
                        }
                    }
                    if (l2 && dst) {
                        for (size_t i = 0; i < l2->count; i++) {
                            int exists = 0;
                            for (size_t j = 0; j < dst->count; j++) {
                                if (values_are_equal(parser, l2->items[i], dst->items[j])) { exists = 1; break; }
                            }
                            if (!exists) append_list_item(parser, dst, l2->items[i], name);
                        }
                    }
                    result = number_value(0.0);
                    result.kind = VALUE_LIST;
                    result.list = dst;
                }
            } else if (token_matches(parser, name, "યાદી_છેદ") || token_matches(parser, name, "yadi_chhed")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST || arguments[1].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_LIST_FOR_LOOP);
                } else {
                    List *l1 = arguments[0].list;
                    List *l2 = arguments[1].list;
                    List *dst = create_list(parser, name);
                    if (l1 && l2 && dst) {
                        for (size_t i = 0; i < l1->count; i++) {
                            int in_l2 = 0;
                            for (size_t j = 0; j < l2->count; j++) {
                                if (values_are_equal(parser, l1->items[i], l2->items[j])) { in_l2 = 1; break; }
                            }
                            if (in_l2) {
                                int in_dst = 0;
                                for (size_t k = 0; k < dst->count; k++) {
                                    if (values_are_equal(parser, l1->items[i], dst->items[k])) { in_dst = 1; break; }
                                }
                                if (!in_dst) append_list_item(parser, dst, l1->items[i], name);
                            }
                        }
                    }
                    result = number_value(0.0);
                    result.kind = VALUE_LIST;
                    result.list = dst;
                }
            } else if (token_matches(parser, name, "યાદી_તફાવત") || token_matches(parser, name, "yadi_tavat")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST || arguments[1].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_LIST_FOR_LOOP);
                } else {
                    List *l1 = arguments[0].list;
                    List *l2 = arguments[1].list;
                    List *dst = create_list(parser, name);
                    if (l1 && dst) {
                        for (size_t i = 0; i < l1->count; i++) {
                            int in_l2 = 0;
                            if (l2) {
                                for (size_t j = 0; j < l2->count; j++) {
                                    if (values_are_equal(parser, l1->items[i], l2->items[j])) { in_l2 = 1; break; }
                                }
                            }
                            if (!in_l2) {
                                int in_dst = 0;
                                for (size_t k = 0; k < dst->count; k++) {
                                    if (values_are_equal(parser, l1->items[i], dst->items[k])) { in_dst = 1; break; }
                                }
                                if (!in_dst) append_list_item(parser, dst, l1->items[i], name);
                            }
                        }
                    }
                    result = number_value(0.0);
                    result.kind = VALUE_LIST;
                    result.list = dst;
                }
            } else if (token_matches(parser, name, "અક્ષર_કોડ") || token_matches(parser, name, "akshar_kod")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    char *s = value_to_c_string(parser, arguments[0]);
                    if (s) {
                        size_t idx = (size_t)arguments[1].number;
                        size_t slen = strlen(s);
                        if (idx < slen) {
                            result = number_value((double)(unsigned char)s[idx]);
                        } else {
                            result = number_value(-1.0);
                        }
                        free(s);
                    }
                }
            } else if (token_matches(parser, name, "કોડ_થી_અક્ષર") || token_matches(parser, name, "kod_thi_akshar")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    char buf[2] = { (char)(int)arguments[0].number, '\0' };
                    char *copy = copy_string(buf);
                    if (copy) result = make_owned_string_value(parser, name, copy, 1);
                }
            } else if (token_matches(parser, name, "લૉગ_કુદરતી") || token_matches(parser, name, "log_kudrati")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = number_value(log(arguments[0].number));
                }
            } else if (token_matches(parser, name, "લૉગ_૧૦") || token_matches(parser, name, "log_10")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = number_value(log10(arguments[0].number));
                }
            } else if (token_matches(parser, name, "ઘાત_મૂળ") || token_matches(parser, name, "ghat_mul")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = number_value(pow(arguments[0].number, arguments[1].number));
                }
            } else if (token_matches(parser, name, "ઈ_ઘાત") || token_matches(parser, name, "e_ghat")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = number_value(exp(arguments[0].number));
                }
            } else if (token_matches(parser, name, "યાદી_ઊલટે_ક્રમ") || token_matches(parser, name, "yadi_ulte_kram")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_LIST_FOR_LOOP);
                } else {
                    List *src = arguments[0].list;
                    List *dst = create_list(parser, name);
                    if (src && dst) {
                        for (size_t i = src->count; i > 0; i--) {
                            append_list_item(parser, dst, src->items[i - 1], name);
                        }
                    }
                    result = number_value(0.0);
                    result.kind = VALUE_LIST;
                    result.list = dst;
                }
            } else if (token_matches(parser, name, "યાદી_ટુકડા") || token_matches(parser, name, "yadi_tukda")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_LIST_FOR_LOOP);
                } else {
                    List *src = arguments[0].list;
                    size_t chunk_size = (size_t)arguments[1].number;
                    if (chunk_size == 0) chunk_size = 1;
                    List *chunks = create_list(parser, name);
                    if (src && chunks) {
                        for (size_t i = 0; i < src->count; i += chunk_size) {
                            List *chunk = create_list(parser, name);
                            for (size_t j = i; j < i + chunk_size && j < src->count; j++) {
                                append_list_item(parser, chunk, src->items[j], name);
                            }
                            Value cv = number_value(0.0);
                            cv.kind = VALUE_LIST;
                            cv.list = chunk;
                            append_list_item(parser, chunks, cv, name);
                        }
                    }
                    result = number_value(0.0);
                    result.kind = VALUE_LIST;
                    result.list = chunks;
                }
            } else if (token_matches(parser, name, "યાદી_ખીચડી") || token_matches(parser, name, "yadi_khichdi")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_LIST_FOR_LOOP);
                } else {
                    List *src = arguments[0].list;
                    List *dst = create_list(parser, name);
                    if (src && dst) {
                        for (size_t i = 0; i < src->count; i++) {
                            append_list_item(parser, dst, src->items[i], name);
                        }
                        if (dst->count > 1) {
                            for (size_t i = dst->count - 1; i > 0; i--) {
                                size_t j = (size_t)rand() % (i + 1);
                                Value tmp = dst->items[i];
                                dst->items[i] = dst->items[j];
                                dst->items[j] = tmp;
                            }
                        }
                    }
                    result = number_value(0.0);
                    result.kind = VALUE_LIST;
                    result.list = dst;
                }
            } else if (token_matches(parser, name, "ચાવી_છે") || token_matches(parser, name, "chavi_chhe")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_DICT) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_DICT_FOR_OPERATION);
                } else {
                    char *k = value_to_c_string(parser, arguments[1]);
                    if (k) {
                        Value *found = dict_get(arguments[0].dict, k, strlen(k));
                        free(k);
                        result = number_value(found != NULL ? 1.0 : 0.0);
                    }
                }
            } else if (token_matches(parser, name, "કોશ_જોડો") || token_matches(parser, name, "kosh_jodo")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_DICT || arguments[1].kind != VALUE_DICT) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_DICT_FOR_OPERATION);
                } else {
                    Dict *d1 = arguments[0].dict;
                    Dict *d2 = arguments[1].dict;
                    Dict *dst = create_dict(parser, name);
                    if (d1 && dst) {
                        for (size_t i = 0; i < d1->count; i++) {
                            dict_set(parser, dst, d1->entries[i].key, d1->entries[i].key_length, d1->entries[i].value, name);
                        }
                    }
                    if (d2 && dst) {
                        for (size_t i = 0; i < d2->count; i++) {
                            dict_set(parser, dst, d2->entries[i].key, d2->entries[i].key_length, d2->entries[i].value, name);
                        }
                    }
                    result = number_value(0.0);
                    result.kind = VALUE_DICT;
                    result.dict = dst;
                }
            } else if (token_matches(parser, name, "માઇક્રો_સમય") || token_matches(parser, name, "micro_samay")) {
                if (argument_count != 0) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
#if defined(_WIN32)
                    FILETIME ft;
                    GetSystemTimeAsFileTime(&ft);
                    ULARGE_INTEGER uli;
                    uli.LowPart = ft.dwLowDateTime;
                    uli.HighPart = ft.dwHighDateTime;
                    double usec = (double)(uli.QuadPart - 116444736000000000ULL) / 10.0;
                    result = number_value(usec);
#else
                    struct timeval tv;
                    gettimeofday(&tv, NULL);
                    double usec = (double)tv.tv_sec * 1000000.0 + (double)tv.tv_usec;
                    result = number_value(usec);
#endif
                }
            } else if (token_matches(parser, name, "લેખન_આવૃત્તિ") || token_matches(parser, name, "lakhan_aavrutti")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    char *s = value_to_c_string(parser, arguments[0]);
                    if (s) {
                        size_t out_len = 0;
                        size_t count = arguments[1].number > 0 ? (size_t)arguments[1].number : 0;
                        char *rep = string_repeat(s, strlen(s), count, &out_len);
                        free(s);
                        if (rep) result = make_owned_string_value(parser, name, rep, out_len);
                    }
                }
            } else if (token_matches(parser, name, "લેખન_ગણતરી") || token_matches(parser, name, "lakhan_ganatari")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    char *s = value_to_c_string(parser, arguments[0]);
                    char *sub = value_to_c_string(parser, arguments[1]);
                    if (s && sub) {
                        size_t cnt = string_count_substring(s, strlen(s), sub, strlen(sub));
                        result = number_value((double)cnt);
                    }
                    if (s) free(s);
                    if (sub) free(sub);
                }
            } else if (token_matches(parser, name, "લેખન_ટુકડા_યાદી") || token_matches(parser, name, "lakhan_tukda_yadi")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    char *s = value_to_c_string(parser, arguments[0]);
                    char *delims = value_to_c_string(parser, arguments[1]);
                    List *dst = create_list(parser, name);
                    if (s && delims && dst) {
                        StringBuffer piece;
                        sb_init(&piece);
                        size_t slen = strlen(s);
                        for (size_t i = 0; i < slen; i++) {
                            char c = s[i];
                            if (strchr(delims, c) != NULL) {
                                Value pv = make_owned_string_value(parser, name, piece.data ? piece.data : copy_string(""), piece.length);
                                append_list_item(parser, dst, pv, name);
                                sb_init(&piece);
                            } else {
                                sb_append(&piece, &c, 1);
                            }
                        }
                        Value pv = make_owned_string_value(parser, name, piece.data ? piece.data : copy_string(""), piece.length);
                        append_list_item(parser, dst, pv, name);
                    }
                    if (s) free(s);
                    if (delims) free(delims);
                    result = number_value(0.0);
                    result.kind = VALUE_LIST;
                    result.list = dst;
                }
            } else if (token_matches(parser, name, "ફાઇલ_લાઇન_વાંચો") || token_matches(parser, name, "file_line_vancho")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    char *p = value_to_c_string(parser, arguments[0]);
                    if (p) {
                        result = read_file_lines(parser, name, p);
                        free(p);
                    }
                }
            } else if (token_matches(parser, name, "હેક્સ_થી_લેખન") || token_matches(parser, name, "hex_thi_lakhan")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    char *hex = value_to_c_string(parser, arguments[0]);
                    if (hex) {
                        size_t out_len = 0;
                        char *txt = hex_to_string(hex, strlen(hex), &out_len);
                        free(hex);
                        if (txt) {
                            result = make_owned_string_value(parser, name, txt, out_len);
                        } else {
                            result = null_value();
                        }
                    }
                }
            } else if (token_matches(parser, name, "સીએસવી_વાંચો") || token_matches(parser, name, "csv_vancho")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    char *csv = value_to_c_string(parser, arguments[0]);
                    if (csv) {
                        result = parse_csv_string(parser, name, csv, strlen(csv));
                        free(csv);
                    }
                }
            } else if (token_matches(parser, name, "સંખ્યા_છે") || token_matches(parser, name, "sankhya_chhe")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = number_value(arguments[0].kind == VALUE_NUMBER ? 1.0 : 0.0);
                }
            } else if (token_matches(parser, name, "લેખન_છે") || token_matches(parser, name, "lakhan_chhe")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = number_value(arguments[0].kind == VALUE_STRING ? 1.0 : 0.0);
                }
            } else if (token_matches(parser, name, "યાદી_છે") || token_matches(parser, name, "yadi_chhe")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = number_value(arguments[0].kind == VALUE_LIST ? 1.0 : 0.0);
                }
            } else if (token_matches(parser, name, "કોશ_છે") || token_matches(parser, name, "kosh_chhe")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = number_value(arguments[0].kind == VALUE_DICT ? 1.0 : 0.0);
                }
            } else if (token_matches(parser, name, "નકામો_છે") || token_matches(parser, name, "nakamo_chhe")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = number_value(arguments[0].kind == VALUE_NULL ? 1.0 : 0.0);
                }
            } else if (token_matches(parser, name, "સુવો") || token_matches(parser, name, "suvo") ||
                       token_matches(parser, name, "વિલંબ") || token_matches(parser, name, "vilamb")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_NUMBER) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_NUMERIC_MATH_ARGUMENT);
                } else {
                    double ms = arguments[0].number;
                    if (ms > 0.0) {
#if defined(_WIN32)
                        Sleep((DWORD)ms);
#else
                        usleep((useconds_t)(ms * 1000.0));
#endif
                    }
                    result = number_value(ms);
                }
            } else if (token_matches(parser, name, "નિકાલ") || token_matches(parser, name, "nikal")) {
                int code = 0;
                if (argument_count > 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    if (argument_count == 1 && arguments[0].kind == VALUE_NUMBER) {
                        code = (int)arguments[0].number;
                    }
                    exit(code);
                }
            } else if (token_matches(parser, name, "સ્થાનક_ફોલ્ડર") || token_matches(parser, name, "sthanak_folder")) {
                if (argument_count != 0) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    char cwd[4096];
#if defined(_WIN32)
                    if (_getcwd(cwd, sizeof(cwd)) != NULL) {
#else
                    if (getcwd(cwd, sizeof(cwd)) != NULL) {
#endif
                        char *copy = copy_string(cwd);
                        if (copy) result = make_owned_string_value(parser, name, copy, strlen(copy));
                    } else {
                        result = null_value();
                    }
                }
            } else if (token_matches(parser, name, "ફોલ્ડર_બદલો") || token_matches(parser, name, "folder_badlo")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    char *p = value_to_c_string(parser, arguments[0]);
                    if (p) {
#if defined(_WIN32)
                        int ok = (_chdir(p) == 0);
#else
                        int ok = (chdir(p) == 0);
#endif
                        free(p);
                        result = number_value(ok ? 1.0 : 0.0);
                    }
                }
            } else if (token_matches(parser, name, "સંગ્રહ_લખો") || token_matches(parser, name, "sangrah_lakho")) {
                if (argument_count < 2 || argument_count > 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    char *filepath = NULL;
                    char *key = NULL;
                    Value val_to_store;
                    if (argument_count == 2) {
                        filepath = copy_string(".sangrah.json");
                        key = value_to_c_string(parser, arguments[0]);
                        val_to_store = arguments[1];
                    } else {
                        filepath = value_to_c_string(parser, arguments[0]);
                        key = value_to_c_string(parser, arguments[1]);
                        val_to_store = arguments[2];
                    }
                    if (filepath && key) {
                        Dict *store_dict = NULL;
                        FILE *fp = fopen(filepath, "rb");
                        if (fp) {
                            fseek(fp, 0, SEEK_END);
                            long sz = ftell(fp);
                            fseek(fp, 0, SEEK_SET);
                            if (sz > 0) {
                                char *fcontent = (char *)malloc(sz + 1);
                                if (fcontent) {
                                    fread(fcontent, 1, sz, fp);
                                    fcontent[sz] = '\0';
                                    const char *p = fcontent;
                                    int err = 0;
                                    Value parsed_v = parse_json_value(parser, name, &p, &err);
                                    if (!err && parsed_v.kind == VALUE_DICT) {
                                        store_dict = parsed_v.dict;
                                    }
                                    free(fcontent);
                                }
                            }
                            fclose(fp);
                        }
                        if (!store_dict) {
                            store_dict = create_dict(parser, name);
                        }
                        dict_set(parser, store_dict, key, strlen(key), val_to_store, name);
                        StringBuffer sb;
                        sb_init(&sb);
                        List *ancestors[256];
                        Value root_val = number_value(0.0);
                        root_val.kind = VALUE_DICT;
                        root_val.dict = store_dict;
                        json_format_value(parser, root_val, &sb, ancestors, 0);
                        if (!sb.failed && sb.data) {
                            FILE *out_fp = fopen(filepath, "wb");
                            if (out_fp) {
                                fwrite(sb.data, 1, sb.length, out_fp);
                                fclose(out_fp);
                                result = number_value(1.0);
                            }
                            free(sb.data);
                        }
                    }
                    if (filepath) free(filepath);
                    if (key) free(key);
                }
            } else if (token_matches(parser, name, "સંગ્રહ_વાંચો") || token_matches(parser, name, "sangrah_vancho")) {
                if (argument_count < 1 || argument_count > 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    char *filepath = NULL;
                    char *key = NULL;
                    if (argument_count == 1) {
                        filepath = copy_string(".sangrah.json");
                        key = value_to_c_string(parser, arguments[0]);
                    } else {
                        filepath = value_to_c_string(parser, arguments[0]);
                        key = value_to_c_string(parser, arguments[1]);
                    }
                    if (filepath && key) {
                        FILE *fp = fopen(filepath, "rb");
                        if (fp) {
                            fseek(fp, 0, SEEK_END);
                            long sz = ftell(fp);
                            fseek(fp, 0, SEEK_SET);
                            if (sz > 0) {
                                char *fcontent = (char *)malloc(sz + 1);
                                if (fcontent) {
                                    fread(fcontent, 1, sz, fp);
                                    fcontent[sz] = '\0';
                                    const char *p = fcontent;
                                    int err = 0;
                                    Value parsed_v = parse_json_value(parser, name, &p, &err);
                                    if (!err && parsed_v.kind == VALUE_DICT) {
                                        Value *found = dict_get(parsed_v.dict, key, strlen(key));
                                        if (found) {
                                            result = *found;
                                        }
                                    }
                                    free(fcontent);
                                }
                            }
                            fclose(fp);
                        }
                    }
                    if (filepath) free(filepath);
                    if (key) free(key);
                }
            } else if (token_matches(parser, name, "ઈની_વાંચો") || token_matches(parser, name, "ini_vancho")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    char *input_str = value_to_c_string(parser, arguments[0]);
                    if (input_str) {
                        char *content = NULL;
                        FILE *fp = fopen(input_str, "rb");
                        if (fp) {
                            fseek(fp, 0, SEEK_END);
                            long sz = ftell(fp);
                            fseek(fp, 0, SEEK_SET);
                            if (sz >= 0) {
                                content = (char *)malloc(sz + 1);
                                if (content) {
                                    fread(content, 1, sz, fp);
                                    content[sz] = '\0';
                                }
                            }
                            fclose(fp);
                        }
                        if (content) {
                            result = ini_parse_string(parser, name, content, strlen(content));
                            free(content);
                        } else {
                            result = ini_parse_string(parser, name, input_str, strlen(input_str));
                        }
                        free(input_str);
                    }
                }
            } else if (token_matches(parser, name, "પર્યાવરણ_વિસ્તારણ") || token_matches(parser, name, "paryavaran_vistaran")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    char *tpl = value_to_c_string(parser, arguments[0]);
                    if (tpl) {
                        char *expanded = expand_env_string(tpl, strlen(tpl));
                        free(tpl);
                        if (expanded) {
                            result = make_owned_string_value(parser, name, expanded, strlen(expanded));
                        }
                    }
                }
            } else if (token_matches(parser, name, "એચટીટીપી_મેળવો") || token_matches(parser, name, "http_melvo")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    char *url = value_to_c_string(parser, arguments[0]);
                    if (url) {
                        char cmd[4096];
                        snprintf(cmd, sizeof(cmd), "curl.exe -s -L \"%s\"", url);
                        char *resp = run_curl_command(cmd);
                        free(url);
                        if (resp) {
                            result = make_owned_string_value(parser, name, resp, strlen(resp));
                        } else {
                            result = make_owned_string_value(parser, name, copy_string(""), 0);
                        }
                    }
                }
            } else if (token_matches(parser, name, "એચટીટીપી_મોકલો") || token_matches(parser, name, "http_moklo")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    char *url = value_to_c_string(parser, arguments[0]);
                    char *data = value_to_c_string(parser, arguments[1]);
                    if (url && data) {
                        char cmd[8192];
                        snprintf(cmd, sizeof(cmd), "curl.exe -s -L -X POST -H \"Content-Type: application/json\" -d \"%s\" \"%s\"", data, url);
                        char *resp = run_curl_command(cmd);
                        if (resp) {
                            result = make_owned_string_value(parser, name, resp, strlen(resp));
                        } else {
                            result = make_owned_string_value(parser, name, copy_string(""), 0);
                        }
                    }
                    if (url) free(url);
                    if (data) free(data);
                }
            } else if (token_matches(parser, name, "યુઆરએલ_પ્રશ્નો") || token_matches(parser, name, "url_prashno")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    char *url = value_to_c_string(parser, arguments[0]);
                    if (url) {
                        Dict *d = create_dict(parser, name);
                        const char *q = strchr(url, '?');
                        const char *p = q ? q + 1 : url;
                        while (*p) {
                            const char *amp = strchr(p, '&');
                            size_t pair_len = amp ? (size_t)(amp - p) : strlen(p);
                            const char *eq = (const char *)memchr(p, '=', pair_len);
                            if (eq) {
                                size_t klen = (size_t)(eq - p);
                                size_t vlen = pair_len - klen - 1;
                                char *raw_k = (char *)malloc(klen + 1);
                                char *raw_v = (char *)malloc(vlen + 1);
                                if (raw_k && raw_v) {
                                    memcpy(raw_k, p, klen); raw_k[klen] = '\0';
                                    memcpy(raw_v, eq + 1, vlen); raw_v[vlen] = '\0';
                                    char *dec_k = url_decode(raw_k, klen);
                                    char *dec_v = url_decode(raw_v, vlen);
                                    if (dec_k && dec_v) {
                                        Value val = make_owned_string_value(parser, name, dec_v, strlen(dec_v));
                                        dict_set(parser, d, dec_k, strlen(dec_k), val, name);
                                    }
                                    if (dec_k) free(dec_k);
                                }
                                free(raw_k); free(raw_v);
                            } else {
                                char *raw_k = (char *)malloc(pair_len + 1);
                                if (raw_k) {
                                    memcpy(raw_k, p, pair_len); raw_k[pair_len] = '\0';
                                    char *dec_k = url_decode(raw_k, pair_len);
                                    if (dec_k) {
                                        Value val = make_owned_string_value(parser, name, copy_string(""), 0);
                                        dict_set(parser, d, dec_k, strlen(dec_k), val, name);
                                        free(dec_k);
                                    }
                                    free(raw_k);
                                }
                            }
                            if (!amp) break;
                            p = amp + 1;
                        }
                        free(url);
                        result = number_value(0.0);
                        result.kind = VALUE_DICT;
                        result.dict = d;
                    }
                }
            } else if (token_matches(parser, name, "વેક્ટર_બિંદુ") || token_matches(parser, name, "vector_bindu")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST || arguments[1].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_LIST_FOR_LOOP);
                } else {
                    result = number_value(vector_dot_product(arguments[0].list, arguments[1].list));
                }
            } else if (token_matches(parser, name, "વેક્ટર_માન") || token_matches(parser, name, "vector_maan")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_LIST_FOR_LOOP);
                } else {
                    result = number_value(vector_norm(arguments[0].list));
                }
            } else if (token_matches(parser, name, "કોસાઇન_સમાનતા") || token_matches(parser, name, "cosine_samanata")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST || arguments[1].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_LIST_FOR_LOOP);
                } else {
                    result = number_value(vector_cosine_similarity(arguments[0].list, arguments[1].list));
                }
            } else if (token_matches(parser, name, "અંતર_યુક્લિડિયન") || token_matches(parser, name, "antar_euclidean")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST || arguments[1].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_LIST_FOR_LOOP);
                } else {
                    result = number_value(vector_euclidean_distance(arguments[0].list, arguments[1].list));
                }
            } else if (token_matches(parser, name, "એમએલ_રેખીય_સંબંધ") || token_matches(parser, name, "ml_rekhiya_sambandh")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST || arguments[1].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_LIST_FOR_LOOP);
                } else {
                    result = ml_linear_regression(parser, name, arguments[0].list, arguments[1].list);
                }
            } else if (token_matches(parser, name, "એમએલ_સિગ્મોઇડ") || token_matches(parser, name, "ml_sigmoid")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind == VALUE_NUMBER) {
                    double z = arguments[0].number;
                    result = number_value(1.0 / (1.0 + exp(-z)));
                } else if (arguments[0].kind == VALUE_LIST) {
                    List *dst = create_list(parser, name);
                    for (size_t i = 0; i < arguments[0].list->count; i++) {
                        if (arguments[0].list->items[i].kind == VALUE_NUMBER) {
                            double z = arguments[0].list->items[i].number;
                            append_list_item(parser, dst, number_value(1.0 / (1.0 + exp(-z))), name);
                        } else {
                            append_list_item(parser, dst, arguments[0].list->items[i], name);
                        }
                    }
                    result = number_value(0.0);
                    result.kind = VALUE_LIST;
                    result.list = dst;
                } else {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_NUMERIC_MATH_ARGUMENT);
                }
            } else if (token_matches(parser, name, "એમએલ_રેલુ") || token_matches(parser, name, "ml_relu")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind == VALUE_NUMBER) {
                    double z = arguments[0].number;
                    result = number_value(z > 0.0 ? z : 0.0);
                } else if (arguments[0].kind == VALUE_LIST) {
                    List *dst = create_list(parser, name);
                    for (size_t i = 0; i < arguments[0].list->count; i++) {
                        if (arguments[0].list->items[i].kind == VALUE_NUMBER) {
                            double z = arguments[0].list->items[i].number;
                            append_list_item(parser, dst, number_value(z > 0.0 ? z : 0.0), name);
                        } else {
                            append_list_item(parser, dst, arguments[0].list->items[i], name);
                        }
                    }
                    result = number_value(0.0);
                    result.kind = VALUE_LIST;
                    result.list = dst;
                } else {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_NUMERIC_MATH_ARGUMENT);
                }
            } else if (token_matches(parser, name, "એમએલ_સોફ્ટમેક્સ") || token_matches(parser, name, "ml_softmax")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_LIST_FOR_LOOP);
                } else {
                    List *src = arguments[0].list;
                    double max_val = -1e30;
                    for (size_t i = 0; i < src->count; i++) {
                        if (src->items[i].kind == VALUE_NUMBER && src->items[i].number > max_val) {
                            max_val = src->items[i].number;
                        }
                    }
                    double sum_exp = 0.0;
                    for (size_t i = 0; i < src->count; i++) {
                        if (src->items[i].kind == VALUE_NUMBER) {
                            sum_exp += exp(src->items[i].number - max_val);
                        }
                    }
                    List *dst = create_list(parser, name);
                    for (size_t i = 0; i < src->count; i++) {
                        if (src->items[i].kind == VALUE_NUMBER && sum_exp > 0.0) {
                            double p = exp(src->items[i].number - max_val) / sum_exp;
                            append_list_item(parser, dst, number_value(p), name);
                        } else {
                            append_list_item(parser, dst, number_value(0.0), name);
                        }
                    }
                    result = number_value(0.0);
                    result.kind = VALUE_LIST;
                    result.list = dst;
                }
            } else if (token_matches(parser, name, "એમએલ_એમએસઈ") || token_matches(parser, name, "ml_mse")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST || arguments[1].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_LIST_FOR_LOOP);
                } else {
                    List *a = arguments[0].list;
                    List *b = arguments[1].list;
                    size_t n = a->count < b->count ? a->count : b->count;
                    if (n == 0) {
                        result = number_value(0.0);
                    } else {
                        double sum = 0.0;
                        for (size_t i = 0; i < n; i++) {
                            if (a->items[i].kind == VALUE_NUMBER && b->items[i].kind == VALUE_NUMBER) {
                                double diff = a->items[i].number - b->items[i].number;
                                sum += diff * diff;
                            }
                        }
                        result = number_value(sum / (double)n);
                    }
                }
            } else if (token_matches(parser, name, "એમએલ_ન્યૂનતમ_મહત્તમ") || token_matches(parser, name, "ml_minmax_scaling")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_LIST_FOR_LOOP);
                } else {
                    List *src = arguments[0].list;
                    double min_v = 1e30, max_v = -1e30;
                    for (size_t i = 0; i < src->count; i++) {
                        if (src->items[i].kind == VALUE_NUMBER) {
                            if (src->items[i].number < min_v) min_v = src->items[i].number;
                            if (src->items[i].number > max_v) max_v = src->items[i].number;
                        }
                    }
                    List *dst = create_list(parser, name);
                    double range = max_v - min_v;
                    for (size_t i = 0; i < src->count; i++) {
                        if (src->items[i].kind == VALUE_NUMBER) {
                            double norm = (range != 0.0) ? ((src->items[i].number - min_v) / range) : 0.0;
                            append_list_item(parser, dst, number_value(norm), name);
                        } else {
                            append_list_item(parser, dst, number_value(0.0), name);
                        }
                    }
                    result = number_value(0.0);
                    result.kind = VALUE_LIST;
                    result.list = dst;
                }
            } else if (token_matches(parser, name, "એમએલ_કેમીન્સ") || token_matches(parser, name, "ml_kmeans")) {
                if (argument_count < 2 || argument_count > 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST || arguments[1].kind != VALUE_NUMBER) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_LIST_FOR_LOOP);
                } else {
                    size_t k = (size_t)arguments[1].number;
                    size_t max_iters = (argument_count == 3 && arguments[2].kind == VALUE_NUMBER) ? (size_t)arguments[2].number : 50;
                    result = ml_kmeans_clustering(parser, name, arguments[0].list, k, max_iters);
                }
            } else if (token_matches(parser, name, "શોધો_દ્વિમુખી") || token_matches(parser, name, "shodho_dvimukhi")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[0].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_LIST_FOR_LOOP);
                } else {
                    List *list = arguments[0].list;
                    Value target = arguments[1];
                    int low = 0;
                    int high = (int)list->count - 1;
                    int found_idx = -1;
                    while (low <= high) {
                        int mid = low + (high - low) / 2;
                        Value cur = list->items[mid];
                        if (target.kind == VALUE_NUMBER && cur.kind == VALUE_NUMBER) {
                            if (cur.number == target.number) {
                                found_idx = mid;
                                break;
                            } else if (cur.number < target.number) {
                                low = mid + 1;
                            } else {
                                high = mid - 1;
                            }
                        } else {
                            char *s_cur = value_to_c_string(parser, cur);
                            char *s_tgt = value_to_c_string(parser, target);
                            int cmp = (s_cur && s_tgt) ? strcmp(s_cur, s_tgt) : 0;
                            if (s_cur) free(s_cur);
                            if (s_tgt) free(s_tgt);
                            if (cmp == 0) {
                                found_idx = mid;
                                break;
                            } else if (cmp < 0) {
                                low = mid + 1;
                            } else {
                                high = mid - 1;
                            }
                        }
                    }
                    result = number_value((double)found_idx);
                }
            } else if (token_matches(parser, name, "શોધો_સરખું") || token_matches(parser, name, "shodho_sarshu")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (arguments[1].kind != VALUE_LIST) {
                    report_error(parser, name.line, name.column, MESSAGE_EXPECTED_LIST_FOR_LOOP);
                } else {
                    char *tgt = value_to_c_string(parser, arguments[0]);
                    List *list = arguments[1].list;
                    if (tgt && list->count > 0) {
                        size_t tgt_len = strlen(tgt);
                        double best_score = -1.0;
                        int best_idx = -1;
                        char *best_match = NULL;
                        for (size_t i = 0; i < list->count; i++) {
                            char *cand = value_to_c_string(parser, list->items[i]);
                            if (cand) {
                                size_t cand_len = strlen(cand);
                                size_t dist = calc_levenshtein(tgt, tgt_len, cand, cand_len);
                                size_t max_l = tgt_len > cand_len ? tgt_len : cand_len;
                                double score = max_l > 0 ? (1.0 - ((double)dist / (double)max_l)) : 1.0;
                                if (score > best_score) {
                                    best_score = score;
                                    best_idx = (int)i;
                                    if (best_match) free(best_match);
                                    best_match = cand;
                                } else {
                                    free(cand);
                                }
                            }
                        }
                        if (best_match) {
                            Dict *d = create_dict(parser, name);
                            Value m_val = make_owned_string_value(parser, name, best_match, strlen(best_match));
                            dict_set(parser, d, "match", 5, m_val, name);
                            dict_set(parser, d, "shodhayelu", 9, m_val, name);
                            dict_set(parser, d, "score", 5, number_value(best_score), name);
                            dict_set(parser, d, "index", 5, number_value((double)best_idx), name);
                            result = number_value(0.0);
                            result.kind = VALUE_DICT;
                            result.dict = d;
                        }
                        free(tgt);
                    } else {
                        if (tgt) free(tgt);
                        result = null_value();
                    }
                }
            } else if (token_matches(parser, name, "સંખ્યા_રૂપાંતર") || token_matches(parser, name, "sankhya_rupantar")) {
                if (argument_count < 1 || argument_count > 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    double def_val = (argument_count == 2 && arguments[1].kind == VALUE_NUMBER) ? arguments[1].number : 0.0;
                    if (arguments[0].kind == VALUE_NUMBER) {
                        result = arguments[0];
                    } else if (arguments[0].kind == VALUE_STRING) {
                        char *s = value_to_c_string(parser, arguments[0]);
                        if (s) {
                            char *endp = NULL;
                            double v = strtod(s, &endp);
                            if (endp && *endp == '\0') {
                                result = number_value(v);
                            } else {
                                result = number_value(def_val);
                            }
                            free(s);
                        } else {
                            result = number_value(def_val);
                        }
                    } else {
                        result = number_value(def_val);
                    }
                }
            } else if (token_matches(parser, name, "લખાણ_રૂપાંતર") || token_matches(parser, name, "lakhan_rupantar")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    StringBuffer sb;
                    sb_init(&sb);
                    List *ancestors[256];
                    format_value_to_sb(parser, arguments[0], &sb, ancestors, 0);
                    if (!sb.failed && sb.data) {
                        result = make_owned_string_value(parser, name, sb.data, sb.length);
                    } else {
                        result = make_owned_string_value(parser, name, copy_string(""), 0);
                    }
                }
            } else if (token_matches(parser, name, "વેબ_સર્વર") || token_matches(parser, name, "web_server")) {
                if (argument_count < 2 || argument_count > 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    Value max_r = (argument_count == 3) ? arguments[2] : null_value();
                    result = run_micro_web_server(parser, name, arguments[0], arguments[1], max_r);
                }
            } else if (token_matches(parser, name, "વેબ_સર્વર_બંધ") || token_matches(parser, name, "web_server_bandh")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = number_value(1);
                }
            } else if (token_matches(parser, name, "વેબ_ફાઇલ") || token_matches(parser, name, "web_static_file")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = web_static_file_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "url_બનાવો") || token_matches(parser, name, "url_banao")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = url_banao_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "ડેટાબેઝ_ખોલો") || token_matches(parser, name, "db_kholo")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = db_kholo_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "ડેટાબેઝ_ચલાવો") || token_matches(parser, name, "db_chalao")) {
                if (argument_count < 2 || argument_count > 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    Value pval = (argument_count == 3) ? arguments[2] : null_value();
                    result = db_chalao_helper(parser, name, arguments[0], arguments[1], pval, argument_count == 3);
                }
            } else if (token_matches(parser, name, "ડેટાબેઝ_શોધો") || token_matches(parser, name, "db_shodho")) {
                if (argument_count < 2 || argument_count > 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    Value pval = (argument_count == 3) ? arguments[2] : null_value();
                    result = db_shodho_helper(parser, name, arguments[0], arguments[1], pval, argument_count == 3);
                }
            } else if (token_matches(parser, name, "ડેટાબેઝ_ગણતરી") || token_matches(parser, name, "db_count")) {
                if (argument_count == 1) {
                    if (execute) result = db_table_count_helper(parser, name, arguments[0]);
                } else if (argument_count == 2) {
                    if (execute) result = db_count_helper(parser, name, arguments[0], arguments[1]);
                } else {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                }
            } else if (token_matches(parser, name, "ડેટાબેઝ_બંધ") || token_matches(parser, name, "db_bandh")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = db_bandh_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "સમય_પછી") || token_matches(parser, name, "samay_pachhi")) {
                if (argument_count < 2 || argument_count > 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    Value a = (argument_count == 3) ? arguments[2] : null_value();
                    result = samay_pachhi_helper(parser, name, arguments[0], arguments[1], a, argument_count == 3);
                }
            } else if (token_matches(parser, name, "સમય_અંતરે") || token_matches(parser, name, "samay_antare")) {
                if (argument_count < 3 || argument_count > 4) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    Value a = (argument_count == 4) ? arguments[3] : null_value();
                    result = samay_antare_helper(parser, name, arguments[0], arguments[1], arguments[2], a, argument_count == 4);
                }
            } else if (token_matches(parser, name, "અસિંક_ચલાવો") || token_matches(parser, name, "async_chalao")) {
                if (argument_count < 1 || argument_count > 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    Value a = (argument_count == 2) ? arguments[1] : null_value();
                    result = async_chalao_helper(parser, name, arguments[0], a, argument_count == 2);
                }
            } else if (token_matches(parser, name, "અસિંક_પરિણામ") || token_matches(parser, name, "async_parinam")) {
                if (argument_count < 1 || argument_count > 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    Value to = (argument_count == 2) ? arguments[1] : null_value();
                    result = async_parinam_helper(parser, name, arguments[0], to, argument_count == 2);
                }
            } else if (token_matches(parser, name, "થ્રેડ_આઈડી") || token_matches(parser, name, "thread_id")) {
                if (argument_count != 0) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = thread_id_helper();
                }
            } else if (token_matches(parser, name, "એનએલપી_ગુજરાતી_ટોકન") || token_matches(parser, name, "nlp_gujarati_token")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = nlp_gujarati_token_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "એનએલપી_માત્રા_કાઢો") || token_matches(parser, name, "nlp_matra_kadho")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = nlp_matra_kadho_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "એનએલપી_શબ્દ_આવૃત્તિ") || token_matches(parser, name, "nlp_shabda_aavrutti")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = nlp_shabda_aavrutti_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "એમએલ_ટીએફઆઈડીએફ") || token_matches(parser, name, "ml_tfidf")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = ml_tfidf_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "એમએલ_નાઈવ_બેયસ_તાલીમ") || token_matches(parser, name, "ml_naive_bayes_train")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = ml_naive_bayes_train_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "એમએલ_નાઈવ_બેયસ_અનુમાન") || token_matches(parser, name, "ml_naive_bayes_predict")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = ml_naive_bayes_predict_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "મેટ્રિક્સ_ટ્રાન્સપોઝ") || token_matches(parser, name, "matrix_transpose")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = matrix_transpose_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "મેટ્રિક્સ_નિશ્ચાયક") || token_matches(parser, name, "matrix_determinant")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = matrix_determinant_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "મેટ્રિક્સ_એકમ") || token_matches(parser, name, "matrix_identity")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = matrix_identity_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "ચાર્ટ_સ્તંભ") || token_matches(parser, name, "chart_terminal_bar")) {
                if (argument_count < 2 || argument_count > 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    Value maxw = (argument_count == 3) ? arguments[2] : null_value();
                    result = chart_terminal_bar_helper(parser, name, arguments[0], arguments[1], maxw, argument_count == 3);
                }
            } else if (token_matches(parser, name, "એફએફઆઈ_કૉલ") || token_matches(parser, name, "ffi_call")) {
                if (argument_count < 2 || argument_count > 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    Value a = (argument_count == 3) ? arguments[2] : null_value();
                    result = ffi_call_helper(parser, name, arguments[0], arguments[1], a, argument_count == 3);
                }
            } else if (token_matches(parser, name, "વેબસોકેટ_સર્વર") || token_matches(parser, name, "websocket_server")) {
                if (argument_count < 2 || argument_count > 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    Value mx = (argument_count == 3) ? arguments[2] : null_value();
                    result = websocket_server_helper(parser, name, arguments[0], arguments[1], mx);
                }
            } else if (token_matches(parser, name, "વેબસોકેટ_મોકલો") || token_matches(parser, name, "websocket_moklo")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = websocket_moklo_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "વેબસોકેટ_બંધ") || token_matches(parser, name, "websocket_bandh")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = websocket_bandh_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "વેબસોકેટ_ગ્રાહક") || token_matches(parser, name, "websocket_client")) {
                if (argument_count < 2 || argument_count > 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    Value mx = (argument_count == 3) ? arguments[2] : null_value();
                    result = websocket_client_helper(parser, name, arguments[0], arguments[1], mx);
                }
            } else if (token_matches(parser, name, "શા૧_હેશ") || token_matches(parser, name, "sha1_hash")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = sha1_hash_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "નમૂનો_રેન્ડર") || token_matches(parser, name, "render_template")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = render_template_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "જેડબલ્યુટી_બનાવો") || token_matches(parser, name, "jwt_banao")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = jwt_banao_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "જેડબલ્યુટી_તપાસ") || token_matches(parser, name, "jwt_tapas")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = jwt_tapas_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "એચટીએમએલ_સાફ") || token_matches(parser, name, "html_saf")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = html_saf_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "ડીએફ_ખોલો") || token_matches(parser, name, "df_kholo")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = df_kholo_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "ડીએફ_ગાળો") || token_matches(parser, name, "df_filter")) {
                if (argument_count != 4) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = df_filter_helper(parser, name, arguments[0], arguments[1], arguments[2], arguments[3]);
                }
            } else if (token_matches(parser, name, "ડીએફ_જૂથ") || token_matches(parser, name, "df_group_by")) {
                if (argument_count != 4) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = df_group_by_helper(parser, name, arguments[0], arguments[1], arguments[2], arguments[3]);
                }
            } else if (token_matches(parser, name, "ડીએફ_વર્ણન") || token_matches(parser, name, "df_describe")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = df_describe_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "ડીએફ_સીએસવી") || token_matches(parser, name, "df_to_csv")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = df_to_csv_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "એનએન_બનાવો") || token_matches(parser, name, "nn_create")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = nn_create_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "એનએન_આગળ") || token_matches(parser, name, "nn_forward")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = nn_forward_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "એનએન_તાલીમ") || token_matches(parser, name, "nn_train")) {
                if (argument_count < 3 || argument_count > 5) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    Value ep = (argument_count >= 4) ? arguments[3] : null_value();
                    Value lr = (argument_count >= 5) ? arguments[4] : null_value();
                    result = nn_train_helper(parser, name, arguments[0], arguments[1], arguments[2], ep, lr);
                }
            } else if (token_matches(parser, name, "ટેનએચ") || token_matches(parser, name, "math_tanh")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = math_tanh_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "લીકી_રેલુ") || token_matches(parser, name, "math_leaky_relu")) {
                if (argument_count < 1 || argument_count > 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    Value al = (argument_count == 2) ? arguments[1] : null_value();
                    result = math_leaky_relu_helper(parser, name, arguments[0], al, argument_count == 2);
                }
            } else if (token_matches(parser, name, "આંકડા_સહસંબંધ") || token_matches(parser, name, "stat_pearson")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = stat_pearson_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "આંકડા_ઝેડ_સ્કોર") || token_matches(parser, name, "stat_zscore")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = stat_zscore_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "ચાર્ટ_બિંદુ") || token_matches(parser, name, "chart_terminal_scatter")) {
                if (argument_count < 2 || argument_count > 4) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    Value w = (argument_count >= 3) ? arguments[2] : null_value();
                    Value h = (argument_count >= 4) ? arguments[3] : null_value();
                    result = chart_terminal_scatter_helper(parser, name, arguments[0], arguments[1], w, h);
                }
            } else if (token_matches(parser, name, "ચાર્ટ_બોક્સ") || token_matches(parser, name, "chart_terminal_box")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = chart_terminal_box_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "ચાર્ટ_આવૃત્તિ_સ્તંભ") || token_matches(parser, name, "chart_terminal_histogram")) {
                if (argument_count < 1 || argument_count > 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    Value b = (argument_count == 2) ? arguments[1] : null_value();
                    result = chart_terminal_histogram_helper(parser, name, arguments[0], b, argument_count == 2);
                }
            } else if (token_matches(parser, name, "ગણિત_ઉકેલો") || token_matches(parser, name, "math_eval")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = math_eval_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "વિન્ડો_બનાવો") || token_matches(parser, name, "gui_window")) {
                if (argument_count != 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = gui_window_helper(parser, name, arguments[0], arguments[1], arguments[2]);
                }
            } else if (token_matches(parser, name, "બટન_બનાવો") || token_matches(parser, name, "gui_button")) {
                if (argument_count < 6 || argument_count > 7) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value cb = (argument_count == 7) ? arguments[6] : null_value();
                    result = gui_button_helper(parser, name, arguments[0], arguments[1], arguments[2], arguments[3], arguments[4], arguments[5], cb);
                }
            } else if (token_matches(parser, name, "લખાણ_બનાવો") || token_matches(parser, name, "gui_text")) {
                if (argument_count != 4) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = gui_text_helper(parser, name, arguments[0], arguments[1], arguments[2], arguments[3]);
                }
            } else if (token_matches(parser, name, "કેનવાસ_દોરો") || token_matches(parser, name, "gui_canvas_draw")) {
                if (argument_count != 4) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = gui_canvas_draw_helper(parser, name, arguments[0], arguments[1], arguments[2], arguments[3]);
                }
                        } else if (token_matches(parser, name, "પેકેજ_માહિતી") || token_matches(parser, name, "pkg_info")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = pkg_info_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "પેકેજ_લોડ") || token_matches(parser, name, "pkg_load")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = pkg_load_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "વોસમ_કમ્પાઇલ") || token_matches(parser, name, "wasm_compile")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = wasm_compile_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "ડોમ_પસંદ") || token_matches(parser, name, "dom_select")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = dom_select_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "ડોમ_લખાણ") || token_matches(parser, name, "dom_set_html")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = dom_set_html_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "ડોમ_શૈલી") || token_matches(parser, name, "dom_set_style")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = dom_set_style_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "ડોમ_ઘટના") || token_matches(parser, name, "dom_on_event")) {
                if (argument_count != 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = dom_on_event_helper(parser, name, arguments[0], arguments[1], arguments[2]);
                }
            } else if (token_matches(parser, name, "પીજી_જોડો") || token_matches(parser, name, "pg_connect")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = pg_connect_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "પીજી_પ્રશ્ન") || token_matches(parser, name, "pg_query")) {
                if (argument_count < 2 || argument_count > 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value params = (argument_count == 3) ? arguments[2] : null_value();
                    result = pg_query_helper(parser, name, arguments[0], arguments[1], params);
                }
            } else if (token_matches(parser, name, "માયએસક્યુએલ_જોડો") || token_matches(parser, name, "mysql_connect")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = mysql_connect_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "માયએસક્યુએલ_પ્રશ્ન") || token_matches(parser, name, "mysql_query")) {
                if (argument_count < 2 || argument_count > 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value params = (argument_count == 3) ? arguments[2] : null_value();
                    result = mysql_query_helper(parser, name, arguments[0], arguments[1], params);
                }
            } else if (token_matches(parser, name, "વ્યવહાર_શરૂ") || token_matches(parser, name, "tx_begin")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = tx_begin_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "વ્યવહાર_સમાપ્ત") || token_matches(parser, name, "tx_commit")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = tx_commit_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "વ્યવહાર_રદ") || token_matches(parser, name, "tx_rollback")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = tx_rollback_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "ડીબી_પૂલ_બનાવો") || token_matches(parser, name, "db_pool_create")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = db_pool_create_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "ડીબી_પૂલ_મેળવો") || token_matches(parser, name, "db_pool_acquire")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = db_pool_acquire_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "એસક્યુએલ_તૈયાર") || token_matches(parser, name, "sql_prepare")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = sql_prepare_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "ચિત્ર_બનાવો") || token_matches(parser, name, "image_create")) {
                if (argument_count < 2 || argument_count > 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value fill = (argument_count == 3) ? arguments[2] : null_value();
                    result = image_create_helper(parser, name, arguments[0], arguments[1], fill);
                }
            } else if (token_matches(parser, name, "ચિત્ર_બીએમપી_લખો") || token_matches(parser, name, "image_write_bmp")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = image_write_bmp_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "ચિત્ર_બીએમપી_વાંચો") || token_matches(parser, name, "image_read_bmp")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = image_read_bmp_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "ચિત્ર_માપ") || token_matches(parser, name, "image_resize")) {
                if (argument_count != 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = image_resize_helper(parser, name, arguments[0], arguments[1], arguments[2]);
                }
            } else if (token_matches(parser, name, "ચિત્ર_ફિલ્ટર") || token_matches(parser, name, "image_filter")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = image_filter_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "ચિત્ર_ટર્મિનલ") || token_matches(parser, name, "image_terminal")) {
                if (argument_count < 1 || argument_count > 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value w = (argument_count >= 2) ? arguments[1] : number_value(32.0);
                    Value h = (argument_count == 3) ? arguments[2] : number_value(32.0);
                    result = image_terminal_helper(parser, name, arguments[0], w, h);
                }
            } else if (token_matches(parser, name, "અસંકેત_કાર્ય") || token_matches(parser, name, "async_task")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = async_task_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "પ્રતીક્ષા") || token_matches(parser, name, "async_await")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = async_await_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "અસંકેત_બધા") || token_matches(parser, name, "async_all")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = async_all_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "અસંકેત_સુવો") || token_matches(parser, name, "async_sleep")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = async_sleep_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "ઘટના_ઉત્સર્જક") || token_matches(parser, name, "event_emitter")) {
                if (argument_count != 0) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = event_emitter_helper(parser, name);
                }
            } else if (token_matches(parser, name, "ચકાસણી_સરખું") || token_matches(parser, name, "assert_eq")) {
                if (argument_count < 2 || argument_count > 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value msg = (argument_count == 3) ? arguments[2] : null_value();
                    result = assert_eq_helper(parser, name, arguments[0], arguments[1], msg);
                }
            } else if (token_matches(parser, name, "ચકાસણી_સાચું") || token_matches(parser, name, "assert_true") || token_matches(parser, name, "assert")) {
                if (argument_count < 1 || argument_count > 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value msg = (argument_count == 2) ? arguments[1] : null_value();
                    result = assert_true_helper(parser, name, arguments[0], msg);
                    if (token_matches(parser, name, "assert") && result.number == 0.0) {
                        report_error(parser, name.line, name.column, MESSAGE_CONDITION_TYPE);
                    }
                }
            } else if (token_matches(parser, name, "ચકાસણી_ભૂલ") || token_matches(parser, name, "assert_throws")) {
                if (argument_count < 1 || argument_count > 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value msg = (argument_count == 2) ? arguments[1] : null_value();
                    result = assert_throws_helper(parser, name, arguments[0], msg);
                }
            } else if (token_matches(parser, name, "બેન્ચ_દોડો") || token_matches(parser, name, "bench_run")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = bench_run_helper(parser, name, arguments[0], arguments[1]);
                }

            } else if (token_matches(parser, name, "ઘટના_ચક્ર") || token_matches(parser, name, "gui_event_loop")) {
                if (argument_count < 1 || argument_count > 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value ticks = (argument_count == 2) ? arguments[1] : number_value(1.0);
                    result = gui_event_loop_helper(parser, name, arguments[0], ticks);
                }
            } else if (token_matches(parser, name, "રેજેક્સ_સરખાવો") || token_matches(parser, name, "regex_match")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = regex_match_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "રેજેક્સ_શોધો") || token_matches(parser, name, "regex_find")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = regex_find_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "રેજેક્સ_બદલો") || token_matches(parser, name, "regex_replace")) {
                if (argument_count != 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = regex_replace_helper(parser, name, arguments[0], arguments[1], arguments[2]);
                }
            } else if (token_matches(parser, name, "રેજેક્સ_વિભાજન") || token_matches(parser, name, "regex_split")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = regex_split_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "રેજેક્સ_બધા") || token_matches(parser, name, "regex_all")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = regex_all_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "અવાજ_બીપ") || token_matches(parser, name, "sound_beep")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = sound_beep_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "સુર_વગાડો") || token_matches(parser, name, "sound_melody")) {
                if (argument_count < 1 || argument_count > 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value tempo = (argument_count == 2) ? arguments[1] : number_value(150.0);
                    result = sound_melody_helper(parser, name, arguments[0], tempo);
                }
            } else if (token_matches(parser, name, "ઓડિયો_બનાવો") || token_matches(parser, name, "wav_create")) {
                if (argument_count != 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = wav_create_helper(parser, name, arguments[0], arguments[1], arguments[2]);
                }
            } else if (token_matches(parser, name, "ઓડિયો_વાંચો") || token_matches(parser, name, "wav_read")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = wav_read_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "ઓડિયો_ચલાવો") || token_matches(parser, name, "sound_play_file")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = sound_play_file_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "એઈએસ_ગુપ્ત") || token_matches(parser, name, "aes_encrypt")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = aes_encrypt_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "એઈએસ_પ્રગટ") || token_matches(parser, name, "aes_decrypt")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = aes_decrypt_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "ટીઓટીપી_બનાવો") || token_matches(parser, name, "totp_generate")) {
                if (argument_count < 1 || argument_count > 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value tm = (argument_count == 2) ? arguments[1] : null_value();
                    result = totp_generate_helper(parser, name, arguments[0], tm);
                }
            } else if (token_matches(parser, name, "ટીઓટીપી_ચકાસો") || token_matches(parser, name, "totp_verify")) {
                if (argument_count < 2 || argument_count > 4) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value win = (argument_count >= 3) ? arguments[2] : number_value(1.0);
                    Value tm = (argument_count == 4) ? arguments[3] : null_value();
                    result = totp_verify_helper(parser, name, arguments[0], arguments[1], win, tm);
                }
            } else if (token_matches(parser, name, "એચમેક_શા૨૫૬") || token_matches(parser, name, "hmac_sha256") ||
                       token_matches(parser, name, "એચમેક")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = hmac_sha256_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "દબાવો_ડેટા") || token_matches(parser, name, "zip_compress")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = zip_compress_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "ખોલો_ડેટા") || token_matches(parser, name, "zip_decompress")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = zip_decompress_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "ઝિપ_ફાઇલ_બનાવો") || token_matches(parser, name, "zip_create")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = zip_create_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "ઝિપ_ફાઇલ_ખોલો") || token_matches(parser, name, "zip_extract")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = zip_extract_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "ઝિપ_ફાઇલ_સૂચિ") || token_matches(parser, name, "zip_list")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = zip_list_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "ડિબગ_તપાસ") || token_matches(parser, name, "debug_trace")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = debug_trace_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "રોકાણ_બિંદુ") || token_matches(parser, name, "debug_breakpoint")) {
                if (argument_count > 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value msg = (argument_count == 1) ? arguments[0] : null_value();
                    result = debug_breakpoint_helper(parser, name, msg);
                }
            } else if (token_matches(parser, name, "મેમરી_માહિતી") || token_matches(parser, name, "memory_info")) {
                if (argument_count != 0) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = memory_info_helper(parser, name);
                }
            } else if (token_matches(parser, name, "નેટ_મેળવો") || token_matches(parser, name, "http_get")) {
                if (argument_count < 1 || argument_count > 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value hdrs = (argument_count == 2) ? arguments[1] : null_value();
                    result = http_get_helper(parser, name, arguments[0], hdrs);
                }
            } else if (token_matches(parser, name, "નેટ_મોકલો") || token_matches(parser, name, "http_post")) {
                if (argument_count < 2 || argument_count > 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value hdrs = (argument_count == 3) ? arguments[2] : null_value();
                    result = http_post_helper(parser, name, arguments[0], arguments[1], hdrs);
                }
            } else if (token_matches(parser, name, "સર્વર_બનાવો") || token_matches(parser, name, "server_create")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = server_create_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "સર્વર_સાંભળો") || token_matches(parser, name, "server_listen")) {
                if (argument_count > 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value srv = (argument_count >= 1) ? arguments[0] : null_value();
                    Value max_reqs = (argument_count == 2) ? arguments[1] : null_value();
                    result = server_listen_helper(parser, name, srv, max_reqs);
                }
            } else if (token_matches(parser, name, "સર્વર_બંધ") || token_matches(parser, name, "server_close")) {
                if (argument_count > 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value srv = (argument_count == 1) ? arguments[0] : null_value();
                    result = server_close_helper(parser, name, srv);
                }
            } else if (token_matches(parser, name, "બફર_બનાવો") || token_matches(parser, name, "buffer_create")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = buffer_create_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "બફર_વાંચો") || token_matches(parser, name, "buffer_read_u8")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = buffer_read_u8_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "બફર_લખો") || token_matches(parser, name, "buffer_write_bytes")) {
                if (argument_count != 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = buffer_write_bytes_helper(parser, name, arguments[0], arguments[1], arguments[2]);
                }
            } else if (token_matches(parser, name, "હેશ_એમડી૫") || token_matches(parser, name, "hash_md5")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = hash_md5_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "તાંતણો_શરૂ") || token_matches(parser, name, "thread_spawn")) {
                if (argument_count < 1 || argument_count > 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value arg = (argument_count == 2) ? arguments[1] : null_value();
                    result = thread_spawn_helper(parser, name, arguments[0], arg);
                }
            } else if (token_matches(parser, name, "તાંતણો_જોડો") || token_matches(parser, name, "thread_join")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = thread_join_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "મ્યુટેક્સ_બનાવો") || token_matches(parser, name, "mutex_create")) {
                if (argument_count != 0) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = mutex_create_helper(parser, name);
                }
            } else if (token_matches(parser, name, "મ્યુટેક્સ_તાળું") || token_matches(parser, name, "mutex_lock")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = mutex_lock_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "મ્યુટેક્સ_ખોલો") || token_matches(parser, name, "mutex_unlock")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = mutex_unlock_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "તાંતણા_પૂલ") || token_matches(parser, name, "thread_pool")) {
                if (argument_count > 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value cnt = (argument_count == 1) ? arguments[0] : null_value();
                    result = thread_pool_helper(parser, name, cnt);
                }
            } else if (token_matches(parser, name, "પ્રક્રિયા_ચલાવો") || token_matches(parser, name, "process_run")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = process_run_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "સિગ્નલ_પકડો") || token_matches(parser, name, "signal_trap")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = signal_trap_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "બંડલ_માહિતી") || token_matches(parser, name, "bundle_info")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = bundle_info_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "આઈપીસી_પાઇપ_બનાવો") || token_matches(parser, name, "ipc_pipe_create")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = ipc_pipe_create_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "આઈપીસી_પાઇપ_જોડો") || token_matches(parser, name, "ipc_pipe_connect")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = ipc_pipe_connect_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "આઈપીસી_પાઇપ_લખો") || token_matches(parser, name, "ipc_pipe_write")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = ipc_pipe_write_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "આઈપીસી_પાઇપ_વાંચો") || token_matches(parser, name, "ipc_pipe_read")) {
                if (argument_count < 1 || argument_count > 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value mb = (argument_count == 2) ? arguments[1] : null_value();
                    result = ipc_pipe_read_helper(parser, name, arguments[0], mb);
                }
            } else if (token_matches(parser, name, "આઈપીસી_પાઇપ_બંધ") || token_matches(parser, name, "ipc_pipe_close")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = ipc_pipe_close_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "રાઉટર_બનાવો") || token_matches(parser, name, "router_create")) {
                if (argument_count != 0) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = router_create_helper(parser, name);
                }
            } else if (token_matches(parser, name, "રાઉટર_મેળવો") || token_matches(parser, name, "router_get")) {
                if (argument_count != 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = router_get_helper(parser, name, arguments[0], arguments[1], arguments[2]);
                }
            } else if (token_matches(parser, name, "રાઉટર_મોકલો") || token_matches(parser, name, "router_post")) {
                if (argument_count != 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = router_post_helper(parser, name, arguments[0], arguments[1], arguments[2]);
                }
            } else if (token_matches(parser, name, "રાઉટર_વાપરો") || token_matches(parser, name, "router_use")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = router_use_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "રાઉટર_મેળ") || token_matches(parser, name, "router_match")) {
                if (argument_count != 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = router_match_helper(parser, name, arguments[0], arguments[1], arguments[2]);
                }
            } else if (token_matches(parser, name, "પ્રોફાઇલ_શરૂ") || token_matches(parser, name, "profile_cpu_start")) {
                if (argument_count != 0) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = profile_cpu_start_helper(parser, name);
                }
            } else if (token_matches(parser, name, "પ્રોફાઇલ_બંધ") || token_matches(parser, name, "profile_cpu_stop")) {
                if (argument_count != 0) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = profile_cpu_stop_helper(parser, name);
                }
            } else if (token_matches(parser, name, "સીપીયુ_કોર") || token_matches(parser, name, "sys_cpu_cores")) {
                if (argument_count != 0) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = sys_cpu_cores_helper(parser, name);
                }
            } else if (token_matches(parser, name, "સિસ્ટમ_મેમરી") || token_matches(parser, name, "sys_memory_usage")) {
                if (argument_count != 0) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = sys_memory_usage_helper(parser, name);
                }
            } else if (token_matches(parser, name, "ડિસ્ક_જગ્યા") || token_matches(parser, name, "sys_disk_space")) {
                if (argument_count > 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value p = (argument_count == 1) ? arguments[0] : null_value();
                    result = sys_disk_space_helper(parser, name, p);
                }
            } else if (token_matches(parser, name, "યુટીએફ૮_સામાન્ય") || token_matches(parser, name, "utf8_normalize")) {
                if (argument_count < 1 || argument_count > 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value f = (argument_count == 2) ? arguments[1] : null_value();
                    result = utf8_normalize_helper(parser, name, arguments[0], f);
                }
            } else if (token_matches(parser, name, "હેક્સ_એન્કોડ") || token_matches(parser, name, "hex_encode")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = hex_encode_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "હેક્સ_ડીકોડ") || token_matches(parser, name, "hex_decode")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = hex_decode_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "પ્યુનીકોડ_એન્કોડ") || token_matches(parser, name, "punycode_encode")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = punycode_encode_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "પ્યુનીકોડ_ડીકોડ") || token_matches(parser, name, "punycode_decode")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = punycode_decode_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "ફાઇલ_નિરીક્ષણ") || token_matches(parser, name, "fs_watch")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = fs_watch_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "ફાઇલ_નિરીક્ષણ_બંધ") || token_matches(parser, name, "fs_unwatch")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = fs_unwatch_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "ફાઇલ_ટચ") || token_matches(parser, name, "fs_touch")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = fs_touch_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "કામચલાઉ_ફાઇલ") || token_matches(parser, name, "fs_temp_file")) {
                if (argument_count > 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value pre = (argument_count == 1) ? arguments[0] : null_value();
                    result = fs_temp_file_helper(parser, name, pre);
                }
            } else if (token_matches(parser, name, "મેટ્રિક્સ_ગુણાકાર") || token_matches(parser, name, "matrix_dot")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = matrix_dot_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "મેટ્રિક્સ_ઉલટાવવું") || token_matches(parser, name, "matrix_inv")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = matrix_inv_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "મેટ્રિક્સ_નિશ્ચાયક") || token_matches(parser, name, "matrix_det")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = matrix_det_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "મેટ્રિક્સ_આઇગન") || token_matches(parser, name, "matrix_eigen")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = matrix_eigen_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "મેટ્રિક્સ_એસવીડી") || token_matches(parser, name, "matrix_svd")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = matrix_svd_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "આંકડા_મધ્યસ્થ") || token_matches(parser, name, "stat_median")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = stat_median_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "આંકડા_પ્રમાણિત_વિચલન") || token_matches(parser, name, "stat_stdev")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = stat_stdev_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "આંકડા_ચતુર્થક") || token_matches(parser, name, "stat_quartiles")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = stat_quartiles_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "સામાન્ય_વિતરણ") || token_matches(parser, name, "stat_normal_cdf")) {
                if (argument_count != 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = stat_normal_cdf_helper(parser, name, arguments[0], arguments[1], arguments[2]);
                }
            } else if (token_matches(parser, name, "સહસંબંધ") || token_matches(parser, name, "stat_correlation")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = stat_correlation_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "આરપીસી_સર્વર_બનાવો") || token_matches(parser, name, "rpc_server_create")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = rpc_server_create_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "આરપીસી_સર્વર_સાંભળો") || token_matches(parser, name, "rpc_server_listen")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = rpc_server_listen_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "આરપીસી_ક્લાયન્ટ_જોડો") || token_matches(parser, name, "rpc_client_connect")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = rpc_client_connect_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "આરપીસી_બોલાવો") || token_matches(parser, name, "rpc_call")) {
                if (argument_count != 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = rpc_call_helper(parser, name, arguments[0], arguments[1], arguments[2]);
                }
            } else if (token_matches(parser, name, "આરપીસી_ક્લાયન્ટ_બંધ") || token_matches(parser, name, "rpc_client_close")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = rpc_client_close_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "કેશ_બનાવો") || token_matches(parser, name, "cache_create")) {
                if (argument_count > 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value ttl = (argument_count == 1) ? arguments[0] : null_value();
                    result = cache_create_helper(parser, name, ttl);
                }
            } else if (token_matches(parser, name, "કેશ_ગોઠવો") || token_matches(parser, name, "cache_set")) {
                if (argument_count < 3 || argument_count > 4) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value ttl = (argument_count == 4) ? arguments[3] : null_value();
                    result = cache_set_helper(parser, name, arguments[0], arguments[1], arguments[2], ttl);
                }
            } else if (token_matches(parser, name, "કેશ_મેળવો") || token_matches(parser, name, "cache_get")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = cache_get_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "કેશ_કાઢી_નાખો") || token_matches(parser, name, "cache_del")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = cache_del_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "કેશ_આંકડા") || token_matches(parser, name, "cache_stats")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = cache_stats_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "કેમીન્સ_ટ્રેન") || token_matches(parser, name, "kmeans_fit")) {
                if (argument_count < 2 || argument_count > 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = kmeans_fit_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "કેમીન્સ_અનુમાન") || token_matches(parser, name, "kmeans_predict")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = kmeans_predict_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "નિર્ણય_વૃક્ષ_ટ્રેન") || token_matches(parser, name, "dtree_fit")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = dtree_fit_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "નિર્ણય_વૃક્ષ_અનુમાન") || token_matches(parser, name, "dtree_predict")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = dtree_predict_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "ચોકસાઈ_સ્કોર") || token_matches(parser, name, "ml_accuracy_score")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = ml_accuracy_score_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "ક્રોન_બનાવો") || token_matches(parser, name, "cron_create")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = cron_create_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "ક્રોન_શરૂ") || token_matches(parser, name, "cron_start")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = cron_start_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "ક્રોન_બંધ") || token_matches(parser, name, "cron_stop")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = cron_stop_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "આગામી_રન") || token_matches(parser, name, "cron_next_run")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = cron_next_run_helper(parser, name, arguments[0]);
                }
            /* === GujaratiLang v1.9.0 Security Dispatchers === */
            } else if (token_matches(parser, name, "સુરક્ષા_કમાન્ડ_શુદ્ધ") || token_matches(parser, name, "sec_sanitize_shell")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = sec_sanitize_shell_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "સુરક્ષા_બાઇનરી_ચકાસો") || token_matches(parser, name, "sec_validate_binary")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = sec_validate_binary_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "સુરક્ષા_પ્રક્રિયા_મર્યાદિત") || token_matches(parser, name, "sec_exec_restricted")) {
                if (argument_count < 1 || argument_count > 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = sec_exec_restricted_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "સુરક્ષા_કમાન્ડ_એસ્કેપ") || token_matches(parser, name, "sec_shell_escape")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = sec_shell_escape_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "સેન્ડબોક્સ_શરૂ") || token_matches(parser, name, "sandbox_enter")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = sandbox_enter_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "સેન્ડબોક્સ_ચકાસો") || token_matches(parser, name, "sandbox_check_perm")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = sandbox_check_perm_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "સેન્ડબોક્સ_મેમરી_મર્યાદા") || token_matches(parser, name, "sandbox_set_max_memory")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = sandbox_set_max_memory_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "સેન્ડબોક્સ_સમય_મર્યાદા") || token_matches(parser, name, "sandbox_set_timeout")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = sandbox_set_timeout_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "પાથ_પ્રમાણિત") || token_matches(parser, name, "path_canonical")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = path_canonical_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "પાથ_સુરક્ષિત_છે") || token_matches(parser, name, "path_is_safe")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = path_is_safe_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "પાથ_સુરક્ષિત_જોડો") || token_matches(parser, name, "path_safe_join")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = path_safe_join_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "ફાઇલ_સુરક્ષિત_કાઢી_નાખો") || token_matches(parser, name, "fs_secure_delete")) {
                if (argument_count < 1 || argument_count > 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value p_v = (argument_count == 2) ? arguments[1] : number_value(1.0);
                    result = fs_secure_delete_helper(parser, name, arguments[0], p_v);
                }
            } else if (token_matches(parser, name, "સિમ્બોલિક_લિંક_સુરક્ષિત") || token_matches(parser, name, "fs_is_symlink_safe")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = fs_is_symlink_safe_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "દૂષિત_ચિહ્ન") || token_matches(parser, name, "taint_mark")) {
                if (argument_count < 1 || argument_count > 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value tag_v = (argument_count == 2) ? arguments[1] : null_value();
                    result = taint_mark_helper(parser, name, arguments[0], tag_v);
                }
            } else if (token_matches(parser, name, "દૂષિત_ચકાસો") || token_matches(parser, name, "taint_check")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = taint_check_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "દૂષિત_શુદ્ધ") || token_matches(parser, name, "taint_cleanse")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = taint_cleanse_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "દૂષિત_અહેવાલ") || token_matches(parser, name, "taint_report")) {
                if (argument_count != 0) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = taint_report_helper(parser, name);
                }
            } else if (token_matches(parser, name, "સુરક્ષા_જેસન_સુરક્ષિત") || token_matches(parser, name, "sec_json_safe")) {
                if (argument_count < 1 || argument_count > 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value depth_v = (argument_count == 2) ? arguments[1] : number_value(16.0);
                    result = sec_json_safe_helper(parser, name, arguments[0], depth_v);
                }
            } else if (token_matches(parser, name, "સુરક્ષા_એચમેક_ચકાસો") || token_matches(parser, name, "sec_verify_hmac")) {
                if (argument_count != 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = sec_verify_hmac_helper(parser, name, arguments[0], arguments[1], arguments[2]);
                }
            } else if (token_matches(parser, name, "સુરક્ષા_છુપાવો") || token_matches(parser, name, "sec_mask_sensitive")) {
                if (argument_count < 2 || argument_count > 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value keep_v = (argument_count == 3) ? arguments[2] : number_value(4.0);
                    result = sec_mask_sensitive_helper(parser, name, arguments[0], arguments[1], keep_v);
                }
            } else if (token_matches(parser, name, "સુરક્ષા_સીઆરસી૩૨") || token_matches(parser, name, "sec_crc32")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = sec_crc32_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "સુરક્ષા_ટોકન_સરખાવો") || token_matches(parser, name, "sec_token_compare")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = sec_token_compare_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "મેમરી_શૂન્ય") || token_matches(parser, name, "mem_zero")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = mem_zero_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "મેમરી_રક્ષિત") || token_matches(parser, name, "mem_guard_alloc")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = mem_guard_alloc_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "મેમરી_કેનેરી_ચકાસો") || token_matches(parser, name, "mem_canary_check")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = mem_canary_check_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "મેમરી_સુરક્ષિત_મુક્ત") || token_matches(parser, name, "mem_secure_free")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = mem_secure_free_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "સુરક્ષા_ઓડિટ_નોંધ") || token_matches(parser, name, "sec_audit_log")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = sec_audit_log_helper(parser, name, arguments[0], arguments[1]);
                }
            /* === GujaratiLang v2.1.0 Dispatchers === */
            } else if (token_matches(parser, name, "વોસમ_એચટીએમએલ_નિકાસ") || token_matches(parser, name, "wasm_export_html")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = wasm_export_html_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "વોસમ_ડોમ_જોડાણ") || token_matches(parser, name, "wasm_dom_bind")) {
                if (argument_count != 3) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = wasm_dom_bind_helper(parser, name, arguments[0], arguments[1], arguments[2]);
                }
            } else if (token_matches(parser, name, "વોસમ_મેમરી_વધારો") || token_matches(parser, name, "wasm_memory_grow")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = wasm_memory_grow_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "વોસમ_ટેક્સ્ટ_તપાસ") || token_matches(parser, name, "wasm_inspect_wat")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = wasm_inspect_wat_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "ઓપ્ટ_અચળ_ગણતરી") || token_matches(parser, name, "opt_constant_fold")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = opt_constant_fold_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "ઓપ્ટ_બિનજરૂરી_કોડ_હટાવો") || token_matches(parser, name, "opt_dead_code_strip")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = opt_dead_code_strip_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "ઓપ્ટ_પીપહોલ") || token_matches(parser, name, "opt_peephole")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = opt_peephole_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "ઓપ્ટ_ઇનલાઇન") || token_matches(parser, name, "opt_inline_heuristic")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = opt_inline_heuristic_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "એઆઈ_સંપૂર્ણ") || token_matches(parser, name, "ai_completion")) {
                if (argument_count < 1 || argument_count > 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value m_v = (argument_count == 2) ? arguments[1] : null_value();
                    result = ai_completion_helper(parser, name, arguments[0], m_v);
                }
            } else if (token_matches(parser, name, "એઆઈ_સંવાદ") || token_matches(parser, name, "ai_chat")) {
                if (argument_count < 1 || argument_count > 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value m_v = (argument_count == 2) ? arguments[1] : null_value();
                    result = ai_chat_helper(parser, name, arguments[0], m_v);
                }
            } else if (token_matches(parser, name, "એઆઈ_એમ્બેડિંગ") || token_matches(parser, name, "ai_embedding")) {
                if (argument_count < 1 || argument_count > 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    Value m_v = (argument_count == 2) ? arguments[1] : null_value();
                    result = ai_embedding_helper(parser, name, arguments[0], m_v);
                }
            } else if (token_matches(parser, name, "એઆઈ_કોસાઇન_સમાનતા") || token_matches(parser, name, "ai_cosine_similarity")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = ai_cosine_similarity_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "એઆઈ_ટોકન_અંદાજ") || token_matches(parser, name, "ai_tokenize_estimate")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = ai_tokenize_estimate_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "એઆઈ_પ્રોમ્પ્ટ_નમૂનો") || token_matches(parser, name, "ai_prompt_template")) {
                if (argument_count != 2) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = ai_prompt_template_helper(parser, name, arguments[0], arguments[1]);
                }
            } else if (token_matches(parser, name, "એલએસપી_તપાસ") || token_matches(parser, name, "lsp_lint_code")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = lsp_lint_code_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "એલએસપી_દસ્તાવેજ") || token_matches(parser, name, "lsp_hover_doc")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = lsp_hover_doc_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "એલએસપી_ટોકન્સ") || token_matches(parser, name, "lsp_semantic_tokens")) {
                if (argument_count != 1) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = lsp_semantic_tokens_helper(parser, name, arguments[0]);
                }
            } else if (token_matches(parser, name, "સિસ્ટમ_એલટીએસ_માહિતી") || token_matches(parser, name, "sys_lts_info")) {
                if (argument_count != 0) {
                    report_error(parser, name.line, name.column, MESSAGE_WRONG_ARGUMENT_COUNT);
                } else if (execute) {
                    result = sys_lts_info_helper(parser, name);
                }


            } else {
                Function *function = find_function(parser, name);
                if (function == NULL) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_UNDEFINED_FUNCTION);
                } else if (function->parameter_count != argument_count) {
                    report_error(parser, name.line, name.column,
                                 MESSAGE_WRONG_ARGUMENT_COUNT);
                } else {
                    result = call_function(parser, *function, arguments);
                }
            }
        }
    }
    free(arguments);
    return result;
}

static Value parse_primary_atom(Parser *parser, int execute)
{
    Token token = parser->current;
    Value value;

    if (token.kind == TOKEN_NUMBER) {
        value = number_value(token.number);
        advance_token(parser);
        return value;
    }
    if (token.kind == TOKEN_TRUE) {
        value = number_value(1.0);
        advance_token(parser);
        return value;
    }
    if (token.kind == TOKEN_FALSE) {
        value = number_value(0.0);
        advance_token(parser);
        return value;
    }
    if (token.kind == TOKEN_NULL) {
        value = null_value();
        advance_token(parser);
        return value;
    }
    if (token.kind == TOKEN_STRING) {
        value = number_value(0.0);
        value.kind = VALUE_STRING;
        value.string_offset = token.string_offset;
        value.string_length = token.string_length;
        value.owned_string = NULL;
        value.string_source = parser->source;
        advance_token(parser);
        return value;
    }
    if (token.kind == TOKEN_NEW) {
        advance_token(parser);
        if (parser->current.kind != TOKEN_IDENTIFIER) {
            report_error(parser, parser->current.line, parser->current.column,
                         MESSAGE_EXPECTED_CLASS_NAME);
            return number_value(0.0);
        }
        Token class_token = parser->current;
        advance_token(parser);
        if (parser->current.kind != TOKEN_LEFT_PAREN) {
            report_error(parser, parser->current.line, parser->current.column,
                         MESSAGE_EXPECTED_FUNCTION_OPEN);
            return number_value(0.0);
        }
        advance_token(parser);

        Value *arguments = NULL;
        size_t argument_count = 0;
        size_t argument_capacity = 0;
        while (!parser->failed && parser->current.kind != TOKEN_RIGHT_PAREN) {
            Value arg = parse_expression(parser, execute);
            if (parser->failed) {
                free(arguments);
                return number_value(0.0);
            }
            if (argument_count == argument_capacity) {
                size_t cap = argument_capacity == 0 ? 4 : argument_capacity * 2;
                Value *new_args = (Value *)realloc(arguments, cap * sizeof(Value));
                if (!new_args) {
                    free(arguments);
                    report_error(parser, class_token.line, class_token.column, MESSAGE_OUT_OF_MEMORY);
                    return number_value(0.0);
                }
                arguments = new_args;
                argument_capacity = cap;
            }
            arguments[argument_count++] = arg;
            if (parser->current.kind == TOKEN_COMMA) {
                advance_token(parser);
            } else {
                break;
            }
        }
        if (parser->current.kind != TOKEN_RIGHT_PAREN) {
            free(arguments);
            report_error(parser, parser->current.line, parser->current.column,
                         MESSAGE_EXPECTED_RIGHT_PAREN);
            return number_value(0.0);
        }
        advance_token(parser);

        if (!execute) {
            free(arguments);
            return number_value(0.0);
        }

        Class *cls = find_class(parser, class_token);
        if (cls == NULL) {
            free(arguments);
            report_error(parser, class_token.line, class_token.column,
                         MESSAGE_UNDEFINED_CLASS);
            return number_value(0.0);
        }

        Dict *instance = create_dict(parser, class_token);
        char *cname = copy_token_string(parser, class_token);
        Value cname_val = make_owned_string_value(parser, class_token, cname, class_token.string_length);
        dict_set(parser, instance, "__varg__", 8, cname_val, class_token);

        Value instance_val = number_value(0.0);
        instance_val.kind = VALUE_DICT;
        instance_val.dict = instance;

        Function *ctor = find_class_constructor(parser, cls);
        if (ctor != NULL) {
            call_method(parser, *ctor, instance_val, arguments, argument_count, class_token);
        } else if (argument_count != 0) {
            free(arguments);
            report_error(parser, class_token.line, class_token.column,
                         MESSAGE_WRONG_ARGUMENT_COUNT);
            return number_value(0.0);
        }

        free(arguments);
        return instance_val;
    }
    if (token.kind == TOKEN_LEFT_BRACKET) {
        List *list = execute ? create_list(parser, token) : NULL;
        advance_token(parser);
        while (!parser->failed &&
               parser->current.kind != TOKEN_RIGHT_BRACKET) {
            Value item = parse_expression(parser, execute);
            if (parser->failed) {
                return number_value(0.0);
            }
            if (execute && !append_list_item(parser, list, item, token)) {
                return number_value(0.0);
            }
            if (parser->current.kind != TOKEN_COMMA) {
                break;
            }
            advance_token(parser);
            if (parser->current.kind == TOKEN_RIGHT_BRACKET) {
                report_error(parser, parser->current.line,
                             parser->current.column, MESSAGE_EXPECTED_VALUE);
                return number_value(0.0);
            }
        }
        if (!parser->failed &&
            parser->current.kind != TOKEN_RIGHT_BRACKET) {
            report_error(parser, parser->current.line, parser->current.column,
                         MESSAGE_EXPECTED_LIST_CLOSE);
            return number_value(0.0);
        }
        if (!parser->failed) {
            advance_token(parser);
        }
        value = number_value(0.0);
        if (execute) {
            value.kind = VALUE_LIST;
            value.list = list;
        }
        return value;
    }
    if (token.kind == TOKEN_LEFT_BRACE) {
        Dict *dict = create_dict(parser, token);
        advance_token(parser);
        if (parser->current.kind != TOKEN_RIGHT_BRACE) {
            for (;;) {
                Value key_val = parse_expression(parser, execute);
                if (parser->failed) return number_value(0.0);
                if (parser->current.kind != TOKEN_COLON) {
                    report_error(parser, parser->current.line, parser->current.column,
                                 MESSAGE_EXPECTED_COLON_AFTER_DICT_KEY);
                    return number_value(0.0);
                }
                advance_token(parser);
                Value val = parse_expression(parser, execute);
                if (parser->failed) return number_value(0.0);
                if (execute) {
                    if (key_val.kind != VALUE_STRING) {
                        report_error(parser, token.line, token.column,
                                     MESSAGE_EXPECTED_DICT_KEY_STRING);
                        return number_value(0.0);
                    }
                    char *k_str = value_to_c_string(parser, key_val);
                    if (k_str == NULL) {
                        report_error(parser, token.line, token.column, MESSAGE_OUT_OF_MEMORY);
                        return number_value(0.0);
                    }
                    dict_set(parser, dict, k_str, strlen(k_str), val, token);
                    free(k_str);
                }
                if (parser->current.kind == TOKEN_COMMA) {
                    advance_token(parser);
                    if (parser->current.kind == TOKEN_RIGHT_BRACE) {
                        break;
                    }
                } else {
                    break;
                }
            }
        }
        if (!parser->failed && parser->current.kind != TOKEN_RIGHT_BRACE) {
            report_error(parser, parser->current.line, parser->current.column,
                         MESSAGE_EXPECTED_BLOCK_CLOSE);
            return number_value(0.0);
        }
        if (!parser->failed) {
            advance_token(parser);
        }
        value = number_value(0.0);
        if (execute) {
            value.kind = VALUE_DICT;
            value.dict = dict;
        }
        return value;
    }
    if (token.kind == TOKEN_IDENTIFIER) {
        Variable *variable = find_variable(parser, token);
        advance_token(parser);
        if (parser->current.kind == TOKEN_LEFT_PAREN) {
            return parse_function_call(parser, token, execute);
        }
        if (variable == NULL) {
            if (execute) {
                report_error(parser, token.line, token.column,
                             MESSAGE_UNDEFINED_VARIABLE);
            }
            return number_value(0.0);
        }
        return variable->value;
    }
    if (token.kind == TOKEN_LEFT_PAREN) {
        advance_token(parser);
        value = parse_expression(parser, execute);
        if (!parser->failed && parser->current.kind != TOKEN_RIGHT_PAREN) {
            report_error(parser, parser->current.line, parser->current.column,
                         MESSAGE_EXPECTED_RIGHT_PAREN);
            return number_value(0.0);
        }
        if (!parser->failed) {
            advance_token(parser);
        }
        return value;
    }

    report_error(parser, token.line, token.column,
                 MESSAGE_EXPECTED_VALUE);
    return number_value(0.0);
}

static Value parse_primary(Parser *parser, int execute)
{
    Value value = parse_primary_atom(parser, execute);

    while (!parser->failed &&
           (parser->current.kind == TOKEN_LEFT_BRACKET ||
            parser->current.kind == TOKEN_DOT)) {
        if (parser->current.kind == TOKEN_LEFT_BRACKET) {
            Token bracket = parser->current;
            Value index_value;
            size_t index;
            advance_token(parser);
            if (parser->current.kind == TOKEN_RIGHT_BRACKET) {
                report_error(parser, parser->current.line, parser->current.column,
                             MESSAGE_EXPECTED_LIST_INDEX);
                return number_value(0.0);
            }
            index_value = parse_expression(parser, execute);
            if (parser->failed) {
                return number_value(0.0);
            }
            if (parser->current.kind != TOKEN_RIGHT_BRACKET) {
                report_error(parser, parser->current.line, parser->current.column,
                             MESSAGE_EXPECTED_RIGHT_PAREN);
                return number_value(0.0);
            }
            advance_token(parser);
            if (execute) {
                if (value.kind == VALUE_DICT) {
                    if (index_value.kind != VALUE_STRING) {
                        report_error(parser, bracket.line, bracket.column,
                                     MESSAGE_EXPECTED_DICT_KEY_STRING);
                        return number_value(0.0);
                    }
                    char *k_str = value_to_c_string(parser, index_value);
                    if (k_str == NULL) {
                        report_error(parser, bracket.line, bracket.column,
                                     MESSAGE_OUT_OF_MEMORY);
                        return number_value(0.0);
                    }
                    Value *found = dict_get(value.dict, k_str, strlen(k_str));
                    free(k_str);
                    value = found ? *found : null_value();
                } else if (!resolve_list_index(parser, value, index_value, bracket,
                                               &index)) {
                    return number_value(0.0);
                } else {
                    value = value.list->items[index];
                }
            } else {
                value = number_value(0.0);
            }
        } else if (parser->current.kind == TOKEN_DOT) {
            advance_token(parser);
            if (parser->current.kind != TOKEN_IDENTIFIER) {
                report_error(parser, parser->current.line, parser->current.column,
                             MESSAGE_EXPECTED_PROPERTY_NAME);
                return number_value(0.0);
            }
            Token prop_token = parser->current;
            advance_token(parser);

            if (parser->current.kind == TOKEN_LEFT_PAREN) {
                advance_token(parser);
                Value *arguments = NULL;
                size_t argument_count = 0;
                size_t argument_capacity = 0;
                while (!parser->failed && parser->current.kind != TOKEN_RIGHT_PAREN) {
                    Value arg = parse_expression(parser, execute);
                    if (parser->failed) {
                        free(arguments);
                        return number_value(0.0);
                    }
                    if (argument_count == argument_capacity) {
                        size_t cap = argument_capacity == 0 ? 4 : argument_capacity * 2;
                        Value *new_args = (Value *)realloc(arguments, cap * sizeof(Value));
                        if (!new_args) {
                            free(arguments);
                            report_error(parser, prop_token.line, prop_token.column, MESSAGE_OUT_OF_MEMORY);
                            return number_value(0.0);
                        }
                        arguments = new_args;
                        argument_capacity = cap;
                    }
                    arguments[argument_count++] = arg;
                    if (parser->current.kind == TOKEN_COMMA) {
                        advance_token(parser);
                    } else {
                        break;
                    }
                }
                if (parser->current.kind != TOKEN_RIGHT_PAREN) {
                    free(arguments);
                    report_error(parser, parser->current.line, parser->current.column,
                                 MESSAGE_EXPECTED_RIGHT_PAREN);
                    return number_value(0.0);
                }
                advance_token(parser);

                if (execute) {
                    if (value.kind != VALUE_DICT) {
                        free(arguments);
                        report_error(parser, prop_token.line, prop_token.column,
                                     MESSAGE_EXPECTED_DICT_FOR_OPERATION);
                        return number_value(0.0);
                    }
                    /* v2.8.0: Mandhan, Garvi & Samvad Dict Methods */
                    Value *v270_type_v = dict_get(value.dict, "__type__", 8);
                    if (v270_type_v != NULL && v270_type_v->kind == VALUE_STRING) {
                        char *mname = copy_string_range(parser->source + prop_token.string_offset, prop_token.string_length);
                        char *tname = value_to_c_string(parser, *v270_type_v);
                        int handled_v270 = 0;
                        if (tname && strcmp(tname, "mandhan_table") == 0) {
                            Value cols_val = gj_dict_get(value.dict, "columns");
                            List *cols_list = (cols_val.kind == VALUE_LIST) ? cols_val.list : NULL;
                            if (strcmp(mname, "id") == 0 || strcmp(mname, "ઓળખ") == 0) {
                                if (cols_list) {
                                    Dict *col = create_dict(parser, prop_token);
                                    gj_dict_set(parser, col, "name", gj_string(parser, prop_token, "id"), prop_token);
                                    gj_dict_set(parser, col, "type", gj_string(parser, prop_token, "id"), prop_token);
                                    gj_dict_set(parser, col, "primary", number_value(1.0), prop_token);
                                    append_list_item(parser, cols_list, gj_dict(col), prop_token);
                                }
                                handled_v270 = 1;
                            } else if (strcmp(mname, "string") == 0 || strcmp(mname, "શબ્દ") == 0) {
                                if (cols_list) {
                                    Dict *col = create_dict(parser, prop_token);
                                    char *cn = (argument_count > 0 && arguments[0].kind == VALUE_STRING) ? value_to_c_string(parser, arguments[0]) : copy_string("col");
                                    gj_dict_set(parser, col, "name", gj_string(parser, prop_token, cn ? cn : "col"), prop_token);
                                    gj_dict_set(parser, col, "type", gj_string(parser, prop_token, "string"), prop_token);
                                    gj_dict_set(parser, col, "unique", number_value(0.0), prop_token);
                                    gj_dict_set(parser, col, "nullable", number_value(0.0), prop_token);
                                    if (cn) free(cn);
                                    append_list_item(parser, cols_list, gj_dict(col), prop_token);
                                }
                                handled_v270 = 1;
                            } else if (strcmp(mname, "number") == 0 || strcmp(mname, "સંખ્યા") == 0 || strcmp(mname, "integer") == 0 || strcmp(mname, "પૂર્ણાંક") == 0) {
                                if (cols_list) {
                                    Dict *col = create_dict(parser, prop_token);
                                    char *cn = (argument_count > 0 && arguments[0].kind == VALUE_STRING) ? value_to_c_string(parser, arguments[0]) : copy_string("col");
                                    gj_dict_set(parser, col, "name", gj_string(parser, prop_token, cn ? cn : "col"), prop_token);
                                    gj_dict_set(parser, col, "type", gj_string(parser, prop_token, "number"), prop_token);
                                    gj_dict_set(parser, col, "unique", number_value(0.0), prop_token);
                                    gj_dict_set(parser, col, "nullable", number_value(0.0), prop_token);
                                    if (cn) free(cn);
                                    append_list_item(parser, cols_list, gj_dict(col), prop_token);
                                }
                                handled_v270 = 1;
                            } else if (strcmp(mname, "boolean") == 0 || strcmp(mname, "બુલિયન") == 0) {
                                if (cols_list) {
                                    Dict *col = create_dict(parser, prop_token);
                                    char *cn = (argument_count > 0 && arguments[0].kind == VALUE_STRING) ? value_to_c_string(parser, arguments[0]) : copy_string("col");
                                    gj_dict_set(parser, col, "name", gj_string(parser, prop_token, cn ? cn : "col"), prop_token);
                                    gj_dict_set(parser, col, "type", gj_string(parser, prop_token, "boolean"), prop_token);
                                    gj_dict_set(parser, col, "unique", number_value(0.0), prop_token);
                                    gj_dict_set(parser, col, "nullable", number_value(0.0), prop_token);
                                    if (cn) free(cn);
                                    append_list_item(parser, cols_list, gj_dict(col), prop_token);
                                }
                                handled_v270 = 1;
                            } else if (strcmp(mname, "json") == 0 || strcmp(mname, "જેસન") == 0) {
                                if (cols_list) {
                                    Dict *col = create_dict(parser, prop_token);
                                    char *cn = (argument_count > 0 && arguments[0].kind == VALUE_STRING) ? value_to_c_string(parser, arguments[0]) : copy_string("col");
                                    gj_dict_set(parser, col, "name", gj_string(parser, prop_token, cn ? cn : "col"), prop_token);
                                    gj_dict_set(parser, col, "type", gj_string(parser, prop_token, "json"), prop_token);
                                    gj_dict_set(parser, col, "unique", number_value(0.0), prop_token);
                                    gj_dict_set(parser, col, "nullable", number_value(0.0), prop_token);
                                    if (cn) free(cn);
                                    append_list_item(parser, cols_list, gj_dict(col), prop_token);
                                }
                                handled_v270 = 1;
                            } else if (strcmp(mname, "timestamps") == 0 || strcmp(mname, "સમયછાપ") == 0) {
                                if (cols_list) {
                                    Dict *col1 = create_dict(parser, prop_token);
                                    gj_dict_set(parser, col1, "name", gj_string(parser, prop_token, "created_at"), prop_token);
                                    gj_dict_set(parser, col1, "type", gj_string(parser, prop_token, "timestamp"), prop_token);
                                    append_list_item(parser, cols_list, gj_dict(col1), prop_token);
                                    Dict *col2 = create_dict(parser, prop_token);
                                    gj_dict_set(parser, col2, "name", gj_string(parser, prop_token, "updated_at"), prop_token);
                                    gj_dict_set(parser, col2, "type", gj_string(parser, prop_token, "timestamp"), prop_token);
                                    append_list_item(parser, cols_list, gj_dict(col2), prop_token);
                                }
                                handled_v270 = 1;
                            } else if (strcmp(mname, "unique") == 0 || strcmp(mname, "અનન્ય") == 0) {
                                if (cols_list && cols_list->count > 0) {
                                    Value last = cols_list->items[cols_list->count - 1];
                                    if (last.kind == VALUE_DICT) gj_dict_set(parser, last.dict, "unique", number_value(1.0), prop_token);
                                }
                                handled_v270 = 1;
                            } else if (strcmp(mname, "nullable") == 0 || strcmp(mname, "શૂન્યક્ષમ") == 0) {
                                if (cols_list && cols_list->count > 0) {
                                    Value last = cols_list->items[cols_list->count - 1];
                                    if (last.kind == VALUE_DICT) gj_dict_set(parser, last.dict, "nullable", number_value(1.0), prop_token);
                                }
                                handled_v270 = 1;
                            } else if (strcmp(mname, "default") == 0 || strcmp(mname, "મૂળભૂત") == 0) {
                                if (cols_list && cols_list->count > 0) {
                                    Value last = cols_list->items[cols_list->count - 1];
                                    if (last.kind == VALUE_DICT) gj_dict_set(parser, last.dict, "default", argument_count > 0 ? arguments[0] : null_value(), prop_token);
                                }
                                handled_v270 = 1;
                            }
                        } else if (tname && strcmp(tname, "garvi_app") == 0) {
                            if (strcmp(mname, "use") == 0 || strcmp(mname, "વાપરો") == 0) {
                                Value mws = gj_dict_get(value.dict, "middlewares");
                                if (mws.kind == VALUE_LIST && argument_count > 0) {
                                    append_list_item(parser, mws.list, arguments[0], prop_token);
                                }
                                handled_v270 = 1;
                            } else if (strcmp(mname, "get") == 0 || strcmp(mname, "મેળવો") == 0 ||
                                       strcmp(mname, "post") == 0 || strcmp(mname, "પોસ્ટ") == 0 ||
                                       strcmp(mname, "put") == 0 || strcmp(mname, "મૂકો") == 0 ||
                                       strcmp(mname, "delete") == 0 || strcmp(mname, "કાઢી_નાખો") == 0 ||
                                       strcmp(mname, "patch") == 0 || strcmp(mname, "પેચ") == 0) {
                                Value rts = gj_dict_get(value.dict, "routes");
                                if (rts.kind == VALUE_LIST) {
                                    Dict *route = create_dict(parser, prop_token);
                                    const char *verb = (strcmp(mname, "get") == 0 || strcmp(mname, "મેળવો") == 0) ? "GET" :
                                                       (strcmp(mname, "post") == 0 || strcmp(mname, "પોસ્ટ") == 0) ? "POST" :
                                                       (strcmp(mname, "put") == 0 || strcmp(mname, "મૂકો") == 0) ? "PUT" :
                                                       (strcmp(mname, "delete") == 0 || strcmp(mname, "કાઢી_નાખો") == 0) ? "DELETE" : "PATCH";
                                    gj_dict_set(parser, route, "method", gj_string(parser, prop_token, verb), prop_token);
                                    gj_dict_set(parser, route, "path", argument_count > 0 ? arguments[0] : gj_string(parser, prop_token, "/"), prop_token);
                                    gj_dict_set(parser, route, "handler", argument_count > 1 ? arguments[1] : null_value(), prop_token);
                                    append_list_item(parser, rts.list, gj_dict(route), prop_token);
                                }
                                handled_v270 = 1;
                            } else if (strcmp(mname, "group") == 0 || strcmp(mname, "જૂથ") == 0) {
                                Function *fn = resolve_callee_function(parser, argument_count > 1 ? arguments[1] : null_value());
                                if (fn) {
                                    call_function(parser, *fn, &value);
                                }
                                handled_v270 = 1;
                            } else if (strcmp(mname, "listen") == 0 || strcmp(mname, "સાંભળો") == 0) {
                                gj_dict_set(parser, value.dict, "port", argument_count > 0 ? arguments[0] : number_value(5000.0), prop_token);
                                gj_dict_set(parser, value.dict, "listening", number_value(1.0), prop_token);
                                handled_v270 = 1;
                            }
                        } else if (tname && strcmp(tname, "samvad_model") == 0) {
                            if (strcmp(mname, "stream") == 0 || strcmp(mname, "પ્રવાહ") == 0) {
                                value = samvad_stream_helper(parser, prop_token, value, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value());
                                handled_v270 = 1;
                            } else if (strcmp(mname, "chat") == 0 || strcmp(mname, "વાતચીત") == 0) {
                                value = samvad_chat_helper(parser, prop_token, value, argument_count > 0 ? arguments[0] : null_value());
                                handled_v270 = 1;
                            } else if (strcmp(mname, "tool") == 0 || strcmp(mname, "સાધન") == 0) {
                                value = samvad_tool_register_helper(parser, prop_token, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value(), argument_count > 2 ? arguments[2] : null_value());
                                handled_v270 = 1;
                            }
                        } else if (tname && strcmp(tname, "tarang_client") == 0) {
                            if (strcmp(mname, "send") == 0 || strcmp(mname, "મોકલો") == 0) {
                                value = tarang_ws_send_helper(parser, prop_token, value, argument_count > 0 ? arguments[0] : null_value());
                                handled_v270 = 1;
                            } else if (strcmp(mname, "join") == 0 || strcmp(mname, "જોડાવો") == 0) {
                                value = tarang_room_join_helper(parser, prop_token, value, argument_count > 0 ? arguments[0] : null_value());
                                handled_v270 = 1;
                            } else if (strcmp(mname, "leave") == 0 || strcmp(mname, "છોડો") == 0) {
                                value = tarang_room_leave_helper(parser, prop_token, value, argument_count > 0 ? arguments[0] : null_value());
                                handled_v270 = 1;
                            }
                        } else if (tname && strcmp(tname, "tarang_server") == 0) {
                            if (strcmp(mname, "broadcast") == 0 || strcmp(mname, "પ્રસારણ") == 0) {
                                value = tarang_ws_broadcast_helper(parser, prop_token, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value());
                                handled_v270 = 1;
                            }
                        } else if (tname && strcmp(tname, "setu_schema") == 0) {
                            if (strcmp(mname, "query") == 0 || strcmp(mname, "પૂછપરછ") == 0) {
                                value = setu_query_helper(parser, prop_token, value, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value());
                                handled_v270 = 1;
                            } else if (strcmp(mname, "mutation") == 0 || strcmp(mname, "રૂપાંતર") == 0) {
                                value = setu_mutation_helper(parser, prop_token, value, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value());
                                handled_v270 = 1;
                            } else if (strcmp(mname, "subscribe") == 0 || strcmp(mname, "ગ્રાહક") == 0) {
                                value = setu_subscription_helper(parser, prop_token, value, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value());
                                handled_v270 = 1;
                            }
                        } else if (tname && strcmp(tname, "setu_loader") == 0) {
                            if (strcmp(mname, "load") == 0 || strcmp(mname, "વાંચો") == 0) {
                                value = gj_string(parser, prop_token, "loaded_data");
                                handled_v270 = 1;
                            }
                        } else if (tname && strcmp(tname, "pravah_producer") == 0) {
                            if (strcmp(mname, "send") == 0 || strcmp(mname, "મોકલો") == 0) {
                                value = pravah_send_helper(parser, prop_token, value, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value(), argument_count > 2 ? arguments[2] : null_value());
                                handled_v270 = 1;
                            }
                        } else if (tname && strcmp(tname, "pravah_consumer") == 0) {
                            if (strcmp(mname, "poll") == 0 || strcmp(mname, "મેળવો") == 0) {
                                value = pravah_poll_helper(parser, prop_token, value, argument_count > 0 ? arguments[0] : number_value(100.0));
                                handled_v270 = 1;
                            } else if (strcmp(mname, "commit") == 0 || strcmp(mname, "સ્વીકાર") == 0) {
                                value = pravah_commit_helper(parser, prop_token, value);
                                handled_v270 = 1;
                            }
                        } else if (tname && strcmp(tname, "shilp_scene") == 0) {
                            if (strcmp(mname, "draw_path") == 0 || strcmp(mname, "માર્ગ") == 0) {
                                value = shilp_draw_path_helper(parser, prop_token, value, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value());
                                handled_v270 = 1;
                            } else if (strcmp(mname, "draw_text") == 0 || strcmp(mname, "લખાણ") == 0) {
                                value = shilp_draw_text_helper(parser, prop_token, value, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value(), argument_count > 2 ? arguments[2] : null_value(), argument_count > 3 ? arguments[3] : null_value());
                                handled_v270 = 1;
                            } else if (strcmp(mname, "export_svg") == 0 || strcmp(mname, "નિકાસ_svg") == 0) {
                                value = shilp_export_svg_helper(parser, prop_token, value, argument_count > 0 ? arguments[0] : null_value());
                                handled_v270 = 1;
                            } else if (strcmp(mname, "export_png") == 0 || strcmp(mname, "નિકાસ_png") == 0) {
                                value = shilp_export_png_helper(parser, prop_token, value, argument_count > 0 ? arguments[0] : null_value());
                                handled_v270 = 1;
                            }
                        } else if (tname && strcmp(tname, "vidyut_cluster") == 0) {
                            if (strcmp(mname, "raft_state") == 0 || strcmp(mname, "રાફ્ટ_સ્થિતિ") == 0) {
                                value = vidyut_raft_state_helper(parser, prop_token, value);
                                handled_v270 = 1;
                            } else if (strcmp(mname, "acquire_lock") == 0 || strcmp(mname, "તાળું_મેળવો") == 0) {
                                value = vidyut_dlock_acquire_helper(parser, prop_token, value, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : number_value(5000.0));
                                handled_v270 = 1;
                            } else if (strcmp(mname, "release_lock") == 0 || strcmp(mname, "તાળું_છોડો") == 0) {
                                value = vidyut_dlock_release_helper(parser, prop_token, value, argument_count > 0 ? arguments[0] : null_value());
                                handled_v270 = 1;
                            }
                        } else if (tname && strcmp(tname, "vidyut_actor") == 0) {
                            if (strcmp(mname, "send") == 0 || strcmp(mname, "સંદેશ") == 0) {
                                value = vidyut_actor_send_helper(parser, prop_token, value, argument_count > 0 ? arguments[0] : null_value());
                                handled_v270 = 1;
                            }
                        } else if (tname && strcmp(tname, "yantra_vdb") == 0) {
                            if (strcmp(mname, "insert") == 0 || strcmp(mname, "દાખલ") == 0) {
                                value = yantra_insert_helper(parser, prop_token, value, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value(), argument_count > 2 ? arguments[2] : null_value());
                                handled_v270 = 1;
                            } else if (strcmp(mname, "search") == 0 || strcmp(mname, "શોધ") == 0) {
                                value = yantra_search_helper(parser, prop_token, value, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : number_value(5.0));
                                handled_v270 = 1;
                            }
                        } else if (tname && strcmp(tname, "cloud_edge") == 0) {
                            if (strcmp(mname, "kv") == 0 || strcmp(mname, "કેવી") == 0) {
                                value = cloud_edge_kv_helper(parser, prop_token, value, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value());
                                handled_v270 = 1;
                            }
                        } else if (tname && strcmp(tname, "swaroop_actor") == 0) {
                            if (strcmp(mname, "send") == 0 || strcmp(mname, "મોકલો") == 0) {
                                value = swaroop_actor_send_helper(parser, prop_token, value, argument_count > 0 ? arguments[0] : null_value());
                                handled_v270 = 1;
                            }
                        } else if (tname && strcmp(tname, "raft_cluster") == 0) {
                            if (strcmp(mname, "append") == 0 || strcmp(mname, "ઉમેરો") == 0) {
                                value = raft_log_append_helper(parser, prop_token, value, argument_count > 0 ? arguments[0] : null_value());
                                handled_v270 = 1;
                            }
                        } else if (tname && strcmp(tname, "agent_swarm") == 0) {
                            if (strcmp(mname, "decompose") == 0 || strcmp(mname, "વિભાજન") == 0) {
                                value = sovereign_task_decompose_helper(parser, prop_token, argument_count > 0 ? arguments[0] : null_value());
                                handled_v270 = 1;
                            }
                        }
                        if (tname) free(tname);
                        if (mname) free(mname);
                        if (handled_v270) {
                            free(arguments);
                            continue;
                        }
                    }
                    /* v2.1.0: Eloquent Model Static and Instance Operations */
                    Value *table_v = dict_get(value.dict, "table", 5);
                    if (!table_v) table_v = dict_get(value.dict, "__table__", 9);
                    if (table_v != NULL && table_v->kind == VALUE_STRING) {
                        char *mname = copy_string_range(parser->source + prop_token.string_offset, prop_token.string_length);
                        if (strcmp(mname, "all") == 0 || strcmp(mname, "બધા") == 0) {
                            value = db_get_helper(parser, prop_token, *table_v);
                            free(mname);
                            free(arguments);
                            continue;
                        } else if (strcmp(mname, "find") == 0 || strcmp(mname, "શોધો") == 0) {
                            Value farg = (argument_count > 0) ? arguments[0] : null_value();
                            value = db_find_helper(parser, prop_token, *table_v, farg);
                            free(mname);
                            free(arguments);
                            continue;
                        } else if (strcmp(mname, "where") == 0 || strcmp(mname, "શરત") == 0) {
                            Value farg = (argument_count > 0) ? arguments[0] : null_value();
                            value = db_where_helper(parser, prop_token, *table_v, farg);
                            free(mname);
                            free(arguments);
                            continue;
                        } else if (strcmp(mname, "create") == 0 || strcmp(mname, "બનાવો") == 0) {
                            Value farg = (argument_count > 0) ? arguments[0] : null_value();
                            value = db_insert_helper(parser, prop_token, *table_v, farg);
                            free(mname);
                            free(arguments);
                            continue;
                        } else if (strcmp(mname, "count") == 0 || strcmp(mname, "ગણતરી") == 0) {
                            value = db_table_count_helper(parser, prop_token, *table_v);
                            free(mname);
                            free(arguments);
                            continue;
                        } else if (strcmp(mname, "first") == 0 || strcmp(mname, "પ્રથમ") == 0) {
                            Value all_rows = db_get_helper(parser, prop_token, *table_v);
                            if (all_rows.kind == VALUE_LIST && all_rows.list->count > 0) {
                                value = all_rows.list->items[0];
                            } else {
                                value = null_value();
                            }
                            free(mname);
                            free(arguments);
                            continue;
                        } else if (strcmp(mname, "save") == 0 || strcmp(mname, "સાચવો") == 0) {
                            Value id_v = gj_dict_get(value.dict, "id");
                            Dict *wh = create_dict(parser, prop_token);
                            gj_dict_set(parser, wh, "id", id_v, prop_token);
                            value = db_update_helper(parser, prop_token, *table_v, value, gj_dict(wh));
                            free(mname);
                            free(arguments);
                            continue;
                        } else if (strcmp(mname, "delete") == 0 || strcmp(mname, "કાઢી_નાખો") == 0) {
                            Value id_v = gj_dict_get(value.dict, "id");
                            Dict *wh = create_dict(parser, prop_token);
                            gj_dict_set(parser, wh, "id", id_v, prop_token);
                            value = db_delete_helper(parser, prop_token, *table_v, gj_dict(wh));
                            free(mname);
                            free(arguments);
                            continue;
                        }
                        free(mname);
                    }
                    Value *varg_val = dict_get(value.dict, "__varg__", 8);
                    if (varg_val == NULL || varg_val->kind != VALUE_STRING) {
                        free(arguments);
                        report_error(parser, prop_token.line, prop_token.column,
                                     MESSAGE_UNDEFINED_CLASS);
                        return number_value(0.0);
                    }
                    char *cname = value_to_c_string(parser, *varg_val);
                    Class *cls = find_class_by_name(parser, cname, strlen(cname));
                    free(cname);
                    if (cls == NULL) {
                        free(arguments);
                        report_error(parser, prop_token.line, prop_token.column,
                                     MESSAGE_UNDEFINED_CLASS);
                        return number_value(0.0);
                    }
                    Function *method = find_class_method(parser, cls, prop_token);
                    if (method == NULL) {
                        free(arguments);
                        report_error(parser, prop_token.line, prop_token.column,
                                     MESSAGE_UNDEFINED_FUNCTION);
                        return number_value(0.0);
                    }
                    value = call_method(parser, *method, value, arguments, argument_count, prop_token);
                    free(arguments);
                } else {
                    free(arguments);
                    value = number_value(0.0);
                }
            } else {
                if (execute) {
                    if (value.kind != VALUE_DICT) {
                        report_error(parser, prop_token.line, prop_token.column,
                                     MESSAGE_EXPECTED_DICT_FOR_OPERATION);
                        return number_value(0.0);
                    }
                    char *prop_name = copy_token_string(parser, prop_token);
                    Value *found = dict_get(value.dict, prop_name, strlen(prop_name));
                    free(prop_name);
                    value = found ? *found : null_value();
                } else {
                    value = number_value(0.0);
                }
            }
        }
    }
    return value;
}

static Value parse_unary(Parser *parser, int execute)
{
    Token operation = parser->current;
    Value value;
    if (operation.kind == TOKEN_MINUS || operation.kind == TOKEN_PLUS) {
        advance_token(parser);
        value = parse_unary(parser, execute);
        if (!parser->failed && value.kind != VALUE_NUMBER) {
            report_runtime_error(parser, operation,
                                 MESSAGE_UNARY_NUMBER_REQUIRED, execute);
            return number_value(0.0);
        }
        if (operation.kind == TOKEN_MINUS) {
            value.number = -value.number;
        }
        return value;
    }
    return parse_primary(parser, execute);
}

static Value parse_term(Parser *parser, int execute)
{
    Value value = parse_unary(parser, execute);

    while (!parser->failed &&
           (parser->current.kind == TOKEN_STAR ||
            parser->current.kind == TOKEN_SLASH ||
            parser->current.kind == TOKEN_PERCENT)) {
        Token operation = parser->current;
        Value right;
        advance_token(parser);
        right = parse_unary(parser, execute);
        if (parser->failed) {
            return number_value(0.0);
        }
        if (value.kind != VALUE_NUMBER || right.kind != VALUE_NUMBER) {
            report_runtime_error(parser, operation,
                                 MESSAGE_ARITHMETIC_NUMBERS_REQUIRED, execute);
            value = number_value(0.0);
        } else if (operation.kind == TOKEN_STAR) {
            value.number *= right.number;
        } else if (operation.kind == TOKEN_SLASH) {
            if (right.number == 0.0) {
                report_runtime_error(parser, operation, MESSAGE_DIVISION_BY_ZERO,
                                     execute);
                value = number_value(0.0);
            } else {
                value.number /= right.number;
            }
        } else if (operation.kind == TOKEN_PERCENT) {
            if (right.number == 0.0) {
                report_runtime_error(parser, operation, MESSAGE_DIVISION_BY_ZERO,
                                     execute);
                value = number_value(0.0);
            } else {
                value.number = fmod(value.number, right.number);
            }
        }
    }
    return value;
}

Value parse_additive(Parser *parser, int execute)
{
    Value value = parse_term(parser, execute);

    while (!parser->failed &&
           (parser->current.kind == TOKEN_PLUS ||
            parser->current.kind == TOKEN_MINUS)) {
        Token operation = parser->current;
        Value right;
        advance_token(parser);
        right = parse_term(parser, execute);
        if (parser->failed) {
            return number_value(0.0);
        }
        if (operation.kind == TOKEN_PLUS &&
            value.kind == VALUE_STRING && right.kind == VALUE_STRING) {
            if (execute &&
                !concatenate_strings(parser, operation, value, right, &value)) {
                return number_value(0.0);
            }
            if (!execute) {
                value = number_value(0.0);
                value.kind = VALUE_STRING;
            }
        } else if (value.kind != VALUE_NUMBER || right.kind != VALUE_NUMBER) {
            report_runtime_error(parser, operation,
                                 MESSAGE_ARITHMETIC_NUMBERS_REQUIRED, execute);
            value = number_value(0.0);
        } else if (operation.kind == TOKEN_PLUS) {
            value.number += right.number;
        } else {
            value.number -= right.number;
        }
    }
    return value;
}

static Value parse_comparison(Parser *parser, int execute)
{
    Value value = parse_additive(parser, execute);

    while (!parser->failed &&
           (parser->current.kind == TOKEN_EQUAL_EQUAL ||
            parser->current.kind == TOKEN_BANG_EQUAL ||
            parser->current.kind == TOKEN_LESS ||
            parser->current.kind == TOKEN_LESS_EQUAL ||
            parser->current.kind == TOKEN_GREATER ||
            parser->current.kind == TOKEN_GREATER_EQUAL)) {
        Token operation = parser->current;
        Value right;
        int comparison;

        advance_token(parser);
        right = parse_additive(parser, execute);
        if (parser->failed) {
            return number_value(0.0);
        }
        if (value.kind == VALUE_STRING && right.kind == VALUE_STRING &&
            (operation.kind == TOKEN_EQUAL_EQUAL ||
             operation.kind == TOKEN_BANG_EQUAL)) {
            comparison = string_values_equal(parser, value, right);
            if (operation.kind == TOKEN_BANG_EQUAL) {
                comparison = !comparison;
            }
        } else if (value.kind != VALUE_NUMBER || right.kind != VALUE_NUMBER) {
            report_runtime_error(parser, operation,
                                 MESSAGE_COMPARISON_NUMBERS_REQUIRED, execute);
            value = number_value(0.0);
            continue;
        } else {
            switch (operation.kind) {
            case TOKEN_EQUAL_EQUAL:
                comparison = value.number == right.number;
                break;
            case TOKEN_BANG_EQUAL:
                comparison = value.number != right.number;
                break;
            case TOKEN_LESS:
                comparison = value.number < right.number;
                break;
            case TOKEN_LESS_EQUAL:
                comparison = value.number <= right.number;
                break;
            case TOKEN_GREATER:
                comparison = value.number > right.number;
                break;
            case TOKEN_GREATER_EQUAL:
                comparison = value.number >= right.number;
                break;
            default:
                comparison = 0;
                break;
            }
        }
        value = number_value(comparison ? 1.0 : 0.0);
    }
    return value;
}

static int check_logical_operand(Parser *parser, Token operation, Value value,
                                 int execute)
{
    if (execute && value.kind == VALUE_STRING) {
        report_runtime_error(parser, operation,
                             MESSAGE_LOGICAL_OPERANDS_REQUIRED, 1);
        return 0;
    }
    return 1;
}

static Value parse_not(Parser *parser, int execute)
{
    if (parser->current.kind == TOKEN_NOT) {
        Token operation = parser->current;
        Value value;
        advance_token(parser);
        value = parse_not(parser, execute);
        if (parser->failed ||
            !check_logical_operand(parser, operation, value, execute)) {
            return number_value(0.0);
        }
        return number_value(value_is_truthy(value) ? 0.0 : 1.0);
    }
    return parse_comparison(parser, execute);
}

static Value parse_and(Parser *parser, int execute)
{
    Value value = parse_not(parser, execute);

    while (!parser->failed && parser->current.kind == TOKEN_AND) {
        Token operation = parser->current;
        int left_truthy;
        Value right;

        if (!check_logical_operand(parser, operation, value, execute)) {
            return number_value(0.0);
        }
        left_truthy = value_is_truthy(value);
        advance_token(parser);
        right = parse_not(parser, execute && left_truthy);
        if (parser->failed ||
            !check_logical_operand(parser, operation, right,
                                   execute && left_truthy)) {
            return number_value(0.0);
        }
        value = number_value(left_truthy && value_is_truthy(right) ?
                             1.0 : 0.0);
    }
    return value;
}

static Value parse_logical_or(Parser *parser, int execute)
{
    Value value = parse_and(parser, execute);

    while (!parser->failed && parser->current.kind == TOKEN_OR) {
        Token operation = parser->current;
        int left_truthy;
        Value right;

        if (!check_logical_operand(parser, operation, value, execute)) {
            return number_value(0.0);
        }
        left_truthy = value_is_truthy(value);
        advance_token(parser);
        right = parse_and(parser, execute && !left_truthy);
        if (parser->failed ||
            !check_logical_operand(parser, operation, right,
                                   execute && !left_truthy)) {
            return number_value(0.0);
        }
        value = number_value(left_truthy || value_is_truthy(right) ?
                             1.0 : 0.0);
    }
    return value;
}

Value parse_expression(Parser *parser, int execute)
{
    Value condition = parse_logical_or(parser, execute);
    if (!parser->failed && parser->current.kind == TOKEN_QUESTION) {
        advance_token(parser);
        int cond_truthy = value_is_truthy(condition);
        Value then_value = parse_expression(parser, execute && cond_truthy);
        if (parser->failed) {
            return number_value(0.0);
        }
        if (parser->current.kind != TOKEN_COLON) {
            report_error(parser, parser->current.line, parser->current.column,
                         MESSAGE_EXPECTED_COLON_IN_TERNARY);
            return number_value(0.0);
        }
        advance_token(parser);
        Value else_value = parse_expression(parser, execute && !cond_truthy);
        if (parser->failed) {
            return number_value(0.0);
        }
        return execute ? (cond_truthy ? then_value : else_value) : number_value(0.0);
    }
    return condition;
}

int write_string(Parser *parser, FILE *output, const char *source,
                        size_t offset, size_t length)
{
    size_t index;
    size_t end = offset + length;
    (void)parser;
    for (index = offset; index < end; index++) {
        char character = source[index];
        if (character == '\\' && index + 1 < end) {
            index++;
            switch (source[index]) {
            case '"': character = '"'; break;
            case '\\': character = '\\'; break;
            case 'n': character = '\n'; break;
            case 'r': character = '\r'; break;
            case 't': character = '\t'; break;
            default: return 0;
            }
        }
        if (fputc((unsigned char)character, output) == EOF) {
            return 0;
        }
    }
    return 1;
}

static int write_value_recursive(Parser *parser, Value value,
                                 List **ancestors, size_t depth)
{
    size_t index;
    if (value.kind == VALUE_STRING) {
        if (value.owned_string != NULL) {
            return fwrite(value.owned_string, 1, value.string_length, stdout) ==
                   value.string_length;
        }
        return write_string(parser, stdout,
                            value.string_source == NULL ?
                                parser->source : value.string_source,
                            value.string_offset,
                            value.string_length);
    }
    if (value.kind == VALUE_LIST) {
        if (depth >= 256) {
            return 0;
        }
        for (index = 0; index < depth; index++) {
            if (ancestors[index] == value.list) {
                return fputs("<cycle>", stdout) >= 0;
            }
        }
        ancestors[depth] = value.list;
        if (fputc('[', stdout) == EOF) {
            return 0;
        }
        for (index = 0; index < value.list->count; index++) {
            if ((index > 0 && fputs(", ", stdout) == EOF) ||
                !write_value_recursive(parser, value.list->items[index],
                                       ancestors, depth + 1)) {
                return 0;
            }
        }
        return fputc(']', stdout) != EOF;
    }
    if (value.kind == VALUE_DICT) {
        if (depth >= 256) {
            return 0;
        }
        if (fputc('{', stdout) == EOF) {
            return 0;
        }
        for (index = 0; index < value.dict->count; index++) {
            if ((index > 0 && fputs(", ", stdout) == EOF) ||
                fwrite(value.dict->entries[index].key, 1,
                       value.dict->entries[index].key_length, stdout) !=
                value.dict->entries[index].key_length ||
                fputs(": ", stdout) == EOF ||
                !write_value_recursive(parser, value.dict->entries[index].value,
                                       ancestors, depth + 1)) {
                return 0;
            }
        }
        return fputc('}', stdout) != EOF;
    }
    if (value.kind == VALUE_NULL) {
        return fputs("નકામો", stdout) >= 0;
    }
    return printf("%.15g", value.number) >= 0;
}

static int write_value(Parser *parser, Value value)
{
    List *ancestors[256];
    return write_value_recursive(parser, value, ancestors, 0);
}

int value_is_truthy(Value value)
{
    if (value.kind == VALUE_NULL) {
        return 0;
    }
    if (value.kind == VALUE_NUMBER) {
        return value.number != 0.0;
    }
    return 0;
}

List *create_list(Parser *parser, Token token)
{
    StringStorage *storage = parser->string_storage;
    List *list;

    if (storage->list_count == storage->list_capacity) {
        size_t capacity = storage->list_capacity == 0 ? 4 :
                          storage->list_capacity * 2;
        List **lists;
        if (capacity < storage->list_capacity ||
            capacity > (size_t)-1 / sizeof(*storage->lists)) {
            report_error(parser, token.line, token.column,
                         MESSAGE_OUT_OF_MEMORY_FOR_LIST);
            return NULL;
        }
        lists = (List **)realloc(storage->lists,
                                 capacity * sizeof(*lists));
        if (lists == NULL) {
            report_error(parser, token.line, token.column,
                         MESSAGE_OUT_OF_MEMORY_FOR_LIST);
            return NULL;
        }
        storage->lists = lists;
        storage->list_capacity = capacity;
    }
    list = (List *)calloc(1, sizeof(*list));
    if (list == NULL) {
        report_error(parser, token.line, token.column,
                     MESSAGE_OUT_OF_MEMORY_FOR_LIST);
        return NULL;
    }
    storage->lists[storage->list_count++] = list;
    return list;
}

int append_list_item(Parser *parser, List *list, Value value,
                            Token token)
{
    if (list->count == list->capacity) {
        size_t capacity = list->capacity == 0 ? 4 : list->capacity * 2;
        Value *items;
        if (capacity < list->capacity ||
            capacity > (size_t)-1 / sizeof(*list->items)) {
            report_error(parser, token.line, token.column,
                         MESSAGE_OUT_OF_MEMORY_FOR_LIST);
            return 0;
        }
        items = (Value *)realloc(list->items, capacity * sizeof(*items));
        if (items == NULL) {
            report_error(parser, token.line, token.column,
                         MESSAGE_OUT_OF_MEMORY_FOR_LIST);
            return 0;
        }
        list->items = items;
        list->capacity = capacity;
    }
    list->items[list->count++] = value;
    return 1;
}

static int insert_list_item(Parser *parser, List *list, size_t index,
                            Value value, Token token)
{
    if (list->count == list->capacity) {
        size_t capacity = list->capacity == 0 ? 4 : list->capacity * 2;
        Value *items;
        if (capacity < list->capacity ||
            capacity > (size_t)-1 / sizeof(*list->items)) {
            report_error(parser, token.line, token.column,
                         MESSAGE_OUT_OF_MEMORY_FOR_LIST);
            return 0;
        }
        items = (Value *)realloc(list->items, capacity * sizeof(*items));
        if (items == NULL) {
            report_error(parser, token.line, token.column,
                         MESSAGE_OUT_OF_MEMORY_FOR_LIST);
            return 0;
        }
        list->items = items;
        list->capacity = capacity;
    }
    if (index < list->count) {
        memmove(&list->items[index + 1], &list->items[index],
                (list->count - index) * sizeof(Value));
    }
    list->items[index] = value;
    list->count++;
    return 1;
}

int resolve_list_index(Parser *parser, Value list_value,
                              Value index_value, Token token, size_t *index)
{
    if (list_value.kind != VALUE_LIST) {
        report_error(parser, token.line, token.column,
                     MESSAGE_INDEXED_VALUE_NOT_LIST);
        return 0;
    }
    if (index_value.kind != VALUE_NUMBER ||
        index_value.number < 0.0 ||
        index_value.number >= (double)(size_t)-1 ||
        index_value.number != (double)(size_t)index_value.number) {
        report_error(parser, token.line, token.column,
                     MESSAGE_LIST_INDEX_MUST_BE_INTEGER);
        return 0;
    }
    *index = (size_t)index_value.number;
    if (*index >= list_value.list->count) {
        report_error(parser, token.line, token.column,
                     MESSAGE_LIST_INDEX_OUT_OF_RANGE);
        return 0;
    }
    return 1;
}

static int parse_try_catch(Parser *parser, int execute)
{
    advance_token(parser);
    int prev_in_try = parser->in_try;
    parser->in_try++;
    int try_had_error = 0;

    if (!parse_block(parser, execute)) {
        if (parser->error_caught) {
            try_had_error = 1;
            parser->error_caught = 0;
            parser->failed = 0;
        } else {
            parser->in_try = prev_in_try;
            return 0;
        }
    } else if (parser->error_caught) {
        try_had_error = 1;
        parser->error_caught = 0;
    }
    parser->in_try = prev_in_try;

    if (parser->current.kind != TOKEN_CATCH) {
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_CATCH_AFTER_TRY);
        return 0;
    }
    advance_token(parser);
    Token error_var;
    memset(&error_var, 0, sizeof(error_var));
    int has_var = 0;
    if (parser->current.kind == TOKEN_LEFT_PAREN) {
        advance_token(parser);
        if (parser->current.kind != TOKEN_IDENTIFIER) {
            report_error(parser, parser->current.line, parser->current.column,
                         MESSAGE_EXPECTED_PARAMETER);
            return 0;
        }
        error_var = parser->current;
        has_var = 1;
        advance_token(parser);
        if (parser->current.kind != TOKEN_RIGHT_PAREN) {
            report_error(parser, parser->current.line, parser->current.column,
                         MESSAGE_EXPECTED_RIGHT_PAREN);
            return 0;
        }
        advance_token(parser);
    }

    int catch_execute = execute && try_had_error;
    if (catch_execute && has_var) {
        const char *err_text = parser->last_error_message ? parser->last_error_message : "";
        size_t err_len = strlen(err_text);
        char *err_copy = (char *)malloc(err_len + 1);
        if (err_copy != NULL) {
            memcpy(err_copy, err_text, err_len + 1);
            if (store_owned_string(parser, error_var, err_copy)) {
                Value err_val = number_value(0.0);
                err_val.kind = VALUE_STRING;
                err_val.string_offset = 0;
                err_val.string_length = err_len;
                err_val.owned_string = err_copy;
                Variable *existing = find_variable(parser, error_var);
                if (existing != NULL) {
                    existing->value = err_val;
                } else {
                    declare_variable(parser, error_var, err_val);
                }
            }
        }
    }
    return parse_block(parser, catch_execute);
}

static int parse_statement(Parser *parser, int execute);

int parse_block(Parser *parser, int execute)
{
    if (parser->current.kind != TOKEN_LEFT_BRACE) {
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_BLOCK_OPEN);
        return 0;
    }
    advance_token(parser);
    while (!parser->failed &&
           parser->current.kind != TOKEN_RIGHT_BRACE &&
           parser->current.kind != TOKEN_EOF &&
           parser->current.kind != TOKEN_END) {
        parse_statement(parser, execute && !parser->returned &&
                                !parser->loop_broken && !parser->loop_continued &&
                                !parser->error_caught);
    }
    if (!parser->failed && parser->current.kind != TOKEN_RIGHT_BRACE) {
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_BLOCK_CLOSE);
        return 0;
    }
    if (!parser->failed) {
        advance_token(parser);
    }
    return !parser->failed;
}

static int parse_if_condition(Parser *parser, int execute, Token keyword)
{
    Value condition;
    int branch_taken;
    int branch_execute;

    if (parser->current.kind != TOKEN_LEFT_PAREN) {
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_IF_OPEN);
        return 0;
    }
    advance_token(parser);
    condition = parse_expression(parser, execute);
    if (parser->failed) {
        return 0;
    }
    if (parser->current.kind != TOKEN_RIGHT_PAREN) {
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_CONDITION_CLOSE);
        return 0;
    }
    if (condition.kind == VALUE_STRING) {
        report_runtime_error(parser, keyword,
                             MESSAGE_CONDITION_TYPE, execute);
    }
    branch_taken = value_is_truthy(condition);
    advance_token(parser);
    branch_execute = execute && branch_taken;
    if (!parse_block(parser, branch_execute)) {
        return 0;
    }

    if (parser->current.kind == TOKEN_ELSE_IF ||
        parser->current.kind == TOKEN_ELSE) {
        Token otherwise = parser->current;
        advance_token(parser);
        if (parser->current.kind == TOKEN_IF) {
            Token else_if = parser->current;
            advance_token(parser);
            return parse_if_condition(parser, execute && !branch_taken,
                                      else_if);
        }
        if (otherwise.kind == TOKEN_ELSE_IF) {
            return parse_if_condition(parser, execute && !branch_taken,
                                      otherwise);
        }
        return parse_block(parser, execute && !branch_taken);
    }
    return !parser->failed;
}

static int parse_while_loop(Parser *parser, int execute, Token keyword)
{
    Token condition_open = parser->current;
    parser->loop_depth++;

    for (;;) {
        Value condition;
        int body_execute;

        if (parser->current.kind != TOKEN_LEFT_PAREN) {
            report_error(parser, parser->current.line, parser->current.column,
                         MESSAGE_EXPECTED_WHILE_OPEN);
            parser->loop_depth--;
            return 0;
        }
        advance_token(parser);
        condition = parse_expression(parser, execute);
        if (parser->failed) {
            parser->loop_depth--;
            return 0;
        }
        if (parser->current.kind != TOKEN_RIGHT_PAREN) {
            report_error(parser, parser->current.line, parser->current.column,
                         MESSAGE_EXPECTED_CONDITION_CLOSE);
            parser->loop_depth--;
            return 0;
        }
        if (condition.kind == VALUE_STRING) {
            report_runtime_error(parser, keyword, MESSAGE_CONDITION_TYPE,
                                 execute);
            if (parser->failed) {
                parser->loop_depth--;
                return 0;
            }
        }

        body_execute = execute && value_is_truthy(condition);
        advance_token(parser);
        if (!parse_block(parser, body_execute)) {
            parser->loop_depth--;
            return 0;
        }
        if (parser->returned || parser->error_caught) {
            parser->loop_depth--;
            return 1;
        }
        if (parser->loop_broken) {
            parser->loop_broken = 0;
            parser->loop_depth--;
            return 1;
        }
        if (parser->loop_continued) {
            parser->loop_continued = 0;
        }
        if (!body_execute) {
            parser->loop_depth--;
            return 1;
        }

        parser->offset = condition_open.source_offset;
        parser->line = condition_open.line;
        parser->column = condition_open.column;
        parser->current = make_token(TOKEN_EOF, parser->line, parser->column);
        advance_token(parser);
    }
}

static int parse_for_loop(Parser *parser, int execute)
{
    Token variable;
    Token in_keyword;
    Token body_open;
    Value first;
    Value last = null_value();
    List *list = NULL;
    Dict *dict = NULL;
    size_t index;
    int is_range = 0;

    advance_token(parser);
    if (parser->current.kind != TOKEN_LEFT_PAREN) {
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_FOR_OPEN);
        return 0;
    }
    advance_token(parser);
    if (parser->current.kind != TOKEN_IDENTIFIER) {
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_FOR_VARIABLE);
        return 0;
    }
    variable = parser->current;
    advance_token(parser);
    if (parser->current.kind != TOKEN_IN) {
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_IN);
        return 0;
    }
    in_keyword = parser->current;
    advance_token(parser);
    first = parse_expression(parser, execute);
    if (parser->failed) {
        return 0;
    }
    if (parser->current.kind == TOKEN_RANGE) {
        is_range = 1;
        if (execute && first.kind != VALUE_NUMBER) {
            report_error(parser, in_keyword.line, in_keyword.column,
                         MESSAGE_RANGE_NUMBERS_REQUIRED);
            return 0;
        }
        advance_token(parser);
        if (parser->current.kind == TOKEN_RIGHT_PAREN) {
            report_error(parser, parser->current.line, parser->current.column,
                         MESSAGE_EXPECTED_RANGE_END);
            return 0;
        }
        last = parse_expression(parser, execute);
        if (parser->failed) {
            return 0;
        }
        if (execute &&
            (last.kind != VALUE_NUMBER ||
             first.number < -9007199254740991.0 ||
             first.number > 9007199254740991.0 ||
             last.number < -9007199254740991.0 ||
             last.number > 9007199254740991.0 ||
             first.number != (double)(long long)first.number ||
             last.number != (double)(long long)last.number)) {
            report_error(parser, in_keyword.line, in_keyword.column,
                         MESSAGE_RANGE_NUMBERS_REQUIRED);
            return 0;
        }
    } else if (execute) {
        if (first.kind == VALUE_DICT) {
            dict = first.dict;
        } else if (first.kind != VALUE_LIST) {
            report_error(parser, in_keyword.line, in_keyword.column,
                         MESSAGE_EXPECTED_LIST_FOR_LOOP);
            return 0;
        } else {
            list = first.list;
        }
    }
    if (parser->current.kind != TOKEN_RIGHT_PAREN) {
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_CONDITION_CLOSE);
        return 0;
    }
    advance_token(parser);
    if (parser->current.kind != TOKEN_LEFT_BRACE) {
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_BLOCK_OPEN);
        return 0;
    }
    body_open = parser->current;
    parser->loop_depth++;
    if (!parse_block(parser, 0)) {
        parser->loop_depth--;
        return 0;
    }
    if (!execute) {
        parser->loop_depth--;
        return 1;
    }

    if (is_range) {
        double current = first.number;
        while (!parser->failed && !parser->error_caught && current < last.number) {
            Value loop_value = number_value(current);
            Variable *existing;
            parser->returned = 0;
            existing = find_variable(parser, variable);
            if (existing != NULL) {
                existing->value = loop_value;
            } else if (!declare_variable(parser, variable, loop_value)) {
                parser->loop_depth--;
                return 0;
            }
            parser->offset = body_open.source_offset;
            parser->line = body_open.line;
            parser->column = body_open.column;
            parser->current = make_token(TOKEN_EOF, parser->line,
                                         parser->column);
            advance_token(parser);
            if (!parse_block(parser, 1) || parser->returned || parser->error_caught) {
                break;
            }
            if (parser->loop_broken) {
                parser->loop_broken = 0;
                break;
            }
            if (parser->loop_continued) {
                parser->loop_continued = 0;
            }
            current += 1.0;
        }
    } else if (dict != NULL) {
        for (index = 0; index < dict->count && !parser->failed && !parser->error_caught; index++) {
            Variable *existing;
            parser->returned = 0;
            Value key_val = number_value(0.0);
            char *k_copy = (char *)malloc(dict->entries[index].key_length + 1);
            if (k_copy == NULL) {
                parser->loop_depth--;
                report_error(parser, variable.line, variable.column, MESSAGE_OUT_OF_MEMORY);
                return 0;
            }
            memcpy(k_copy, dict->entries[index].key, dict->entries[index].key_length + 1);
            if (!store_owned_string(parser, variable, k_copy)) {
                parser->loop_depth--;
                return 0;
            }
            key_val.kind = VALUE_STRING;
            key_val.string_offset = 0;
            key_val.string_length = dict->entries[index].key_length;
            key_val.owned_string = k_copy;

            existing = find_variable(parser, variable);
            if (existing != NULL) {
                existing->value = key_val;
            } else if (!declare_variable(parser, variable, key_val)) {
                parser->loop_depth--;
                return 0;
            }
            parser->offset = body_open.source_offset;
            parser->line = body_open.line;
            parser->column = body_open.column;
            parser->current = make_token(TOKEN_EOF, parser->line,
                                         parser->column);
            advance_token(parser);
            if (!parse_block(parser, 1) || parser->returned || parser->error_caught) {
                break;
            }
            if (parser->loop_broken) {
                parser->loop_broken = 0;
                break;
            }
            if (parser->loop_continued) {
                parser->loop_continued = 0;
            }
        }
    } else {
        for (index = 0; index < list->count && !parser->failed && !parser->error_caught; index++) {
            Variable *existing;
            parser->returned = 0;
            existing = find_variable(parser, variable);
            if (existing != NULL) {
                existing->value = list->items[index];
            } else if (!declare_variable(parser, variable,
                                         list->items[index])) {
                parser->loop_depth--;
                return 0;
            }
            parser->offset = body_open.source_offset;
            parser->line = body_open.line;
            parser->column = body_open.column;
            parser->current = make_token(TOKEN_EOF, parser->line,
                                         parser->column);
            advance_token(parser);
            if (!parse_block(parser, 1) || parser->returned || parser->error_caught) {
                break;
            }
            if (parser->loop_broken) {
                parser->loop_broken = 0;
                break;
            }
            if (parser->loop_continued) {
                parser->loop_continued = 0;
            }
        }
    }
    parser->loop_depth--;
    return !parser->failed;
}

static int parse_diagnostic(Parser *parser, Token keyword, int execute)
{
    Token message;
    const char *label = keyword.kind == TOKEN_WARNING ? "warning" :
                        keyword.kind == TOKEN_FATAL_ERROR ? "fatal error" :
                        "error";
    if (parser->language == LANGUAGE_GUJARATI) {
        label = keyword.kind == TOKEN_WARNING ? "ચેતવણી" :
                keyword.kind == TOKEN_FATAL_ERROR ? "ઘાતક ભૂલ" : "ભૂલ";
    }
    advance_token(parser);
    if (parser->current.kind != TOKEN_STRING) {
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_QUOTED_MESSAGE);
        return 0;
    }
    message = parser->current;
    advance_token(parser);
    if (parser->current.kind != TOKEN_SEMICOLON) {
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_DIAGNOSTIC_SEMICOLON);
        return 0;
    }
    advance_token(parser);
    if (!execute || parser->failed) {
        return !parser->failed;
    }
    if (fprintf(stderr, "%s:%zu:%zu: %s: ", parser->filename,
                keyword.line, keyword.column, label) < 0 ||
        !write_string(parser, stderr, parser->source, message.string_offset,
                      message.string_length) ||
        fputc('\n', stderr) == EOF) {
        report_error(parser, keyword.line, keyword.column,
                     MESSAGE_WRITE_DIAGNOSTIC);
        return 0;
    }
    if (keyword.kind != TOKEN_WARNING) {
        parser->failed = 1;
        return 0;
    }
    return 1;
}

static int parse_import(Parser *parser, Token keyword, int execute)
{
    Value path = number_value(0.0);

    advance_token(parser);
    if (parser->current.kind != TOKEN_STRING) {
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_IMPORT_PATH);
        return 0;
    }
    path.kind = VALUE_STRING;
    path.string_offset = parser->current.string_offset;
    path.string_length = parser->current.string_length;
    path.string_source = parser->source;
    advance_token(parser);
    if (parser->current.kind != TOKEN_SEMICOLON) {
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_IMPORT_SEMICOLON);
        return 0;
    }
    advance_token(parser);
    if (execute && !import_module(parser, keyword, path)) {
        return 0;
    }
    return !parser->failed;
}

static int parse_variable_assignment(Parser *parser, Token name, int execute)
{
    Value value;
    Value indexed_value = number_value(0.0);
    List *target_list = NULL;
    Dict *target_dict = NULL;
    char *target_key = NULL;
    size_t list_index = 0;
    int indexed_assignment = 0;

    while (parser->current.kind == TOKEN_LEFT_BRACKET ||
           parser->current.kind == TOKEN_DOT) {
        if (parser->current.kind == TOKEN_LEFT_BRACKET) {
            Token bracket = parser->current;
            Value index_value;
            advance_token(parser);
            index_value = parse_expression(parser, execute);
            if (parser->failed) {
                free(target_key);
                return 0;
            }
            if (parser->current.kind != TOKEN_RIGHT_BRACKET) {
                report_error(parser, parser->current.line, parser->current.column,
                             MESSAGE_EXPECTED_LIST_INDEX);
                free(target_key);
                return 0;
            }
            if (execute) {
                if (!indexed_assignment) {
                    Variable *variable = find_variable(parser, name);
                    if (variable == NULL) {
                        report_error(parser, name.line, name.column,
                                     MESSAGE_UNDEFINED_VARIABLE);
                        free(target_key);
                        return 0;
                    }
                    indexed_value = variable->value;
                }
                if (indexed_value.kind == VALUE_DICT) {
                    if (index_value.kind != VALUE_STRING) {
                        report_error(parser, bracket.line, bracket.column,
                                     MESSAGE_EXPECTED_DICT_KEY_STRING);
                        free(target_key);
                        return 0;
                    }
                    target_dict = indexed_value.dict;
                    target_list = NULL;
                    free(target_key);
                    target_key = value_to_c_string(parser, index_value);
                    Value *existing = dict_get(target_dict, target_key, strlen(target_key));
                    indexed_value = existing ? *existing : null_value();
                } else if (indexed_value.kind == VALUE_LIST) {
                    target_dict = NULL;
                    free(target_key);
                    target_key = NULL;
                    if (!resolve_list_index(parser, indexed_value, index_value, bracket,
                                            &list_index)) {
                        return 0;
                    }
                    target_list = indexed_value.list;
                    indexed_value = target_list->items[list_index];
                } else {
                    report_error(parser, bracket.line, bracket.column,
                                 MESSAGE_INDEXED_VALUE_NOT_LIST);
                    free(target_key);
                    return 0;
                }
            }
            indexed_assignment = 1;
            advance_token(parser);
        } else if (parser->current.kind == TOKEN_DOT) {
            advance_token(parser);
            if (parser->current.kind != TOKEN_IDENTIFIER) {
                report_error(parser, parser->current.line, parser->current.column,
                             MESSAGE_EXPECTED_PROPERTY_NAME);
                free(target_key);
                return 0;
            }
            Token prop_token = parser->current;
            advance_token(parser);

            if (parser->current.kind == TOKEN_LEFT_PAREN) {
                advance_token(parser);
                Value *arguments = NULL;
                size_t argument_count = 0;
                size_t argument_capacity = 0;
                while (!parser->failed && parser->current.kind != TOKEN_RIGHT_PAREN) {
                    Value arg = parse_expression(parser, execute);
                    if (parser->failed) { free(arguments); free(target_key); return 0; }
                    if (argument_count == argument_capacity) {
                        size_t cap = argument_capacity == 0 ? 4 : argument_capacity * 2;
                        Value *new_args = (Value *)realloc(arguments, cap * sizeof(Value));
                        if (!new_args) { free(arguments); free(target_key); report_error(parser, prop_token.line, prop_token.column, MESSAGE_OUT_OF_MEMORY); return 0; }
                        arguments = new_args;
                        argument_capacity = cap;
                    }
                    arguments[argument_count++] = arg;
                    if (parser->current.kind == TOKEN_COMMA) advance_token(parser);
                    else break;
                }
                if (parser->current.kind != TOKEN_RIGHT_PAREN) {
                    free(arguments); free(target_key);
                    report_error(parser, parser->current.line, parser->current.column, MESSAGE_EXPECTED_RIGHT_PAREN);
                    return 0;
                }
                advance_token(parser);
                if (parser->current.kind != TOKEN_SEMICOLON) {
                    free(arguments); free(target_key);
                    report_error(parser, parser->current.line, parser->current.column, MESSAGE_EXPECTED_EXPRESSION_SEMICOLON);
                    return 0;
                }
                advance_token(parser);

                if (execute) {
                    if (!indexed_assignment) {
                        Variable *var = find_variable(parser, name);
                        if (var == NULL) { free(arguments); free(target_key); report_error(parser, name.line, name.column, MESSAGE_UNDEFINED_VARIABLE); return 0; }
                        indexed_value = var->value;
                    }
                    if (indexed_value.kind != VALUE_DICT) {
                        free(arguments); free(target_key);
                        report_error(parser, prop_token.line, prop_token.column, MESSAGE_EXPECTED_DICT_FOR_OPERATION);
                        return 0;
                    }
                    /* v2.8.0: Mandhan, Garvi & Samvad Statement Methods */
                    Value *v270_stmt_type = dict_get(indexed_value.dict, "__type__", 8);
                    if (v270_stmt_type != NULL && v270_stmt_type->kind == VALUE_STRING) {
                        char *mname = copy_string_range(parser->source + prop_token.string_offset, prop_token.string_length);
                        char *tname = value_to_c_string(parser, *v270_stmt_type);
                        int handled_v270 = 0;
                        if (tname && strcmp(tname, "mandhan_table") == 0) {
                            Value cols_val = gj_dict_get(indexed_value.dict, "columns");
                            List *cols_list = (cols_val.kind == VALUE_LIST) ? cols_val.list : NULL;
                            if (strcmp(mname, "id") == 0 || strcmp(mname, "ઓળખ") == 0) {
                                if (cols_list) {
                                    Dict *col = create_dict(parser, prop_token);
                                    gj_dict_set(parser, col, "name", gj_string(parser, prop_token, "id"), prop_token);
                                    gj_dict_set(parser, col, "type", gj_string(parser, prop_token, "id"), prop_token);
                                    gj_dict_set(parser, col, "primary", number_value(1.0), prop_token);
                                    append_list_item(parser, cols_list, gj_dict(col), prop_token);
                                }
                                handled_v270 = 1;
                            } else if (strcmp(mname, "string") == 0 || strcmp(mname, "શબ્દ") == 0) {
                                if (cols_list) {
                                    Dict *col = create_dict(parser, prop_token);
                                    char *cn = (argument_count > 0 && arguments[0].kind == VALUE_STRING) ? value_to_c_string(parser, arguments[0]) : copy_string("col");
                                    gj_dict_set(parser, col, "name", gj_string(parser, prop_token, cn ? cn : "col"), prop_token);
                                    gj_dict_set(parser, col, "type", gj_string(parser, prop_token, "string"), prop_token);
                                    gj_dict_set(parser, col, "unique", number_value(0.0), prop_token);
                                    gj_dict_set(parser, col, "nullable", number_value(0.0), prop_token);
                                    if (cn) free(cn);
                                    append_list_item(parser, cols_list, gj_dict(col), prop_token);
                                }
                                handled_v270 = 1;
                            } else if (strcmp(mname, "number") == 0 || strcmp(mname, "સંખ્યા") == 0 || strcmp(mname, "integer") == 0 || strcmp(mname, "પૂર્ણાંક") == 0) {
                                if (cols_list) {
                                    Dict *col = create_dict(parser, prop_token);
                                    char *cn = (argument_count > 0 && arguments[0].kind == VALUE_STRING) ? value_to_c_string(parser, arguments[0]) : copy_string("col");
                                    gj_dict_set(parser, col, "name", gj_string(parser, prop_token, cn ? cn : "col"), prop_token);
                                    gj_dict_set(parser, col, "type", gj_string(parser, prop_token, "number"), prop_token);
                                    gj_dict_set(parser, col, "unique", number_value(0.0), prop_token);
                                    gj_dict_set(parser, col, "nullable", number_value(0.0), prop_token);
                                    if (cn) free(cn);
                                    append_list_item(parser, cols_list, gj_dict(col), prop_token);
                                }
                                handled_v270 = 1;
                            } else if (strcmp(mname, "boolean") == 0 || strcmp(mname, "બુલિયન") == 0) {
                                if (cols_list) {
                                    Dict *col = create_dict(parser, prop_token);
                                    char *cn = (argument_count > 0 && arguments[0].kind == VALUE_STRING) ? value_to_c_string(parser, arguments[0]) : copy_string("col");
                                    gj_dict_set(parser, col, "name", gj_string(parser, prop_token, cn ? cn : "col"), prop_token);
                                    gj_dict_set(parser, col, "type", gj_string(parser, prop_token, "boolean"), prop_token);
                                    gj_dict_set(parser, col, "unique", number_value(0.0), prop_token);
                                    gj_dict_set(parser, col, "nullable", number_value(0.0), prop_token);
                                    if (cn) free(cn);
                                    append_list_item(parser, cols_list, gj_dict(col), prop_token);
                                }
                                handled_v270 = 1;
                            } else if (strcmp(mname, "json") == 0 || strcmp(mname, "જેસન") == 0) {
                                if (cols_list) {
                                    Dict *col = create_dict(parser, prop_token);
                                    char *cn = (argument_count > 0 && arguments[0].kind == VALUE_STRING) ? value_to_c_string(parser, arguments[0]) : copy_string("col");
                                    gj_dict_set(parser, col, "name", gj_string(parser, prop_token, cn ? cn : "col"), prop_token);
                                    gj_dict_set(parser, col, "type", gj_string(parser, prop_token, "json"), prop_token);
                                    gj_dict_set(parser, col, "unique", number_value(0.0), prop_token);
                                    gj_dict_set(parser, col, "nullable", number_value(0.0), prop_token);
                                    if (cn) free(cn);
                                    append_list_item(parser, cols_list, gj_dict(col), prop_token);
                                }
                                handled_v270 = 1;
                            } else if (strcmp(mname, "timestamps") == 0 || strcmp(mname, "સમયછાપ") == 0) {
                                if (cols_list) {
                                    Dict *col1 = create_dict(parser, prop_token);
                                    gj_dict_set(parser, col1, "name", gj_string(parser, prop_token, "created_at"), prop_token);
                                    gj_dict_set(parser, col1, "type", gj_string(parser, prop_token, "timestamp"), prop_token);
                                    append_list_item(parser, cols_list, gj_dict(col1), prop_token);
                                    Dict *col2 = create_dict(parser, prop_token);
                                    gj_dict_set(parser, col2, "name", gj_string(parser, prop_token, "updated_at"), prop_token);
                                    gj_dict_set(parser, col2, "type", gj_string(parser, prop_token, "timestamp"), prop_token);
                                    append_list_item(parser, cols_list, gj_dict(col2), prop_token);
                                }
                                handled_v270 = 1;
                            } else if (strcmp(mname, "unique") == 0 || strcmp(mname, "અનન્ય") == 0) {
                                if (cols_list && cols_list->count > 0) {
                                    Value last = cols_list->items[cols_list->count - 1];
                                    if (last.kind == VALUE_DICT) gj_dict_set(parser, last.dict, "unique", number_value(1.0), prop_token);
                                }
                                handled_v270 = 1;
                            } else if (strcmp(mname, "nullable") == 0 || strcmp(mname, "શૂન્યક્ષમ") == 0) {
                                if (cols_list && cols_list->count > 0) {
                                    Value last = cols_list->items[cols_list->count - 1];
                                    if (last.kind == VALUE_DICT) gj_dict_set(parser, last.dict, "nullable", number_value(1.0), prop_token);
                                }
                                handled_v270 = 1;
                            } else if (strcmp(mname, "default") == 0 || strcmp(mname, "મૂળભૂત") == 0) {
                                if (cols_list && cols_list->count > 0) {
                                    Value last = cols_list->items[cols_list->count - 1];
                                    if (last.kind == VALUE_DICT) gj_dict_set(parser, last.dict, "default", argument_count > 0 ? arguments[0] : null_value(), prop_token);
                                }
                                handled_v270 = 1;
                            }
                        } else if (tname && strcmp(tname, "garvi_app") == 0) {
                            if (strcmp(mname, "use") == 0 || strcmp(mname, "વાપરો") == 0) {
                                Value mws = gj_dict_get(indexed_value.dict, "middlewares");
                                if (mws.kind == VALUE_LIST && argument_count > 0) {
                                    append_list_item(parser, mws.list, arguments[0], prop_token);
                                }
                                handled_v270 = 1;
                            } else if (strcmp(mname, "get") == 0 || strcmp(mname, "મેળવો") == 0 ||
                                       strcmp(mname, "post") == 0 || strcmp(mname, "પોસ્ટ") == 0 ||
                                       strcmp(mname, "put") == 0 || strcmp(mname, "મૂકો") == 0 ||
                                       strcmp(mname, "delete") == 0 || strcmp(mname, "કાઢી_નાખો") == 0 ||
                                       strcmp(mname, "patch") == 0 || strcmp(mname, "પેચ") == 0) {
                                Value rts = gj_dict_get(indexed_value.dict, "routes");
                                if (rts.kind == VALUE_LIST) {
                                    Dict *route = create_dict(parser, prop_token);
                                    const char *verb = (strcmp(mname, "get") == 0 || strcmp(mname, "મેળવો") == 0) ? "GET" :
                                                       (strcmp(mname, "post") == 0 || strcmp(mname, "પોસ્ટ") == 0) ? "POST" :
                                                       (strcmp(mname, "put") == 0 || strcmp(mname, "મૂકો") == 0) ? "PUT" :
                                                       (strcmp(mname, "delete") == 0 || strcmp(mname, "કાઢી_નાખો") == 0) ? "DELETE" : "PATCH";
                                    gj_dict_set(parser, route, "method", gj_string(parser, prop_token, verb), prop_token);
                                    gj_dict_set(parser, route, "path", argument_count > 0 ? arguments[0] : gj_string(parser, prop_token, "/"), prop_token);
                                    gj_dict_set(parser, route, "handler", argument_count > 1 ? arguments[1] : null_value(), prop_token);
                                    append_list_item(parser, rts.list, gj_dict(route), prop_token);
                                }
                                handled_v270 = 1;
                            } else if (strcmp(mname, "group") == 0 || strcmp(mname, "જૂથ") == 0) {
                                Function *fn = resolve_callee_function(parser, argument_count > 1 ? arguments[1] : null_value());
                                if (fn) {
                                    call_function(parser, *fn, &indexed_value);
                                }
                                handled_v270 = 1;
                            } else if (strcmp(mname, "listen") == 0 || strcmp(mname, "સાંભળો") == 0) {
                                gj_dict_set(parser, indexed_value.dict, "port", argument_count > 0 ? arguments[0] : number_value(5000.0), prop_token);
                                gj_dict_set(parser, indexed_value.dict, "listening", number_value(1.0), prop_token);
                                handled_v270 = 1;
                            }
                        } else if (tname && strcmp(tname, "samvad_model") == 0) {
                            if (strcmp(mname, "stream") == 0 || strcmp(mname, "પ્રવાહ") == 0) {
                                samvad_stream_helper(parser, prop_token, indexed_value, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value());
                                handled_v270 = 1;
                            } else if (strcmp(mname, "chat") == 0 || strcmp(mname, "વાતચીત") == 0) {
                                samvad_chat_helper(parser, prop_token, indexed_value, argument_count > 0 ? arguments[0] : null_value());
                                handled_v270 = 1;
                            } else if (strcmp(mname, "tool") == 0 || strcmp(mname, "સાધન") == 0) {
                                samvad_tool_register_helper(parser, prop_token, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value(), argument_count > 2 ? arguments[2] : null_value());
                                handled_v270 = 1;
                            }
                        } else if (tname && strcmp(tname, "tarang_client") == 0) {
                            if (strcmp(mname, "send") == 0 || strcmp(mname, "મોકલો") == 0) {
                                tarang_ws_send_helper(parser, prop_token, indexed_value, argument_count > 0 ? arguments[0] : null_value());
                                handled_v270 = 1;
                            } else if (strcmp(mname, "join") == 0 || strcmp(mname, "જોડાવો") == 0) {
                                tarang_room_join_helper(parser, prop_token, indexed_value, argument_count > 0 ? arguments[0] : null_value());
                                handled_v270 = 1;
                            } else if (strcmp(mname, "leave") == 0 || strcmp(mname, "છોડો") == 0) {
                                tarang_room_leave_helper(parser, prop_token, indexed_value, argument_count > 0 ? arguments[0] : null_value());
                                handled_v270 = 1;
                            }
                        } else if (tname && strcmp(tname, "tarang_server") == 0) {
                            if (strcmp(mname, "broadcast") == 0 || strcmp(mname, "પ્રસારણ") == 0) {
                                tarang_ws_broadcast_helper(parser, prop_token, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value());
                                handled_v270 = 1;
                            }
                        } else if (tname && strcmp(tname, "pravah_producer") == 0) {
                            if (strcmp(mname, "send") == 0 || strcmp(mname, "મોકલો") == 0) {
                                pravah_send_helper(parser, prop_token, indexed_value, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value(), argument_count > 2 ? arguments[2] : null_value());
                                handled_v270 = 1;
                            }
                        } else if (tname && strcmp(tname, "pravah_consumer") == 0) {
                            if (strcmp(mname, "commit") == 0 || strcmp(mname, "સ્વીકાર") == 0) {
                                pravah_commit_helper(parser, prop_token, indexed_value);
                                handled_v270 = 1;
                            }
                        } else if (tname && strcmp(tname, "shilp_scene") == 0) {
                            if (strcmp(mname, "draw_path") == 0 || strcmp(mname, "માર્ગ") == 0) {
                                shilp_draw_path_helper(parser, prop_token, indexed_value, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value());
                                handled_v270 = 1;
                            } else if (strcmp(mname, "draw_text") == 0 || strcmp(mname, "લખાણ") == 0) {
                                shilp_draw_text_helper(parser, prop_token, indexed_value, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value(), argument_count > 2 ? arguments[2] : null_value(), argument_count > 3 ? arguments[3] : null_value());
                                handled_v270 = 1;
                            }
                        } else if (tname && strcmp(tname, "vidyut_cluster") == 0) {
                            if (strcmp(mname, "acquire_lock") == 0 || strcmp(mname, "તાળું_મેળવો") == 0) {
                                vidyut_dlock_acquire_helper(parser, prop_token, indexed_value, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : number_value(5000.0));
                                handled_v270 = 1;
                            } else if (strcmp(mname, "release_lock") == 0 || strcmp(mname, "તાળું_છોડો") == 0) {
                                vidyut_dlock_release_helper(parser, prop_token, indexed_value, argument_count > 0 ? arguments[0] : null_value());
                                handled_v270 = 1;
                            }
                        } else if (tname && strcmp(tname, "vidyut_actor") == 0) {
                            if (strcmp(mname, "send") == 0 || strcmp(mname, "સંદેશ") == 0) {
                                vidyut_actor_send_helper(parser, prop_token, indexed_value, argument_count > 0 ? arguments[0] : null_value());
                                handled_v270 = 1;
                            }
                        } else if (tname && strcmp(tname, "yantra_vdb") == 0) {
                            if (strcmp(mname, "insert") == 0 || strcmp(mname, "દાખલ") == 0) {
                                yantra_insert_helper(parser, prop_token, indexed_value, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value(), argument_count > 2 ? arguments[2] : null_value());
                                handled_v270 = 1;
                            }
                        } else if (tname && strcmp(tname, "cloud_edge") == 0) {
                            if (strcmp(mname, "kv") == 0 || strcmp(mname, "કેવી") == 0) {
                                cloud_edge_kv_helper(parser, prop_token, indexed_value, argument_count > 0 ? arguments[0] : null_value(), argument_count > 1 ? arguments[1] : null_value());
                                handled_v270 = 1;
                            }
                        } else if (tname && strcmp(tname, "swaroop_actor") == 0) {
                            if (strcmp(mname, "send") == 0 || strcmp(mname, "મોકલો") == 0) {
                                swaroop_actor_send_helper(parser, prop_token, indexed_value, argument_count > 0 ? arguments[0] : null_value());
                                handled_v270 = 1;
                            }
                        } else if (tname && strcmp(tname, "raft_cluster") == 0) {
                            if (strcmp(mname, "append") == 0 || strcmp(mname, "ઉમેરો") == 0) {
                                raft_log_append_helper(parser, prop_token, indexed_value, argument_count > 0 ? arguments[0] : null_value());
                                handled_v270 = 1;
                            }
                        }
                        if (tname) free(tname);
                        if (mname) free(mname);
                        if (handled_v270) {
                            free(arguments);
                            free(target_key);
                            return !parser->failed;
                        }
                    }
                    Value *varg_val = dict_get(indexed_value.dict, "__varg__", 8);
                    if (varg_val == NULL || varg_val->kind != VALUE_STRING) {
                        free(arguments); free(target_key);
                        report_error(parser, prop_token.line, prop_token.column, MESSAGE_UNDEFINED_CLASS);
                        return 0;
                    }
                    char *cname = value_to_c_string(parser, *varg_val);
                    Class *cls = find_class_by_name(parser, cname, strlen(cname));
                    free(cname);
                    if (cls == NULL) {
                        free(arguments); free(target_key);
                        report_error(parser, prop_token.line, prop_token.column, MESSAGE_UNDEFINED_CLASS);
                        return 0;
                    }
                    Function *method = find_class_method(parser, cls, prop_token);
                    if (method == NULL) {
                        free(arguments); free(target_key);
                        report_error(parser, prop_token.line, prop_token.column, MESSAGE_UNDEFINED_FUNCTION);
                        return 0;
                    }
                    call_method(parser, *method, indexed_value, arguments, argument_count, prop_token);
                    free(arguments);
                } else {
                    free(arguments);
                }
                free(target_key);
                return !parser->failed;
            }

            if (execute) {
                if (!indexed_assignment) {
                    Variable *variable = find_variable(parser, name);
                    if (variable == NULL) {
                        report_error(parser, name.line, name.column, MESSAGE_UNDEFINED_VARIABLE);
                        free(target_key);
                        return 0;
                    }
                    indexed_value = variable->value;
                }
                if (indexed_value.kind != VALUE_DICT) {
                    report_error(parser, prop_token.line, prop_token.column, MESSAGE_EXPECTED_DICT_FOR_OPERATION);
                    free(target_key);
                    return 0;
                }
                target_dict = indexed_value.dict;
                target_list = NULL;
                free(target_key);
                target_key = copy_token_string(parser, prop_token);
                Value *existing = dict_get(target_dict, target_key, strlen(target_key));
                indexed_value = existing ? *existing : null_value();
            }
            indexed_assignment = 1;
        }
    }

    Token assign_op = parser->current;
    if (assign_op.kind != TOKEN_EQUAL &&
        assign_op.kind != TOKEN_PLUS_EQUAL &&
        assign_op.kind != TOKEN_MINUS_EQUAL &&
        assign_op.kind != TOKEN_STAR_EQUAL &&
        assign_op.kind != TOKEN_SLASH_EQUAL &&
        assign_op.kind != TOKEN_PERCENT_EQUAL) {
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_ASSIGNMENT);
        free(target_key);
        return 0;
    }
    Value cur_val = number_value(0.0);
    if (execute && assign_op.kind != TOKEN_EQUAL) {
        if (indexed_assignment) {
            cur_val = indexed_value;
        } else {
            Variable *var = find_variable(parser, name);
            if (var == NULL) {
                report_error(parser, name.line, name.column, MESSAGE_UNDEFINED_VARIABLE);
                free(target_key);
                return 0;
            }
            cur_val = var->value;
        }
    }
    advance_token(parser);
    value = parse_expression(parser, execute);
    if (parser->failed) {
        free(target_key);
        return 0;
    }
    if (parser->current.kind != TOKEN_SEMICOLON) {
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_EXPRESSION_SEMICOLON);
        free(target_key);
        return 0;
    }
    if (execute) {
        if (assign_op.kind == TOKEN_PLUS_EQUAL) {
            if (cur_val.kind == VALUE_STRING && value.kind == VALUE_STRING) {
                char *s1 = value_to_c_string(parser, cur_val);
                char *s2 = value_to_c_string(parser, value);
                if (s1 && s2) {
                    size_t l1 = strlen(s1);
                    size_t l2 = strlen(s2);
                    char *cat = (char *)malloc(l1 + l2 + 1);
                    if (cat) {
                        memcpy(cat, s1, l1);
                        memcpy(cat + l1, s2, l2);
                        cat[l1 + l2] = '\0';
                        value = make_owned_string_value(parser, assign_op, cat, l1 + l2);
                    }
                }
                free(s1);
                free(s2);
            } else if (cur_val.kind == VALUE_NUMBER && value.kind == VALUE_NUMBER) {
                value = number_value(cur_val.number + value.number);
            } else {
                report_runtime_error(parser, assign_op, MESSAGE_ARITHMETIC_NUMBERS_REQUIRED, execute);
                free(target_key);
                return 0;
            }
        } else if (assign_op.kind == TOKEN_MINUS_EQUAL) {
            if (cur_val.kind == VALUE_NUMBER && value.kind == VALUE_NUMBER) {
                value = number_value(cur_val.number - value.number);
            } else {
                report_runtime_error(parser, assign_op, MESSAGE_ARITHMETIC_NUMBERS_REQUIRED, execute);
                free(target_key);
                return 0;
            }
        } else if (assign_op.kind == TOKEN_STAR_EQUAL) {
            if (cur_val.kind == VALUE_NUMBER && value.kind == VALUE_NUMBER) {
                value = number_value(cur_val.number * value.number);
            } else {
                report_runtime_error(parser, assign_op, MESSAGE_ARITHMETIC_NUMBERS_REQUIRED, execute);
                free(target_key);
                return 0;
            }
        } else if (assign_op.kind == TOKEN_SLASH_EQUAL) {
            if (cur_val.kind == VALUE_NUMBER && value.kind == VALUE_NUMBER) {
                if (value.number == 0.0) {
                    report_runtime_error(parser, assign_op, MESSAGE_DIVISION_BY_ZERO, execute);
                    free(target_key);
                    return 0;
                }
                value = number_value(cur_val.number / value.number);
            } else {
                report_runtime_error(parser, assign_op, MESSAGE_ARITHMETIC_NUMBERS_REQUIRED, execute);
                free(target_key);
                return 0;
            }
        } else if (assign_op.kind == TOKEN_PERCENT_EQUAL) {
            if (cur_val.kind == VALUE_NUMBER && value.kind == VALUE_NUMBER) {
                if (value.number == 0.0) {
                    report_runtime_error(parser, assign_op, MESSAGE_DIVISION_BY_ZERO, execute);
                    free(target_key);
                    return 0;
                }
                value = number_value(fmod(cur_val.number, value.number));
            } else {
                report_runtime_error(parser, assign_op, MESSAGE_ARITHMETIC_NUMBERS_REQUIRED, execute);
                free(target_key);
                return 0;
            }
        }

        if (indexed_assignment) {
            if (target_dict != NULL && target_key != NULL) {
                dict_set(parser, target_dict, target_key, strlen(target_key), value, name);
            } else if (target_list != NULL) {
                target_list->items[list_index] = value;
            }
        } else if (find_variable(parser, name) != NULL) {
            if (!assign_variable(parser, name, value)) {
                free(target_key);
                return 0;
            }
        } else if (!declare_variable(parser, name, value)) {
            free(target_key);
            return 0;
        }
    }
    free(target_key);
    advance_token(parser);
    return !parser->failed;
}

static int parse_const_declaration(Parser *parser, int execute)
{
    Token const_token = parser->current;
    Token name;
    Value value = null_value();
    advance_token(parser);
    if (parser->current.kind != TOKEN_IDENTIFIER) {
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_PARAMETER);
        return 0;
    }
    name = parser->current;
    advance_token(parser);
    if (parser->current.kind != TOKEN_EQUAL) {
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_ASSIGNMENT);
        return 0;
    }
    advance_token(parser);
    value = parse_expression(parser, execute);
    if (parser->failed) {
        return 0;
    }
    if (parser->current.kind != TOKEN_SEMICOLON) {
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_EXPRESSION_SEMICOLON);
        return 0;
    }
    advance_token(parser);
    if (execute) {
        size_t i;
        Environment *env = parser->environment;
        for (i = 0; i < env->variable_count; i++) {
            if (env->variables[i].name_length == name.string_length &&
                memcmp(env->variables[i].name, parser->source + name.string_offset, name.string_length) == 0) {
                report_error(parser, const_token.line, const_token.column,
                             MESSAGE_VARIABLE_ALREADY_DECLARED);
                return 0;
            }
        }
        if (!declare_variable_ex(parser, name, value, 1)) {
            return 0;
        }
    }
    return 1;
}

static int register_function(Parser *parser, Token name, Token *parameters,
                             size_t parameter_count, Token body_open)
{
    Function *existing = find_function(parser, name);
    FunctionTable *table = parser->function_table;
    Function *functions;
    char *function_name;
    size_t capacity;

    if (existing != NULL) {
        free(parameters);
        if (existing->source == parser->source &&
            existing->declaration_offset == name.source_offset) {
            return 1;
        }
        report_error(parser, name.line, name.column,
                     MESSAGE_DUPLICATE_FUNCTION);
        return 0;
    }
    if (name.string_length == (size_t)-1) {
        free(parameters);
        report_error(parser, name.line, name.column,
                     MESSAGE_OUT_OF_MEMORY_FOR_FUNCTION);
        return 0;
    }
    function_name = (char *)malloc(name.string_length + 1);
    if (function_name == NULL) {
        free(parameters);
        report_error(parser, name.line, name.column,
                     MESSAGE_OUT_OF_MEMORY_FOR_FUNCTION);
        return 0;
    }
    memcpy(function_name, parser->source + name.string_offset,
           name.string_length);
    function_name[name.string_length] = '\0';
    if (table->count == table->capacity) {
        if (table->capacity == 0) {
            capacity = 8;
        } else {
            if (table->capacity > (size_t)-1 / 2 / sizeof(*table->items)) {
                free(parameters);
                free(function_name);
                report_error(parser, name.line, name.column,
                             MESSAGE_OUT_OF_MEMORY_FOR_FUNCTION);
                return 0;
            }
            capacity = table->capacity * 2;
        }
        functions = (Function *)realloc(table->items,
                                        capacity * sizeof(*functions));
        if (functions == NULL) {
            free(parameters);
            free(function_name);
            report_error(parser, name.line, name.column,
                         MESSAGE_OUT_OF_MEMORY_FOR_FUNCTION);
            return 0;
        }
        table->items = functions;
        table->capacity = capacity;
    }
    table->items[table->count].name = function_name;
    table->items[table->count].name_length =
        name.string_length;
    table->items[table->count].declaration_offset =
        name.source_offset;
    table->items[table->count].source = parser->source;
    table->items[table->count].filename = parser->filename;
    table->items[table->count].parameters = parameters;
    table->items[table->count].parameter_count =
        parameter_count;
    table->items[table->count].body_open = body_open;
    table->count++;
    return 1;
}

static int parse_function_declaration(Parser *parser, int execute)
{
    Token name;
    Token *parameters = NULL;
    size_t parameter_count = 0;
    size_t parameter_capacity = 0;
    Token body_open;
    size_t brace_depth = 0;

    advance_token(parser);
    if (parser->current.kind != TOKEN_IDENTIFIER) {
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_FUNCTION_NAME);
        return 0;
    }
    name = parser->current;
    if (is_builtin_function_name(parser, name)) {
        report_error(parser, name.line, name.column,
                     MESSAGE_RESERVED_FUNCTION_NAME);
        return 0;
    }
    advance_token(parser);
    if (parser->current.kind != TOKEN_LEFT_PAREN) {
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_FUNCTION_OPEN);
        return 0;
    }
    advance_token(parser);
    while (!parser->failed &&
           parser->current.kind != TOKEN_RIGHT_PAREN) {
        size_t index;
        Token parameter;
        if (parser->current.kind != TOKEN_IDENTIFIER) {
            free(parameters);
            report_error(parser, parser->current.line, parser->current.column,
                         MESSAGE_EXPECTED_PARAMETER);
            return 0;
        }
        parameter = parser->current;
        for (index = 0; index < parameter_count; index++) {
            if (parameters[index].string_length == parameter.string_length &&
                memcmp(parser->source + parameters[index].string_offset,
                       parser->source + parameter.string_offset,
                       parameter.string_length) == 0) {
                free(parameters);
                report_error(parser, parameter.line, parameter.column,
                             MESSAGE_DUPLICATE_PARAMETER);
                return 0;
            }
        }
        if (parameter_count == parameter_capacity) {
            size_t capacity = parameter_capacity == 0 ? 4 :
                              parameter_capacity * 2;
            Token *new_parameters;
            if (capacity < parameter_capacity ||
                capacity > (size_t)-1 / sizeof(*parameters)) {
                free(parameters);
                report_error(parser, parameter.line, parameter.column,
                             MESSAGE_OUT_OF_MEMORY_FOR_FUNCTION);
                return 0;
            }
            new_parameters = (Token *)realloc(
                parameters, capacity * sizeof(*parameters));
            if (new_parameters == NULL) {
                free(parameters);
                report_error(parser, parameter.line, parameter.column,
                             MESSAGE_OUT_OF_MEMORY_FOR_FUNCTION);
                return 0;
            }
            parameters = new_parameters;
            parameter_capacity = capacity;
        }
        parameters[parameter_count++] = parameter;
        advance_token(parser);
        if (parser->current.kind != TOKEN_COMMA) {
            break;
        }
        advance_token(parser);
        if (parser->current.kind == TOKEN_RIGHT_PAREN) {
            free(parameters);
            report_error(parser, parser->current.line, parser->current.column,
                         MESSAGE_EXPECTED_PARAMETER);
            return 0;
        }
    }
    if (parser->failed) {
        free(parameters);
        return 0;
    }
    if (parser->current.kind != TOKEN_RIGHT_PAREN) {
        free(parameters);
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_FUNCTION_CLOSE);
        return 0;
    }
    advance_token(parser);
    if (parser->current.kind != TOKEN_LEFT_BRACE) {
        free(parameters);
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_FUNCTION_BODY);
        return 0;
    }
    body_open = parser->current;
    while (!parser->failed && parser->current.kind != TOKEN_EOF &&
           parser->current.kind != TOKEN_END) {
        if (parser->current.kind == TOKEN_LEFT_BRACE) {
            brace_depth++;
        } else if (parser->current.kind == TOKEN_RIGHT_BRACE) {
            brace_depth--;
            if (brace_depth == 0) {
                advance_token(parser);
                break;
            }
        }
        advance_token(parser);
    }
    if (parser->failed) {
        free(parameters);
        return 0;
    }
    if (brace_depth != 0) {
        free(parameters);
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_BLOCK_CLOSE);
        return 0;
    }
    if (execute) {
        return register_function(parser, name, parameters, parameter_count,
                                 body_open);
    }
    free(parameters);
    return 1;
}

static int parse_class_declaration(Parser *parser, int execute)
{
    advance_token(parser);
    if (parser->current.kind != TOKEN_IDENTIFIER) {
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_CLASS_NAME);
        return 0;
    }
    Token class_name = parser->current;
    advance_token(parser);

    Token parent_name;
    memset(&parent_name, 0, sizeof(parent_name));
    if (parser->current.kind == TOKEN_EXTENDS) {
        advance_token(parser);
        if (parser->current.kind != TOKEN_IDENTIFIER) {
            report_error(parser, parser->current.line, parser->current.column,
                         MESSAGE_EXPECTED_CLASS_NAME);
            return 0;
        }
        parent_name = parser->current;
        advance_token(parser);
    }

    if (parser->current.kind != TOKEN_LEFT_BRACE) {
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_BLOCK_OPEN);
        return 0;
    }
    advance_token(parser);

    Class cls;
    memset(&cls, 0, sizeof(cls));
    cls.name = (char *)malloc(class_name.string_length + 1);
    if (!cls.name) {
        report_error(parser, class_name.line, class_name.column,
                     MESSAGE_OUT_OF_MEMORY_FOR_FUNCTION);
        return 0;
    }
    memcpy(cls.name, parser->source + class_name.string_offset, class_name.string_length);
    cls.name[class_name.string_length] = '\0';
    cls.name_length = class_name.string_length;

    if (parent_name.string_length > 0) {
        cls.parent_name = (char *)malloc(parent_name.string_length + 1);
        if (cls.parent_name) {
            memcpy(cls.parent_name, parser->source + parent_name.string_offset, parent_name.string_length);
            cls.parent_name[parent_name.string_length] = '\0';
            cls.parent_length = parent_name.string_length;
        }
    }

    while (!parser->failed && parser->current.kind != TOKEN_RIGHT_BRACE && parser->current.kind != TOKEN_EOF) {
        if (parser->current.kind == TOKEN_SEMICOLON) {
            advance_token(parser);
            continue;
        }
        if (parser->current.kind == TOKEN_CONSTRUCTOR) {
            advance_token(parser);
            if (parser->current.kind != TOKEN_LEFT_PAREN) {
                report_error(parser, parser->current.line, parser->current.column,
                             MESSAGE_EXPECTED_FUNCTION_OPEN);
                return 0;
            }
            advance_token(parser);

            Token *parameters = NULL;
            size_t parameter_count = 0;
            size_t parameter_capacity = 0;
            while (!parser->failed && parser->current.kind != TOKEN_RIGHT_PAREN) {
                if (parser->current.kind != TOKEN_IDENTIFIER) {
                    free(parameters);
                    report_error(parser, parser->current.line, parser->current.column,
                                 MESSAGE_EXPECTED_PARAMETER);
                    return 0;
                }
                Token parameter = parser->current;
                if (parameter_count == parameter_capacity) {
                    size_t cap = parameter_capacity == 0 ? 4 : parameter_capacity * 2;
                    Token *new_params = (Token *)realloc(parameters, cap * sizeof(Token));
                    if (!new_params) {
                        free(parameters);
                        report_error(parser, parameter.line, parameter.column, MESSAGE_OUT_OF_MEMORY_FOR_FUNCTION);
                        return 0;
                    }
                    parameters = new_params;
                    parameter_capacity = cap;
                }
                parameters[parameter_count++] = parameter;
                advance_token(parser);
                if (parser->current.kind != TOKEN_COMMA) break;
                advance_token(parser);
                if (parser->current.kind == TOKEN_RIGHT_PAREN) {
                    free(parameters);
                    report_error(parser, parser->current.line, parser->current.column, MESSAGE_EXPECTED_PARAMETER);
                    return 0;
                }
            }
            if (parser->current.kind != TOKEN_RIGHT_PAREN) {
                free(parameters);
                report_error(parser, parser->current.line, parser->current.column, MESSAGE_EXPECTED_FUNCTION_CLOSE);
                return 0;
            }
            advance_token(parser);
            if (parser->current.kind != TOKEN_LEFT_BRACE) {
                free(parameters);
                report_error(parser, parser->current.line, parser->current.column, MESSAGE_EXPECTED_FUNCTION_BODY);
                return 0;
            }
            Token body_open = parser->current;
            size_t brace_depth = 0;
            while (!parser->failed && parser->current.kind != TOKEN_EOF && parser->current.kind != TOKEN_END) {
                if (parser->current.kind == TOKEN_LEFT_BRACE) {
                    brace_depth++;
                } else if (parser->current.kind == TOKEN_RIGHT_BRACE) {
                    brace_depth--;
                    if (brace_depth == 0) {
                        advance_token(parser);
                        break;
                    }
                }
                advance_token(parser);
            }
            if (execute) {
                Function *ctor = (Function *)malloc(sizeof(Function));
                if (ctor) {
                    ctor->name = copy_string("rachna");
                    ctor->name_length = 6;
                    ctor->declaration_offset = class_name.source_offset;
                    ctor->source = parser->source;
                    ctor->filename = parser->filename;
                    ctor->parameters = parameters;
                    ctor->parameter_count = parameter_count;
                    ctor->body_open = body_open;
                    cls.constructor = ctor;
                }
            } else {
                free(parameters);
            }
            continue;
        }

        if (parser->current.kind == TOKEN_FUNCTION || parser->current.kind == TOKEN_IDENTIFIER) {
            if (parser->current.kind == TOKEN_FUNCTION) {
                advance_token(parser);
            }
            if (parser->current.kind != TOKEN_IDENTIFIER) {
                report_error(parser, parser->current.line, parser->current.column,
                             MESSAGE_EXPECTED_FUNCTION_NAME);
                return 0;
            }
            Token method_name = parser->current;
            advance_token(parser);
            if (parser->current.kind != TOKEN_LEFT_PAREN) {
                report_error(parser, parser->current.line, parser->current.column,
                             MESSAGE_EXPECTED_FUNCTION_OPEN);
                return 0;
            }
            advance_token(parser);

            Token *parameters = NULL;
            size_t parameter_count = 0;
            size_t parameter_capacity = 0;
            while (!parser->failed && parser->current.kind != TOKEN_RIGHT_PAREN) {
                if (parser->current.kind != TOKEN_IDENTIFIER) {
                    free(parameters);
                    report_error(parser, parser->current.line, parser->current.column,
                                 MESSAGE_EXPECTED_PARAMETER);
                    return 0;
                }
                Token parameter = parser->current;
                if (parameter_count == parameter_capacity) {
                    size_t cap = parameter_capacity == 0 ? 4 : parameter_capacity * 2;
                    Token *new_params = (Token *)realloc(parameters, cap * sizeof(Token));
                    if (!new_params) {
                        free(parameters);
                        report_error(parser, parameter.line, parameter.column, MESSAGE_OUT_OF_MEMORY_FOR_FUNCTION);
                        return 0;
                    }
                    parameters = new_params;
                    parameter_capacity = cap;
                }
                parameters[parameter_count++] = parameter;
                advance_token(parser);
                if (parser->current.kind != TOKEN_COMMA) break;
                advance_token(parser);
                if (parser->current.kind == TOKEN_RIGHT_PAREN) {
                    free(parameters);
                    report_error(parser, parser->current.line, parser->current.column, MESSAGE_EXPECTED_PARAMETER);
                    return 0;
                }
            }
            if (parser->current.kind != TOKEN_RIGHT_PAREN) {
                free(parameters);
                report_error(parser, parser->current.line, parser->current.column, MESSAGE_EXPECTED_FUNCTION_CLOSE);
                return 0;
            }
            advance_token(parser);
            if (parser->current.kind != TOKEN_LEFT_BRACE) {
                free(parameters);
                report_error(parser, parser->current.line, parser->current.column, MESSAGE_EXPECTED_FUNCTION_BODY);
                return 0;
            }
            Token body_open = parser->current;
            size_t brace_depth = 0;
            while (!parser->failed && parser->current.kind != TOKEN_EOF && parser->current.kind != TOKEN_END) {
                if (parser->current.kind == TOKEN_LEFT_BRACE) {
                    brace_depth++;
                } else if (parser->current.kind == TOKEN_RIGHT_BRACE) {
                    brace_depth--;
                    if (brace_depth == 0) {
                        advance_token(parser);
                        break;
                    }
                }
                advance_token(parser);
            }
            if (execute) {
                if (cls.methods.count == cls.methods.capacity) {
                    size_t cap = cls.methods.capacity == 0 ? 4 : cls.methods.capacity * 2;
                    Function *new_methods = (Function *)realloc(cls.methods.items, cap * sizeof(Function));
                    if (new_methods) {
                        cls.methods.items = new_methods;
                        cls.methods.capacity = cap;
                    }
                }
                if (cls.methods.count < cls.methods.capacity) {
                    Function *fn = &cls.methods.items[cls.methods.count++];
                    fn->name = (char *)malloc(method_name.string_length + 1);
                    if (fn->name) {
                        memcpy(fn->name, parser->source + method_name.string_offset, method_name.string_length);
                        fn->name[method_name.string_length] = '\0';
                    }
                    fn->name_length = method_name.string_length;
                    fn->declaration_offset = method_name.source_offset;
                    fn->source = parser->source;
                    fn->filename = parser->filename;
                    fn->parameters = parameters;
                    fn->parameter_count = parameter_count;
                    fn->body_open = body_open;
                } else {
                    free(parameters);
                }
            } else {
                free(parameters);
            }
            continue;
        }

        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_UNEXPECTED_CHARACTER);
        return 0;
    }

    if (parser->current.kind == TOKEN_RIGHT_BRACE) {
        advance_token(parser);
    }

    if (execute && parser->class_table != NULL) {
        ClassTable *table = parser->class_table;
        if (table->count == table->capacity) {
            size_t cap = table->capacity == 0 ? 4 : table->capacity * 2;
            Class *new_items = (Class *)realloc(table->items, cap * sizeof(Class));
            if (new_items) {
                table->items = new_items;
                table->capacity = cap;
            }
        }
        if (table->count < table->capacity) {
            table->items[table->count++] = cls;
        }
    } else if (!execute) {
        free(cls.name);
        if (cls.parent_name) free(cls.parent_name);
        if (cls.constructor) {
            free(cls.constructor->name);
            free(cls.constructor->parameters);
            free(cls.constructor);
        }
        for (size_t m = 0; m < cls.methods.count; m++) {
            free(cls.methods.items[m].name);
            free(cls.methods.items[m].parameters);
        }
        free(cls.methods.items);
    }
    return !parser->failed;
}

static int parse_return_statement(Parser *parser, Token statement,
                                  int execute)
{
    Value value = null_value();

    advance_token(parser);
    if (parser->current.kind != TOKEN_SEMICOLON) {
        value = parse_expression(parser, execute);
        if (parser->failed) {
            return 0;
        }
    }
    if (parser->current.kind != TOKEN_SEMICOLON) {
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_EXPRESSION_SEMICOLON);
        return 0;
    }
    if (!parser->in_function) {
        report_error(parser, statement.line, statement.column,
                     MESSAGE_RETURN_OUTSIDE_FUNCTION);
        return 0;
    }
    if (execute) {
        parser->returned = 1;
        parser->return_value = value;
    }
    advance_token(parser);
    return !parser->failed;
}

static int parse_statement(Parser *parser, int execute)
{
    Token statement = parser->current;
    if (g_debug_trace && execute) {
        printf("[ડિબગ લાઇન %d]\n", (int)statement.line);
    }
    Value value;

    if (statement.kind == TOKEN_TRY) {
        return parse_try_catch(parser, execute);
    }
    if (statement.kind == TOKEN_CONST) {
        return parse_const_declaration(parser, execute);
    }
    if (statement.kind == TOKEN_BREAK) {
        advance_token(parser);
        if (parser->current.kind != TOKEN_SEMICOLON) {
            report_error(parser, parser->current.line, parser->current.column,
                         MESSAGE_EXPECTED_EXPRESSION_SEMICOLON);
            return 0;
        }
        if (parser->loop_depth == 0) {
            report_error(parser, statement.line, statement.column,
                         MESSAGE_BREAK_OUTSIDE_LOOP);
            return 0;
        }
        if (execute) {
            parser->loop_broken = 1;
        }
        advance_token(parser);
        return !parser->failed;
    }
    if (statement.kind == TOKEN_CONTINUE) {
        advance_token(parser);
        if (parser->current.kind != TOKEN_SEMICOLON) {
            report_error(parser, parser->current.line, parser->current.column,
                         MESSAGE_EXPECTED_EXPRESSION_SEMICOLON);
            return 0;
        }
        if (parser->loop_depth == 0) {
            report_error(parser, statement.line, statement.column,
                         MESSAGE_CONTINUE_OUTSIDE_LOOP);
            return 0;
        }
        if (execute) {
            parser->loop_continued = 1;
        }
        advance_token(parser);
        return !parser->failed;
    }
    if (statement.kind == TOKEN_IF) {
        advance_token(parser);
        return parse_if_condition(parser, execute, statement);
    }
    if (statement.kind == TOKEN_WHILE) {
        advance_token(parser);
        return parse_while_loop(parser, execute, statement);
    }
    if (statement.kind == TOKEN_FOR) {
        return parse_for_loop(parser, execute);
    }
    if (statement.kind == TOKEN_CLASS) {
        return parse_class_declaration(parser, execute);
    }
    if (statement.kind == TOKEN_FUNCTION) {
        return parse_function_declaration(parser, execute);
    }
    if (statement.kind == TOKEN_IMPORT) {
        return parse_import(parser, statement, execute);
    }
    if (statement.kind == TOKEN_RETURN) {
        return parse_return_statement(parser, statement, execute);
    }
    if (statement.kind == TOKEN_ERROR ||
        statement.kind == TOKEN_FATAL_ERROR ||
        statement.kind == TOKEN_WARNING) {
        return parse_diagnostic(parser, statement, execute);
    }
    if (statement.kind == TOKEN_IDENTIFIER) {
        advance_token(parser);
        if (parser->current.kind == TOKEN_LEFT_PAREN) {
            parse_function_call(parser, statement, execute);
            if (parser->failed) {
                return 0;
            }
            if (parser->current.kind != TOKEN_SEMICOLON) {
                report_error(parser, parser->current.line,
                             parser->current.column,
                             MESSAGE_EXPECTED_EXPRESSION_SEMICOLON);
                return 0;
            }
            advance_token(parser);
            return !parser->failed;
        }
        return parse_variable_assignment(parser, statement, execute);
    }
    if (statement.kind != TOKEN_PRINT) {
        report_error(parser, statement.line, statement.column,
                     MESSAGE_EXPECTED_STATEMENT);
        return 0;
    }
    advance_token(parser);
    value = parse_expression(parser, execute);
    if (parser->failed) {
        return 0;
    }
    if (parser->current.kind != TOKEN_SEMICOLON) {
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_EXPRESSION_SEMICOLON);
        return 0;
    }
    if (execute && (!write_value(parser, value) || fputc('\n', stdout) == EOF)) {
        report_error(parser, statement.line, statement.column,
                     MESSAGE_WRITE_OUTPUT);
        return 0;
    }
    advance_token(parser);
    return !parser->failed;
}

static int parse_repl_command(Parser *parser, int execute)
{
    Token command = parser->current;
    Value value;
    int is_assignment = 0;

    if (parser->current.kind == TOKEN_IDENTIFIER) {
        Parser lookahead = *parser;
        advance_token(&lookahead);
        is_assignment = !lookahead.failed &&
                        lookahead.current.kind == TOKEN_EQUAL;
    }
    if (parser->current.kind == TOKEN_PRINT ||
        parser->current.kind == TOKEN_IF ||
        parser->current.kind == TOKEN_WHILE ||
        parser->current.kind == TOKEN_FOR ||
        parser->current.kind == TOKEN_FUNCTION ||
        parser->current.kind == TOKEN_IMPORT ||
        parser->current.kind == TOKEN_RETURN ||
        parser->current.kind == TOKEN_TRY ||
        parser->current.kind == TOKEN_BREAK ||
        parser->current.kind == TOKEN_CONTINUE ||
        parser->current.kind == TOKEN_ERROR ||
        parser->current.kind == TOKEN_FATAL_ERROR ||
        parser->current.kind == TOKEN_WARNING ||
        is_assignment) {
        return parse_statement(parser, execute);
    }

    value = parse_expression(parser, execute);
    if (parser->failed) {
        return 0;
    }
    if (parser->current.kind == TOKEN_SEMICOLON) {
        advance_token(parser);
    }
    if (!parser->failed && parser->current.kind != TOKEN_EOF) {
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_SINGLE_COMMAND);
        return 0;
    }
    if (execute && (!write_value(parser, value) || fputc('\n', stdout) == EOF)) {
        report_error(parser, command.line, command.column,
                     MESSAGE_WRITE_OUTPUT);
        return 0;
    }
    return !parser->failed;
}

static int read_repl_line(Parser *parser, char **line, size_t *length)
{
    size_t capacity = 64;
    size_t used = 0;
    int character;
    char *buffer = (char *)malloc(capacity);

    if (buffer == NULL) {
        report_error(parser, parser->line, parser->column,
                     MESSAGE_OUT_OF_MEMORY_FOR_INPUT);
        return -1;
    }
    while ((character = fgetc(stdin)) != EOF && character != '\n') {
        if (character == '\0') {
            free(buffer);
            report_error(parser, parser->line, parser->column,
                         MESSAGE_COULD_NOT_READ_INPUT);
            return -1;
        }
        if (used + 1 >= capacity) {
            size_t new_capacity;
            char *new_buffer;
            if (capacity > (size_t)-1 / 2) {
                free(buffer);
                report_error(parser, parser->line, parser->column,
                             MESSAGE_OUT_OF_MEMORY_FOR_INPUT);
                return -1;
            }
            new_capacity = capacity * 2;
            new_buffer = (char *)realloc(buffer, new_capacity);
            if (new_buffer == NULL) {
                free(buffer);
                report_error(parser, parser->line, parser->column,
                             MESSAGE_OUT_OF_MEMORY_FOR_INPUT);
                return -1;
            }
            buffer = new_buffer;
            capacity = new_capacity;
        }
        buffer[used++] = (char)character;
    }
    if (ferror(stdin)) {
        free(buffer);
        report_error(parser, parser->line, parser->column,
                     MESSAGE_COULD_NOT_READ_INPUT);
        return -1;
    }
    if (character == EOF && used == 0) {
        free(buffer);
        return 0;
    }
    if (used > 0 && buffer[used - 1] == '\r') {
        used--;
    }
    buffer[used] = '\0';
    *line = buffer;
    *length = used;
    return 1;
}

static int line_is_blank(const char *line, size_t length)
{
    size_t index;
    for (index = 0; index < length; index++) {
        if (line[index] != ' ' && line[index] != '\t' &&
            line[index] != '\r') {
            return 0;
        }
    }
    return 1;
}

static int append_repl_line(char **source, size_t *source_length,
                            size_t *source_capacity, const char *line,
                            size_t line_length)
{
    size_t required;
    if (*source_length > (size_t)-1 - 2 ||
        line_length > (size_t)-1 - *source_length - 2) {
        return 0;
    }
    required = *source_length + line_length + 2;
    if (required > *source_capacity) {
        size_t capacity = *source_capacity == 0 ? 256 : *source_capacity;
        char *new_source;
        while (capacity < required) {
            if (capacity > (size_t)-1 / 2) {
                capacity = required;
                break;
            }
            capacity *= 2;
        }
        new_source = (char *)realloc(*source, capacity);
        if (new_source == NULL) {
            return 0;
        }
        *source = new_source;
        *source_capacity = capacity;
    }
    memcpy(*source + *source_length, line, line_length);
    (*source)[*source_length + line_length] = '\n';
    *source_length += line_length + 1;
    (*source)[*source_length] = '\0';
    return 1;
}

static void rebase_value_source(Value *value, const char *old_source,
                                const char *new_source)
{
    if (value->kind == VALUE_STRING && value->owned_string == NULL &&
        value->string_source == old_source) {
        value->string_source = new_source;
    }
}

static void rebase_repl_sources(Environment *globals,
                                FunctionTable *function_table,
                                ClassTable *class_table,
                                StringStorage *string_storage,
                                const char *old_source,
                                const char *new_source)
{
    size_t index;
    for (index = 0; index < globals->variable_count; index++) {
        rebase_value_source(&globals->variables[index].value, old_source,
                            new_source);
    }
    for (index = 0; index < string_storage->list_count; index++) {
        List *list = string_storage->lists[index];
        size_t item_index;
        for (item_index = 0; item_index < list->count; item_index++) {
            rebase_value_source(&list->items[item_index], old_source,
                                new_source);
        }
    }
    for (index = 0; index < function_table->count; index++) {
        if (function_table->items[index].source == old_source) {
            function_table->items[index].source = new_source;
        }
    }
    if (class_table != NULL) {
        for (index = 0; index < class_table->count; index++) {
            Class *cls = &class_table->items[index];
            if (cls->constructor != NULL && cls->constructor->source == old_source) {
                cls->constructor->source = new_source;
            }
            for (size_t m = 0; m < cls->methods.count; m++) {
                if (cls->methods.items[m].source == old_source) {
                    cls->methods.items[m].source = new_source;
                }
            }
        }
    }
}

int run_repl(Language language)
{
    Parser parser;
    Environment globals;
    StringStorage string_storage;
    FunctionTable function_table;
    ClassTable class_table;
    ModuleStorage modules;
    char *source = NULL;
    size_t source_length = 0;
    size_t source_capacity = 0;
    int read_status;
    int result = EXIT_SUCCESS;

    memset(&globals, 0, sizeof(globals));
    memset(&string_storage, 0, sizeof(string_storage));
    memset(&function_table, 0, sizeof(function_table));
    memset(&class_table, 0, sizeof(class_table));
    memset(&modules, 0, sizeof(modules));
    memset(&parser, 0, sizeof(parser));
    parser.source = "";
    parser.filename = "REPL";
    parser.language = language;
    parser.environment = &globals;
    parser.globals = &globals;
    parser.function_table = &function_table;
    parser.class_table = &class_table;
    parser.string_storage = &string_storage;
    parser.modules = &modules;
    parser.line = 1;
    parser.column = 1;

    for (;;) {
        char *line;
        size_t line_length;
        size_t command_offset;
        size_t command_line;
        const char *old_source;
        Parser validation;

        if (fputs("GujaratiLang> ", stdout) == EOF || fflush(stdout) == EOF) {
            report_error(&parser, parser.line, parser.column,
                         MESSAGE_WRITE_OUTPUT);
            result = EXIT_FAILURE;
            break;
        }
        read_status = read_repl_line(&parser, &line, &line_length);
        if (read_status <= 0) {
            if (read_status < 0) {
                result = EXIT_FAILURE;
            }
            break;
        }
        if (line_is_blank(line, line_length)) {
            free(line);
            continue;
        }

        command_offset = source_length;
        command_line = parser.line;
        old_source = source;
        if (!append_repl_line(&source, &source_length, &source_capacity,
                              line, line_length)) {
            free(line);
            report_error(&parser, parser.line, parser.column,
                         MESSAGE_OUT_OF_MEMORY_FOR_INPUT);
            result = EXIT_FAILURE;
            break;
        }
        if (old_source != source) {
            rebase_repl_sources(&globals, &function_table, &class_table, &string_storage,
                                old_source, source);
        }
        free(line);

        parser.source = source;
        parser.offset = command_offset;
        parser.line = command_line;
        parser.column = 1;
        parser.current = make_token(TOKEN_EOF, command_line, 1);
        parser.failed = 0;
        parser.in_function = 0;
        parser.returned = 0;
        advance_token(&parser);

        validation = parser;
        if (!validation.failed) {
            parse_repl_command(&validation, 0);
        }
        if (!validation.failed &&
            validation.current.kind != TOKEN_EOF) {
            report_error(&validation, validation.current.line,
                         validation.current.column,
                         MESSAGE_EXPECTED_SINGLE_COMMAND);
        }
        if (!validation.failed) {
            parser.offset = command_offset;
            parser.line = command_line;
            parser.column = 1;
            parser.current = make_token(TOKEN_EOF, command_line, 1);
            advance_token(&parser);
            parse_repl_command(&parser, 1);
            if (!parser.failed && parser.current.kind != TOKEN_EOF) {
                report_error(&parser, parser.current.line,
                             parser.current.column,
                             MESSAGE_EXPECTED_SINGLE_COMMAND);
            }
        }

        parser.source = source;
        parser.offset = source_length;
        parser.line = command_line + 1;
        parser.column = 1;
        parser.current = make_token(TOKEN_EOF, parser.line, parser.column);
        parser.failed = 0;
        parser.in_function = 0;
        parser.returned = 0;
    }

    while (globals.variable_count > 0) {
        free(globals.variables[--globals.variable_count].name);
    }
    free(globals.variables);
    while (function_table.count > 0) {
        Function *function = &function_table.items[--function_table.count];
        free(function->name);
        free(function->parameters);
    }
    free(function_table.items);
    while (class_table.count > 0) {
        Class *cls = &class_table.items[--class_table.count];
        free(cls->name);
        if (cls->parent_name) free(cls->parent_name);
        if (cls->constructor) {
            free(cls->constructor->name);
            free(cls->constructor->parameters);
            free(cls->constructor);
        }
        for (size_t m = 0; m < cls->methods.count; m++) {
            free(cls->methods.items[m].name);
            free(cls->methods.items[m].parameters);
        }
        free(cls->methods.items);
    }
    free(class_table.items);
    while (string_storage.count > 0) {
        free(string_storage.items[--string_storage.count]);
    }
    free(string_storage.items);
    while (string_storage.list_count > 0) {
        List *list = string_storage.lists[--string_storage.list_count];
        free(list->items);
        free(list);
    }
    free(string_storage.lists);
    while (string_storage.dict_count > 0) {
        Dict *dict = string_storage.dicts[--string_storage.dict_count];
        if (dict != NULL) {
            for (size_t e = 0; e < dict->count; e++) {
                free(dict->entries[e].key);
            }
            free(dict->entries);
            free(dict);
        }
    }
    free(string_storage.dicts);
    free(parser.last_error_message);
    while (modules.count > 0) {
        Module *module = &modules.items[--modules.count];
        free(module->path);
        free(module->source);
    }
    free(modules.items);
    free(source);
    return result;
}

static int interpret_program(Parser *parser)
{
    advance_token(parser);

    if (!parser->failed && parser->current.kind != TOKEN_START) {
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_PROGRAM_START);
    }
    if (!parser->failed) {
        advance_token(parser);
    }

    while (!parser->failed && parser->current.kind != TOKEN_END &&
           parser->current.kind != TOKEN_EOF) {
        parse_statement(parser, 1);
    }

    if (!parser->failed && parser->current.kind == TOKEN_EOF) {
        report_error(parser, parser->current.line, parser->current.column,
                     MESSAGE_EXPECTED_PROGRAM_END);
    }
    if (!parser->failed) {
        advance_token(parser);
        if (!parser->failed && parser->current.kind != TOKEN_EOF) {
            report_error(parser, parser->current.line, parser->current.column,
                         MESSAGE_EXPECTED_END_OF_FILE);
        }
    }
    return !parser->failed;
}

int interpret(const char *source, const char *filename, Language language)
{
    Parser parser;
    Environment globals;
    StringStorage string_storage;
    FunctionTable function_table;
    ClassTable class_table;
    ModuleStorage modules;

    memset(&globals, 0, sizeof(globals));
    memset(&string_storage, 0, sizeof(string_storage));
    memset(&function_table, 0, sizeof(function_table));
    memset(&class_table, 0, sizeof(class_table));
    memset(&modules, 0, sizeof(modules));
    memset(&parser, 0, sizeof(parser));
    parser.source = source;
    parser.offset = 0;
    parser.line = 1;
    parser.column = 1;
    parser.filename = filename;
    parser.language = language;
    parser.environment = &globals;
    parser.globals = &globals;
    parser.function_table = &function_table;
    parser.class_table = &class_table;
    parser.string_storage = &string_storage;
    parser.modules = &modules;
    parser.failed = 0;
    parser.in_function = 0;
    parser.returned = 0;
    parser.return_value = null_value();
    parser.current = make_token(TOKEN_EOF, 1, 1);
    interpret_program(&parser);
    while (globals.variable_count > 0) {
        free(globals.variables[--globals.variable_count].name);
    }
    free(globals.variables);
    while (function_table.count > 0) {
        Function *function = &function_table.items[--function_table.count];
        free(function->name);
        free(function->parameters);
    }
    free(function_table.items);
    while (class_table.count > 0) {
        Class *cls = &class_table.items[--class_table.count];
        free(cls->name);
        if (cls->parent_name) free(cls->parent_name);
        if (cls->constructor) {
            free(cls->constructor->name);
            free(cls->constructor->parameters);
            free(cls->constructor);
        }
        for (size_t m = 0; m < cls->methods.count; m++) {
            free(cls->methods.items[m].name);
            free(cls->methods.items[m].parameters);
        }
        free(cls->methods.items);
    }
    free(class_table.items);
    while (string_storage.count > 0) {
        free(string_storage.items[--string_storage.count]);
    }
    free(string_storage.items);
    while (string_storage.list_count > 0) {
        List *list = string_storage.lists[--string_storage.list_count];
        free(list->items);
        free(list);
    }
    free(string_storage.lists);
    while (string_storage.dict_count > 0) {
        Dict *dict = string_storage.dicts[--string_storage.dict_count];
        if (dict != NULL) {
            for (size_t e = 0; e < dict->count; e++) {
                free(dict->entries[e].key);
            }
            free(dict->entries);
            free(dict);
        }
    }
    free(string_storage.dicts);
    free(parser.last_error_message);
    while (modules.count > 0) {
        Module *module = &modules.items[--modules.count];
        free(module->path);
        free(module->source);
    }
    free(modules.items);
    return parser.failed ? EXIT_FAILURE : EXIT_SUCCESS;
}

char *read_source_file(const char *filename, Language language)
{
    FILE *file = fopen(filename, "rb");
    long file_size;
    char *source;
    size_t bytes_read;

    if (file == NULL) {
        fprintf(stderr, "%s: %s\n", filename,
                localized_message(language, MESSAGE_COULD_NOT_OPEN_FILE));
        return NULL;
    }
    if (fseek(file, 0, SEEK_END) != 0 ||
        (file_size = ftell(file)) < 0 ||
        fseek(file, 0, SEEK_SET) != 0) {
        fprintf(stderr, "%s: %s\n", filename,
                localized_message(language, MESSAGE_COULD_NOT_READ_FILE));
        fclose(file);
        return NULL;
    }

    source = (char *)malloc((size_t)file_size + 1);
    if (source == NULL) {
        fprintf(stderr, "%s: %s\n", filename,
                localized_message(language, MESSAGE_OUT_OF_MEMORY));
        fclose(file);
        return NULL;
    }
    bytes_read = fread(source, 1, (size_t)file_size, file);
    if (bytes_read >= 15 && memcmp(source, GJC_MAGIC, 5) == 0) {
        uint32_t payload_len = 0;
        memcpy(&payload_len, source + 11, 4);
        char *actual_src = (char *)malloc(payload_len + 1);
        if (actual_src) {
            memcpy(actual_src, source + 15, payload_len);
            actual_src[payload_len] = '\0';
            free(source);
            fclose(file);
            return actual_src;
        }
    }
    if (bytes_read != (size_t)file_size || ferror(file)) {
        fprintf(stderr, "%s: %s\n", filename,
                localized_message(language, MESSAGE_COULD_NOT_READ_FILE));
        free(source);
        fclose(file);
        return NULL;
    }
    if (memchr(source, '\0', bytes_read) != NULL) {
        fprintf(stderr, "%s: %s\n", filename,
                localized_message(language, MESSAGE_FILE_CONTAINS_NUL));
        free(source);
        fclose(file);
        return NULL;
    }
    source[bytes_read] = '\0';
    fclose(file);
    return source;
}

static char *resolve_import_path(Parser *parser, const char *import_path)
{
    size_t imported_length = strlen(import_path);
    size_t filename_length = strlen(parser->filename);
    size_t directory_length = 0;
    size_t index;
    size_t joined_length;
    char *joined;
    char *absolute;

#ifdef _WIN32
    int absolute_input = (imported_length > 0 &&
                          (import_path[0] == '/' || import_path[0] == '\\')) ||
                         (imported_length > 1 && import_path[1] == ':');
#else
    int absolute_input = imported_length > 0 && import_path[0] == '/';
#endif
    if (!absolute_input) {
        for (index = 0; index < filename_length; index++) {
            if (parser->filename[index] == '/' ||
                parser->filename[index] == '\\') {
                directory_length = index + 1;
            }
        }
    }
    if (imported_length > (size_t)-1 - directory_length - 2) {
        return NULL;
    }
    joined_length = directory_length + imported_length + 2;
    joined = (char *)malloc(joined_length);
    if (joined == NULL) {
        return NULL;
    }
    if (absolute_input) {
        memcpy(joined, import_path, imported_length + 1);
    } else if (directory_length > 0) {
        memcpy(joined, parser->filename, directory_length);
        memcpy(joined + directory_length, import_path, imported_length + 1);
    } else {
        memcpy(joined, import_path, imported_length + 1);
    }

#ifdef _WIN32
    {
        char full_path[32768];
        DWORD length = GetFullPathNameA(joined, (DWORD)sizeof(full_path),
                                        full_path, NULL);
        free(joined);
        if (length == 0 || length >= sizeof(full_path)) {
            return NULL;
        }
        absolute = copy_string(full_path);
    }
#else
    {
        char current_directory[32768];
        char combined[65536];
        const char *candidate = joined;
        size_t combined_length;
        int written;
        char *normalized;
        size_t previous_lengths[32768];
        size_t segment_count = 0;
        size_t output_length = 1;
        size_t cursor = 0;
        char *output;

        if (joined[0] != '/') {
            if (getcwd(current_directory, sizeof(current_directory)) == NULL) {
                free(joined);
                return NULL;
            }
            written = snprintf(combined, sizeof(combined), "%s/%s",
                               current_directory, joined);
            if (written < 0 || (size_t)written >= sizeof(combined)) {
                free(joined);
                return NULL;
            }
            candidate = combined;
        }
        combined_length = strlen(candidate);
        normalized = (char *)malloc(combined_length + 2);
        output = normalized;
        if (normalized == NULL) {
            free(joined);
            return NULL;
        }
        output[0] = '/';
        while (cursor < combined_length) {
            size_t start;
            size_t length;
            while (candidate[cursor] == '/') {
                cursor++;
            }
            start = cursor;
            while (cursor < combined_length && candidate[cursor] != '/') {
                cursor++;
            }
            length = cursor - start;
            if (length == 0 ||
                (length == 1 && candidate[start] == '.')) {
                continue;
            }
            if (length == 2 && candidate[start] == '.' &&
                candidate[start + 1] == '.') {
                if (segment_count > 0) {
                    output_length = previous_lengths[--segment_count];
                }
                continue;
            }
            if (segment_count >= sizeof(previous_lengths) /
                                sizeof(previous_lengths[0])) {
                free(normalized);
                free(joined);
                return NULL;
            }
            previous_lengths[segment_count] = output_length;
            if (output_length > 1) {
                output[output_length++] = '/';
            }
            memcpy(output + output_length, candidate + start, length);
            output_length += length;
            segment_count++;
        }
        output[output_length] = '\0';
        free(joined);
        absolute = normalized;
    }
#endif
    return absolute;
}

static int import_module(Parser *parser, Token keyword, Value path_value)
{
    size_t path_length = decoded_string_length(parser, path_value);
    char *path_text;
    char *resolved_path;
    size_t index;
    char *source;
    Module *modules;
    size_t capacity;
    size_t module_index;

    if (path_length == 0) {
        report_error(parser, keyword.line, keyword.column,
                     MESSAGE_EXPECTED_IMPORT_PATH);
        return 0;
    }
    if (path_length == (size_t)-1) {
        report_error(parser, keyword.line, keyword.column, MESSAGE_OUT_OF_MEMORY);
        return 0;
    }
    path_text = (char *)malloc(path_length + 1);
    if (path_text == NULL) {
        report_error(parser, keyword.line, keyword.column, MESSAGE_OUT_OF_MEMORY);
        return 0;
    }
    path_length = copy_value_string(parser, path_value, path_text);
    path_text[path_length] = '\0';
    resolved_path = resolve_import_path(parser, path_text);
    if (resolved_path == NULL) {
        free(path_text);
        report_error(parser, keyword.line, keyword.column,
                     MESSAGE_OUT_OF_MEMORY);
        return 0;
    }
    {
        FILE *probe = fopen(resolved_path, "rb");
        if (probe) {
            fclose(probe);
        } else {
            char mod_rel[1024];
            char *mod_abs = NULL;
            const char *rels[2];
            char rel0[1024], rel1[1024];
            snprintf(rel0, sizeof(rel0), "gujarati_modules/%s/%s.gj", path_text, path_text);
            snprintf(rel1, sizeof(rel1), "gujarati_modules/%s/index.gj", path_text);
            rels[0] = rel0;
            rels[1] = rel1;
            for (int ri = 0; ri < 2; ri++) {
                char *cand = resolve_import_path(parser, rels[ri]);
                if (cand) {
                    probe = fopen(cand, "rb");
                    if (probe) { fclose(probe); mod_abs = cand; break; }
                    free(cand);
                }
                snprintf(mod_rel, sizeof(mod_rel), "%s", rels[ri]);
                probe = fopen(mod_rel, "rb");
                if (probe) { fclose(probe); mod_abs = copy_string(mod_rel); break; }
            }
            if (mod_abs) {
                free(resolved_path);
                resolved_path = mod_abs;
            }
        }
    }
    free(path_text);
    if (resolved_path == NULL) {
        report_error(parser, keyword.line, keyword.column,
                     MESSAGE_OUT_OF_MEMORY);
        return 0;
    }
    for (index = 0; index < parser->modules->count; index++) {
        Module *module = &parser->modules->items[index];
        if (strcmp(module->path, resolved_path) == 0) {
            free(resolved_path);
            if (module->loading) {
                report_error(parser, keyword.line, keyword.column,
                             MESSAGE_CIRCULAR_IMPORT);
                return 0;
            }
            return 1;
        }
    }
    source = read_source_file(resolved_path, parser->language);
    if (source == NULL) {
        free(resolved_path);
        parser->failed = 1;
        return 0;
    }
    if (parser->modules->count == parser->modules->capacity) {
        capacity = parser->modules->capacity == 0 ? 4 :
                   parser->modules->capacity * 2;
        if (capacity < parser->modules->capacity ||
            capacity > (size_t)-1 / sizeof(*parser->modules->items)) {
            free(source);
            free(resolved_path);
            report_error(parser, keyword.line, keyword.column,
                         MESSAGE_OUT_OF_MEMORY);
            return 0;
        }
        modules = (Module *)realloc(parser->modules->items,
                                    capacity * sizeof(*modules));
        if (modules == NULL) {
            free(source);
            free(resolved_path);
            report_error(parser, keyword.line, keyword.column,
                         MESSAGE_OUT_OF_MEMORY);
            return 0;
        }
        parser->modules->items = modules;
        parser->modules->capacity = capacity;
    }
    module_index = parser->modules->count++;
    parser->modules->items[module_index].path = resolved_path;
    parser->modules->items[module_index].source = source;
    parser->modules->items[module_index].loading = 1;

    {
        Parser imported;
        memset(&imported, 0, sizeof(imported));
        imported.source = source;
        imported.filename = resolved_path;
        imported.language = parser->language;
        imported.environment = parser->globals;
        imported.globals = parser->globals;
        imported.function_table = parser->function_table;
        imported.class_table = parser->class_table;
        imported.string_storage = parser->string_storage;
        imported.modules = parser->modules;
        imported.line = 1;
        imported.column = 1;
        imported.current = make_token(TOKEN_EOF, 1, 1);
        if (!interpret_program(&imported)) {
            parser->failed = 1;
        }
        free(imported.last_error_message);
    }
    parser->modules->items[module_index].loading = 0;
    return !parser->failed;
}

void print_tokens(const char *source, const char *filename, Language language)
{
    Parser parser;
    memset(&parser, 0, sizeof(parser));
    parser.source = source;
    parser.filename = filename;
    parser.language = language;
    parser.line = 1;
    parser.column = 1;
    parser.current = make_token(TOKEN_EOF, 1, 1);

    printf("[\n");
    int first = 1;
    for (;;) {
        Token t = scan_token(&parser);
        if (!first) printf(",\n");
        first = 0;
        char *lexeme = (char *)malloc(t.string_length + 1);
        if (lexeme) {
            memcpy(lexeme, parser.source + t.string_offset, t.string_length);
            lexeme[t.string_length] = '\0';
        }
        printf("  {\"kind\": %d, \"line\": %zu, \"column\": %zu, \"length\": %zu, \"text\": \"%s\"}",
               t.kind, t.line, t.column, t.string_length, lexeme ? lexeme : "");
        free(lexeme);
        if (t.kind == TOKEN_EOF) break;
    }
    printf("\n]\n");
}

void print_ast(const char *source, const char *filename, Language language)
{
    Parser parser;
    memset(&parser, 0, sizeof(parser));
    parser.source = source;
    parser.filename = filename;
    parser.language = language;
    parser.line = 1;
    parser.column = 1;
    parser.current = make_token(TOKEN_EOF, 1, 1);

    printf("Program: %s\n", filename ? filename : "<stdin>");
    advance_token(&parser);
    while (parser.current.kind != TOKEN_EOF) {
        if (parser.current.kind == TOKEN_START) {
            printf("  ProgramStart (line %zu)\n", parser.current.line);
        } else if (parser.current.kind == TOKEN_END) {
            printf("  ProgramEnd (line %zu)\n", parser.current.line);
        } else if (parser.current.kind == TOKEN_CLASS) {
            advance_token(&parser);
            char *cname = copy_token_string(&parser, parser.current);
            printf("  ClassDeclaration: %s (line %zu)\n", cname ? cname : "?", parser.current.line);
            free(cname);
        } else if (parser.current.kind == TOKEN_FUNCTION) {
            advance_token(&parser);
            char *fname = copy_token_string(&parser, parser.current);
            printf("  FunctionDeclaration: %s (line %zu)\n", fname ? fname : "?", parser.current.line);
            free(fname);
        } else if (parser.current.kind == TOKEN_PRINT) {
            printf("  PrintStatement (line %zu)\n", parser.current.line);
        } else if (parser.current.kind == TOKEN_IF) {
            printf("  IfStatement (line %zu)\n", parser.current.line);
        } else if (parser.current.kind == TOKEN_WHILE) {
            printf("  WhileLoop (line %zu)\n", parser.current.line);
        } else if (parser.current.kind == TOKEN_FOR) {
            printf("  ForLoop (line %zu)\n", parser.current.line);
        } else if (parser.current.kind == TOKEN_IMPORT) {
            printf("  ImportStatement (line %zu)\n", parser.current.line);
        } else if (parser.current.kind == TOKEN_CONST) {
            advance_token(&parser);
            char *vname = copy_token_string(&parser, parser.current);
            printf("  VariableDeclaration: %s (line %zu)\n", vname ? vname : "?", parser.current.line);
            free(vname);
        }
        advance_token(&parser);
    }
}

void format_code(const char *source, const char *filename, int write_back)
{
    StringBuffer out;
    sb_init(&out);
    int indent_level = 0;
    const char *p = source;

    while (*p) {
        while (*p == ' ' || *p == '\t') p++;
        if (*p == '\0') break;

        if (*p == '\r' || *p == '\n') {
            if (*p == '\r') p++;
            if (*p == '\n') p++;
            sb_append(&out, "\n", 1);
            continue;
        }

        if (*p == '}') {
            if (indent_level > 0) indent_level--;
        }

        for (int i = 0; i < indent_level; i++) {
            sb_append(&out, "    ", 4);
        }

        const char *line_start = p;
        while (*p && *p != '\r' && *p != '\n') {
            if (*p == '{') {
                indent_level++;
            } else if (*p == '}' && p != line_start) {
                if (indent_level > 0) indent_level--;
            }
            p++;
        }
        const char *line_end = p;
        while (line_end > line_start && (*(line_end - 1) == ' ' || *(line_end - 1) == '\t')) {
            line_end--;
        }
        sb_append(&out, line_start, (size_t)(line_end - line_start));
        sb_append(&out, "\n", 1);
        if (*p == '\r') p++;
        if (*p == '\n') p++;
    }

    if (write_back && filename) {
        FILE *fp = fopen(filename, "wb");
        if (fp) {
            if (out.data) fwrite(out.data, 1, out.length, fp);
            fclose(fp);
        }
    } else {
        if (out.data) {
            fputs(out.data, stdout);
        }
    }
    if (out.data) free(out.data);
}

