#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX 100

char charStack[MAX];
int charTop = -1;

int intStack[MAX];
int intTop = -1;

void pushChar(char c) {
    if (charTop < MAX - 1) charStack[++charTop] = c;
}

char popChar() {
    return (charTop >= 0) ? charStack[charTop--] : '\0';
}

char peekChar() {
    return (charTop >= 0) ? charStack[charTop] : '\0';
}

int precedence(char op) {
    if (op == '^') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

void infixToPostfix(const char *infix, char *postfix) {
    int j = 0;
    charTop = -1;

    for (int i = 0; infix[i] != '\0'; i++) {
        char ch = infix[i];
        if (isspace(ch)) continue;

        if (isalnum(ch)) {
            postfix[j++] = ch;
        } else if (ch == '(') {
            pushChar(ch);
        } else if (ch == ')') {
            while (charTop != -1 && peekChar() != '(') {
                postfix[j++] = popChar();
            }
            if (peekChar() == '(') popChar();
        } else {
            while (charTop != -1 && peekChar() != '(' &&
                   precedence(peekChar()) >= precedence(ch)) {
                postfix[j++] = popChar();
            }
            pushChar(ch);
        }
    }

    while (charTop != -1) {
        postfix[j++] = popChar();
    }
    postfix[j] = '\0';
}

void pushInt(int val) {
    if (intTop < MAX - 1) intStack[++intTop] = val;
}

int popInt() {
    return (intTop >= 0) ? intStack[intTop--] : 0;
}

int powerInt(int base, int exp) {
    int res = 1;
    for (int i = 0; i < exp; i++) res *= base;
    return res;
}

int evaluatePostfixSingleDigit(const char *postfix) {
    intTop = -1;
    for (int i = 0; postfix[i] != '\0'; i++) {
        char ch = postfix[i];
        if (isdigit(ch)) {
            pushInt(ch - '0');
        } else if (isalpha(ch)) {
            int val;
            printf("Enter value for %c: ", ch);
            scanf("%d", &val);
            pushInt(val);
        } else {
            int b = popInt();
            int a = popInt();
            switch (ch) {
                case '+': pushInt(a + b); break;
                case '-': pushInt(a - b); break;
                case '*': pushInt(a * b); break;
                case '/': pushInt(b != 0 ? a / b : 0); break;
                case '^': pushInt(powerInt(a, b)); break;
            }
        }
    }
    return popInt();
}

int main() {
    const char *testExpr = "(2+3)*4-6/2";
    char postfix[MAX];

    infixToPostfix(testExpr, postfix);
    int result = evaluatePostfixSingleDigit(postfix);

    printf("Infix Expression  : %s\n", testExpr);
    printf("Postfix Expression: %s\n", postfix);
    printf("Evaluated Result  : %d\n", result);
    return 0;
}
