#include <stdio.h>
#include <ctype.h>
#include <math.h>
#include <string.h>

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
    ABS
} TokenType;

typedef struct {
    TokenType type;
    double value;
} Token;

int tokenizer(const char *expression, Token *tokens) {
    size_t j = 0;
    size_t i = 0;
    while (expression[i] != '\0') {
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
        if (isalpha((unsigned char)expression[i])) {
            if (expression[i] == 'e' && (!isalnum((unsigned char)expression[i+1]))) {
                tokens[j].type = CONST;
                tokens[j].value = exp(1.0);
                ++j;
                ++i;
                continue;
            }
            if ((strncmp(expression + i, "pi", 2) == 0) && (!isalnum((unsigned char)expression[i+2]))) {
                tokens[j].type = CONST;
                tokens[j].value = M_PI;
                ++j;
                i += 2;
                continue;
            }
            if ((strncmp(expression + i, "sin", 3) == 0) && (!isalnum((unsigned char)expression[i+3]))) {
                tokens[j].type = SIN;
                tokens[j].value = 0.0;
                ++j;
                i += 3;
                continue;
            }
            if ((strncmp(expression + i, "cos", 3) == 0) && (!isalnum((unsigned char)expression[i+3]))) {
                tokens[j].type = COS;
                tokens[j].value = 0.0;
                ++j;
                i += 3;
                continue;
            }
            if ((strncmp(expression + i, "tan", 3) == 0) && (!isalnum((unsigned char)expression[i+3]))) {
                tokens[j].type = TAN;
                tokens[j].value = 0.0;
                ++j;
                i += 3;
                continue;
            }
            if ((strncmp(expression + i, "sqrt", 4) == 0) && (!isalnum((unsigned char)expression[i+4]))) {
                tokens[j].type = SQRT;
                tokens[j].value = 0.0;
                ++j;
                i += 4;
                continue;
            }
            if ((strncmp(expression + i, "ln", 2) == 0) && (!isalnum((unsigned char)expression[i+2]))) {
                tokens[j].type = LN;
                tokens[j].value = 0.0;
                ++j;
                i += 2;
                continue;
            }
            if ((strncmp(expression + i, "log", 3) == 0) && (!isalnum((unsigned char)expression[i+3]))) {
                tokens[j].type = LOG;
                tokens[j].value = 0.0;
                ++j;
                i += 3;
                continue;
            }
            if ((strncmp(expression + i, "abs", 3) == 0) && (!isalnum((unsigned char)expression[i+3]))) {
                tokens[j].type = ABS;
                tokens[j].value = 0.0;
                ++j;
                i += 3;
                continue;
            }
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
            default:
                fprintf(stderr, "Неизвестный символ\n");
                return 1;
        }
        tokens[j].value = 0;
        ++j;
        ++i;
    }
    tokens[j].type = TOKEN_EOF;
    tokens[j].value = 0;
    return 0;
}

int main(void) {
    char expression[] = "ln(sin(cos(pi^2)))";
    size_t tokens_size = sizeof(expression) / sizeof(expression[0]);
    Token tokens[tokens_size];

    if (tokenizer(expression, tokens) != 0) {
        return 1;
    }

    for (size_t i = 0; tokens[i].type != TOKEN_EOF; ++i) {
        printf("type: %d, value: %lf\n", tokens[i].type, tokens[i].value);
    }

    return 0;
}