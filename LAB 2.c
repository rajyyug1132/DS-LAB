#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define SIZE 100

char OP_STACK[SIZE];
int top = -1;

void push(char c) {
    OP_STACK[++top] = c;
}

char pop() {
    return OP_STACK[top--];
}

char peek() {
    return OP_STACK[top];
}

int precedence(char op) {
    switch (op) {
    case '^':
        return 3;
    case '*':
    case '/':
        return 2;
    case '+':
    case '-':
        return 1;
    }
    return 0;
}

int isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

/* Returns 1 on success, 0 if the expression is invalid */
int infixToPostfix(char *infix, char *postfix) {
    int k = 0;

    for (int i = 0; infix[i] != '\0'; i++) {
        char c = infix[i];

        if (c == ' ' || c == '\n')
            continue;

        if (isalnum(c)) {
            postfix[k++] = c;
        } else if (c == '(') {
            push(c);
        } else if (c == ')') {
            while (top != -1 && peek() != '(')
                postfix[k++] = pop();
            if (top == -1)
                return 0; /* unmatched ')' */
            pop(); /* discard '(' */
        } else if (isOperator(c)) {
            /* '^' is right associative, the others are left associative */
            while (top != -1 && peek() != '(' &&
                   (precedence(peek()) > precedence(c) ||
                    (precedence(peek()) == precedence(c) && c != '^')))
                postfix[k++] = pop();
            push(c);
        } else {
            return 0; /* invalid character */
        }
    }

    while (top != -1) {
        if (peek() == '(')
            return 0; /* unmatched '(' */
        postfix[k++] = pop();
    }
    postfix[k] = '\0';
    return 1;
}

int main() {
    char infix[SIZE], postfix[SIZE];

    printf("Enter infix expression: ");
    fgets(infix, SIZE, stdin);

    if (infixToPostfix(infix, postfix))
        printf("Postfix expression: %s\n", postfix);
    else
        printf("Invalid infix expression.\n");

    return 0;
}
