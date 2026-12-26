#include <stdio.h>
#include <ctype.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>

typedef enum {
    NUMBER,
    CONST,
    PLUS,
    MINUS,
    UNARY_MINUS,
    MUL,
    DIV,
    POW,
    LBRACKET,
    RBRACKET,
    TOKEN_EOF,
    SIN,
    COS,
    TAN,
    SQRT,
    LN,
    LOG,
    ABS,
    ASSIGNMENT,
    VARIABLE
} TokenType;

typedef struct {
    TokenType type;
    double value;
    char *variable;
} Token;

void tokens_free(Token *tokens, size_t tokens_count);

int tokenizer(const char *expression, Token *tokens) {
    size_t j = 0;
    size_t i = 0;
    while (expression[i] != '\0') {
        tokens[j].variable = NULL;
        if (isspace((unsigned char)expression[i])) {
            ++i;
            continue;
        }
        if (isdigit((unsigned char)expression[i]) || 
            (expression[i] == '.' && isdigit((unsigned char)expression[i+1]))) {
            double value = 0;
            while (isdigit((unsigned char)expression[i]) != 0) {
                value = value * 10 + (expression[i] - '0');
                ++i;
            }
            if ((expression[i]) == '.') {
                ++i;
                double div = 10.0;
                while (isdigit((unsigned char)expression[i]) != 0 || ((expression[i]) == '.')) {
                    if (((unsigned char)expression[i]) == '.') {
                        fprintf(stderr, "Неправильный формат");
                        tokens_free(tokens, j);
                        return 1;
                    }
                    value = value + (expression[i] - '0') / div;
                    ++i;
                    div *= 10.0;
                }
            }
            tokens[j].type = NUMBER;
            tokens[j].value = value;
            ++j;
            continue;
        }
        if (isalpha((unsigned char)expression[i]) || (expression[i] == '_')) {
            if ((expression[i] == 'e') && (!isalnum((unsigned char)expression[i+1])) && (expression[i+1] != '_')) {
                tokens[j].type = CONST;
                tokens[j].value = exp(1.0);
                ++j;
                ++i;
                continue;
            }
            if ((strncmp(expression + i, "pi", 2) == 0) && (!isalnum((unsigned char)expression[i+2])) && (expression[i+2] != '_')) {
                tokens[j].type = CONST;
                tokens[j].value = M_PI;
                ++j;
                i += 2;
                continue;
            }
            if ((strncmp(expression + i, "sin", 3) == 0) && (!isalnum((unsigned char)expression[i+3])) && (expression[i+3] != '_')) {
                tokens[j].type = SIN;
                tokens[j].value = 0.0;
                ++j;
                i += 3;
                continue;
            }
            if ((strncmp(expression + i, "cos", 3) == 0) && (!isalnum((unsigned char)expression[i+3])) && (expression[i+3] != '_')) {
                tokens[j].type = COS;
                tokens[j].value = 0.0;
                ++j;
                i += 3;
                continue;
            }
            if ((strncmp(expression + i, "tan", 3) == 0) && (!isalnum((unsigned char)expression[i+3])) && (expression[i+3] != '_')) {
                tokens[j].type = TAN;
                tokens[j].value = 0.0;
                ++j;
                i += 3;
                continue;
            }
            if ((strncmp(expression + i, "sqrt", 4) == 0) && (!isalnum((unsigned char)expression[i+4])) && (expression[i+4] != '_')) {
                tokens[j].type = SQRT;
                tokens[j].value = 0.0;
                ++j;
                i += 4;
                continue;
            }
            if ((strncmp(expression + i, "ln", 2) == 0) && (!isalnum((unsigned char)expression[i+2])) && (expression[i+2] != '_')) {
                tokens[j].type = LN;
                tokens[j].value = 0.0;
                ++j;
                i += 2;
                continue;
            }
            if ((strncmp(expression + i, "log", 3) == 0) && (!isalnum((unsigned char)expression[i+3])) && (expression[i+3] != '_')) {
                tokens[j].type = LOG;
                tokens[j].value = 0.0;
                ++j;
                i += 3;
                continue;
            }
            if ((strncmp(expression + i, "abs", 3) == 0) && (!isalnum((unsigned char)expression[i+3])) && (expression[i+3] != '_')) {
                tokens[j].type = ABS;
                tokens[j].value = 0.0;
                ++j;
                i += 3;
                continue;
            }
            size_t variable_start = i;
            while (isalnum((unsigned char)expression[i]) != 0 || (expression[i] == '_')) {
                ++i;
            }
            size_t variable_length = i - variable_start;
            char *name = malloc(variable_length * sizeof(char) + sizeof(char));
            if (name != NULL) {
                tokens[j].type = VARIABLE;
                memcpy(name, expression + variable_start, variable_length);
                name[variable_length] = '\0';
                tokens[j].variable = name;
                tokens[j].value = 0;
            } else {
                fprintf(stderr, "Ошибка выделения памяти");
                tokens_free(tokens, j);
                return 1;
            }
            ++j;
            continue;
        } 

        switch (expression[i]) {
            case '+':
                tokens[j].type = PLUS;
                break;
            case '-':
                if ((j == 0) || (tokens[j - 1].type == LBRACKET) || (tokens[j - 1].type == PLUS) ||
                (tokens[j - 1].type == MINUS) || (tokens[j - 1].type == MUL) || (tokens[j - 1].type == DIV) ||
                (tokens[j - 1].type == POW) || (tokens[j - 1].type == ASSIGNMENT) || (tokens[j - 1].type == UNARY_MINUS)) {
                    tokens[j].type = UNARY_MINUS;
                    break;
                }
                tokens[j].type = MINUS;
                break;
            case '*':
                tokens[j].type = MUL;
                break;
            case '/':
                tokens[j].type = DIV;
                break;
            case '^':
                tokens[j].type = POW;
                break;
            case '(':
                tokens[j].type = LBRACKET;
                break;
            case ')':
                tokens[j].type = RBRACKET;
                break;
            case '=':
                tokens[j].type = ASSIGNMENT;
                break;
            default:
                fprintf(stderr, "Неизвестный символ\n");
                tokens_free(tokens, j);
                return 1;
        }
        tokens[j].value = 0;
        ++j;
        ++i;
    }
    tokens[j].type = TOKEN_EOF;
    tokens[j].value = 0;
    tokens[j].variable = NULL;
    return 0;
}

