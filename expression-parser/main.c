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

int *get_priority(const Token *tokens) {
    size_t tokens_size = 0;
    while (tokens[tokens_size].type != TOKEN_EOF) {
        ++tokens_size;
    }
    int *tokens_priorities = malloc(sizeof(int) * tokens_size);
    if (tokens_priorities == NULL) {
        fprintf(stderr, "Ошибка выделения памяти");
        return NULL;
    }
    for (size_t i = 0; i < tokens_size; ++i) {
        tokens_priorities[i] = 0;
        if (tokens[i].type == PLUS) {
            tokens_priorities[i] = 1;
        }
        if (tokens[i].type == MINUS) {
            tokens_priorities[i] = 1;
        }
        if (tokens[i].type == MUL) {
            tokens_priorities[i] = 2;
        }
        if (tokens[i].type == DIV) {
            tokens_priorities[i] = 2;
        }
        if (tokens[i].type == POW) {
            tokens_priorities[i] = 3;
        }
    }
    return tokens_priorities;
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
        while (expression[i] != '\0') {
            printf("%c", expression[i]);
            ++i;
        }
        printf("\n");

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
        int *tokens_priorities = get_priority(tokens);
        if (tokens_priorities == NULL) {
            fprintf(stderr, "Ошибка выделения памяти");
            tokens_free(tokens, tokens_size);
            free(expression);
            return 1;
        }
        size_t j = 0;
        while (tokens[j].type != TOKEN_EOF) {
            printf("%d ", tokens_priorities[j]);
            ++j;
        }
        printf("\n");

        free(tokens_priorities);
        tokens_free(tokens, tokens_size);
        free(expression);
    }

    return 0;
}