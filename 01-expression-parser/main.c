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

int main(void) {
    char expression[] = "sin_value = 1";
    size_t tokens_size = sizeof(expression) / sizeof(expression[0]);
    Token tokens[tokens_size];

    if (tokenizer(expression, tokens) != 0) {
        return 1;
    }

    size_t i = 0;
    while (tokens[i].type != TOKEN_EOF) {
        printf("type: %d, value: %lf, variable: %s\n", tokens[i].type, tokens[i].value, tokens[i].variable != NULL ? tokens[i].variable : "не является переменной");
        ++i;
    }
    tokens_free(tokens, i);

    return 0;
}