void tokens_free(Token *tokens, size_t tokens_count) {
    for (size_t i = 0; i < tokens_count; ++i) {
        free(tokens[i].variable);
        tokens[i].variable = NULL;
    }
}

char *user_input(int *status_eof) {
    size_t capacity = 32;
    char *expression = malloc(capacity);
    if (expression == NULL) {
        return NULL;
    }
    size_t i = 0;
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        if (i >= capacity - 1) {
            capacity *= 2;
            char *tmp = realloc(expression, capacity);
            if (tmp == NULL) {
                free(expression);
                return NULL;
            }
            expression = tmp;
        }
        expression[i] = (char)ch;
        ++i;
    }
    if (i == 0 && ch == EOF) {
        free(expression);
        *status_eof = 1;
        return NULL;
    }
    expression[i] = '\0';
    return expression;
}

int *get_priority(const Token *tokens, int *syntax_error) {
    size_t tokens_size = 0;
    while (tokens[tokens_size].type != TOKEN_EOF) {
        ++tokens_size;
    }
    int *tokens_priorities = malloc(sizeof(int) * tokens_size);
    if (tokens_priorities == NULL) {
        fprintf(stderr, "Ошибка выделения памяти");
        return NULL;
    }

    size_t depth = 0;
    for (size_t i = 0; i < tokens_size; ++i) {
        tokens_priorities[i] = 0;
        if (tokens[i].type == PLUS) {
            tokens_priorities[i] = 1 + depth;
        }
        if (tokens[i].type == MINUS) {
            tokens_priorities[i] = 1 + depth;
        }
        if (tokens[i].type == MUL) {
            tokens_priorities[i] = 2 + depth;
        }
        if (tokens[i].type == DIV) {
            tokens_priorities[i] = 2 + depth;
        }
        if (tokens[i].type == POW) {
            tokens_priorities[i] = 3 + depth;
        }
        if (tokens[i].type == UNARY_MINUS) {
            tokens_priorities[i] = 3 + depth;
        }
        if (tokens[i].type == LBRACKET) {
            tokens_priorities[i] = 10 + depth;
            depth += 10;
        }
        if (tokens[i].type == RBRACKET) {
            if (depth == 0) {
                *syntax_error = 1;
                free(tokens_priorities);
                return NULL;
            }
            tokens_priorities[i] = depth;
            depth -= 10;
        }
    }
    if (depth != 0) {
        *syntax_error = 1;
        free(tokens_priorities);
        return NULL;
    }
    return tokens_priorities;
}

