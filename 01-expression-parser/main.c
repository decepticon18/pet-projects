#include <stdio.h>
#include <ctype.h>

typedef enum {
    NUMBER,
    PLUS,
    MINUS,
    MUL,
    DIV,
    POW,
    LBRACKET,
    RBRACKET,
    TOKEN_EOF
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
        if (isdigit((unsigned char)expression[i])) {
            double value = 0;
            while (isdigit((unsigned char)expression[i]) != 0) {
                value = value * 10 + (expression[i] - '0');
                ++i;
            }
            tokens[j].type = NUMBER;
            tokens[j].value = value;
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
            default:
                fprintf(stderr, "Неизвестный символ: %c\n", expression[i]);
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
    char expression[] = "(42357 +32) * 5 / 10";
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