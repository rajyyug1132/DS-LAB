#include <stdio.h>
#include <stdbool.h>
#include <string.h>

/* LeetCode 20: Valid Parentheses */
bool isValid(char *s) {
    int n = strlen(s);
    char stack[n + 1];
    int top = -1;

    for (int i = 0; i < n; i++) {
        char c = s[i];
        if (c == '(' || c == '[' || c == '{') {
            stack[++top] = c;
        } else {
            if (top == -1)
                return false;
            char open = stack[top--];
            if ((c == ')' && open != '(') ||
                (c == ']' && open != '[') ||
                (c == '}' && open != '{'))
                return false;
        }
    }
    return top == -1;
}

int main() {
    char s[100];

    printf("Enter the bracket string: ");
    scanf("%99s", s);

    printf("Output: %s\n", isValid(s) ? "true" : "false");
    return 0;
}