int parser(const Token *tokens, const int *tokens_priorities, double *_result) {
    size_t tokens_size = 0;
    while (tokens[tokens_size].type != TOKEN_EOF) {
        ++tokens_size;
    }
    if (tokens_size == 0) {
        fprintf(stderr, "Ошибка обработки выражения!\n");
        return 1;
    }

    Token *new_tokens = malloc(sizeof(Token) * tokens_size);
    if (new_tokens == NULL) {
        fprintf(stderr, "Ошибка выделения памяти!");
        return 1;
    }
    for (size_t i = 0; i < tokens_size; ++i) {
        new_tokens[i] = tokens[i];
    }
    
    int *new_tokens_priorities = malloc(sizeof(int) * tokens_size);
    if (new_tokens_priorities == NULL) {
        fprintf(stderr, "Ошибка выделения памяти!");
        free(new_tokens);
        return 1;
    }
    for (size_t i = 0; i < tokens_size; ++i) {
        new_tokens_priorities[i] = tokens_priorities[i];
    }

    while (1) {
        int max_priority = 0;
        size_t max_index = 0;
        for (size_t i = 0; i < tokens_size; ++i) {
            if (new_tokens_priorities[i] > max_priority || new_tokens_priorities[i] == max_priority &&
                (new_tokens[i].type == POW || new_tokens[i].type == UNARY_MINUS)) {
                max_priority = new_tokens_priorities[i];
                max_index = i;
            }
        }

        if (max_priority == 0) {
            size_t active_tokens_count = 0;
            for (size_t i = 0; i < tokens_size; ++i) {
                if ((new_tokens_priorities[i]) != -1) {
                    ++active_tokens_count;
                }
            }
            if (active_tokens_count != 1) {
                fprintf(stderr, "Синтаксическая ошибка!\n");
                free(new_tokens);
                free(new_tokens_priorities);
                return 1;
            }
            if (new_tokens[0].type == CONST || new_tokens[0].type == NUMBER) {
                *_result = new_tokens[0].value;
                free(new_tokens);
                free(new_tokens_priorities);
                return 0;
            } else {
                fprintf(stderr, "Синтаксическая ошибка!\n");
                free(new_tokens);
                free(new_tokens_priorities);
                return 1;
            }
        }

        if (new_tokens[max_index].type == LBRACKET) {
            if (new_tokens[max_index + 1].type != NUMBER && new_tokens[max_index + 1].type != CONST) {
                fprintf(stderr, "Синтаксическая ошибка!\n");
                free(new_tokens);
                free(new_tokens_priorities);
                return 1;
            }
            size_t i = max_index + 2;
            while (i < tokens_size && new_tokens_priorities[i] == -1) {
                ++i;
            }
            if (i >= tokens_size) {
                fprintf(stderr, "Синтаксическая ошибка!\n");
                free(new_tokens);
                free(new_tokens_priorities);
                return 1;
            }
            if (new_tokens[i].type != RBRACKET || new_tokens_priorities[max_index] != new_tokens_priorities[i]) {
                fprintf(stderr, "Синтаксическая ошибка!\n");
                free(new_tokens);
                free(new_tokens_priorities);
                return 1;
            }
            new_tokens[max_index].type = NUMBER;
            new_tokens[max_index].value = new_tokens[max_index + 1].value;
            new_tokens_priorities[max_index] = 0;
            new_tokens_priorities[max_index + 1] = -1;
            new_tokens_priorities[i] = -1;
            continue;
        }

        if (new_tokens[max_index].type == UNARY_MINUS) {
            if (max_index + 1 >= tokens_size) {
                fprintf(stderr, "Синтаксическая ошибка!\n");
                free(new_tokens);
                free(new_tokens_priorities);
                return 1;
            }
            if (new_tokens[max_index + 1].type != NUMBER && new_tokens[max_index + 1].type != CONST) {
                fprintf(stderr, "Синтаксическая ошибка!\n");
                free(new_tokens);
                free(new_tokens_priorities);
                return 1;
            }
            new_tokens[max_index].type = NUMBER;
            new_tokens[max_index].value = new_tokens[max_index + 1].value * (-1);
            new_tokens_priorities[max_index] = 0;
            new_tokens_priorities[max_index + 1] = -1;
            continue;
        }        

        size_t right_active_index = max_index;
        size_t left_active_index = max_index;
        while (left_active_index > 0) {
            --left_active_index;
            if (new_tokens_priorities[left_active_index] != -1) {
                break;
            }
        }
        while (right_active_index < tokens_size - 1) {
            ++right_active_index;
            if (new_tokens_priorities[right_active_index] != -1) {
                break;
            }
        }
        if (right_active_index == max_index || left_active_index == max_index || 
            new_tokens_priorities[right_active_index] == -1 || new_tokens_priorities[left_active_index] == -1 ||
            new_tokens[right_active_index].type != NUMBER && new_tokens[right_active_index].type != CONST ||
            new_tokens[left_active_index].type != NUMBER && new_tokens[left_active_index].type != CONST) {
            fprintf(stderr, "Синтаксическая ошибка!\n");
            free(new_tokens);
            free(new_tokens_priorities);
            return 1;
        }
        double left_number = new_tokens[left_active_index].value;
        double right_number = new_tokens[right_active_index].value;
        double result = 0;
        switch (max_priority % 10) {
            case 1:
                if (new_tokens[max_index].type == PLUS) {
                    result = left_number + right_number;
                    break;
                }
                result = left_number - right_number;
                break;
            case 2:
                if (new_tokens[max_index].type == MUL) {
                    result = left_number * right_number;
                    break;
                }
                if (right_number == 0.0) {
                    fprintf(stderr, "Деление на 0!\n");
                    free(new_tokens);
                    free(new_tokens_priorities);
                    return 1;
                }
                result = left_number / right_number;
                break;
            case 3:
                result = pow(left_number, right_number);
                break;
        }
        new_tokens[left_active_index].value = result;
        new_tokens[left_active_index].type = NUMBER;
        new_tokens_priorities[max_index] = -1;
        new_tokens_priorities[right_active_index] = -1;
    }
}

int main(void) {
    printf("Добро пожаловать в калькулятор!\nЗавершение программы: quit()\n");
    while (1) {
        printf("> ");
        int status_eof = 0;
        char *expression = user_input(&status_eof);
        char *quit_func = "quit()";
        if (expression == NULL && status_eof == 0) {
            fprintf(stderr, "Ошибка выделения памяти!\n");
            return 1;
        }
        if (expression == NULL && status_eof == 1) {
            fprintf(stdout, "Программа завершена.\n");
            return 0;
        }
        if (strcmp(expression, quit_func) == 0) {
            printf("Очень надеюсь, что результатом вы удовлетворены!\n");
            free(expression);
            return 0;
        }
        size_t i = 0;
        if ((expression[i]) == '\0') {
            fprintf(stderr, "Ничего не получено на вход программы.\n");
            free(expression);
            continue;
        }

        size_t expression_size = strlen(expression) + 1;
        Token tokens[expression_size];
        if (tokenizer(expression, tokens) != 0) {
            fprintf(stderr, "Ошибка при обработке выражения!\n");
            free(expression);
            continue;
        }
        size_t tokens_size = 0;
        while (tokens[tokens_size].type != TOKEN_EOF) {
            ++tokens_size;
        }

        int syntax_error = 0;
        int *tokens_priorities = get_priority(tokens, &syntax_error);
        if (tokens_priorities == NULL && syntax_error == 0) {
            fprintf(stderr, "Ошибка выделения памяти");
            tokens_free(tokens, tokens_size);
            free(expression);
            return 1;
        }
        if (tokens_priorities == NULL && syntax_error == 1) {
            fprintf(stderr, "Синтаксическая ошибка!\n");
            tokens_free(tokens, tokens_size);
            free(expression);
            continue;
        }

        double result = 0.0;
        if (parser(tokens, tokens_priorities, &result) == 1) {
            fprintf(stderr, "Ошибка при обработке выражения!\n");
        } else {
            printf("%lf\n", result);
        }

        free(tokens_priorities);
        tokens_free(tokens, tokens_size);
        free(expression);
    }

    return 0;
}