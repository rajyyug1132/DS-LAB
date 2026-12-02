#include <stdio.h>
#include <stdlib.h>

#define SIZE 5

int STACK_ARR[SIZE];
int top = -1;

void push(int val) {
    if (top == SIZE - 1) {
        printf("\nError: Stack Overflow, cannot push %d\n", val);
        return;
    }
    STACK_ARR[++top] = val;
    printf("%d pushed onto the stack.\n", val);
}

int pop() {
    if (top == -1) {
        printf("\nError: Stack Underflow, stack is empty\n");
        return -1;
    }
    return STACK_ARR[top--];
}

void peek() {
    if (top == -1)
        printf("\nStack is empty, nothing at the top.\n");
    else
        printf("Top element: %d\n", STACK_ARR[top]);
}

void display() {
    if (top == -1) {
        printf("\nStack is empty.\n");
        return;
    }
    printf("\nStack contents (top to bottom):\n");
    for (int i = top; i >= 0; i--)
        printf("%d\n", STACK_ARR[i]);
}

int main() {
    int option, value, result;

    do {
        printf("\n=== STACK MENU ===\n");
        printf("1. Push\n");
        printf("2. Pop\n");
        printf("3. Peek\n");
        printf("4. Display\n");
        printf("5. Exit\n");
        printf("Enter option (1-5): ");
        scanf("%d", &option);

        switch (option) {
        case 1:
            printf("Enter integer to push: ");
            scanf("%d", &value);
            push(value);
            break;
        case 2:
            result = pop();
            if (result != -1)
                printf("Popped value: %d\n", result);
            break;
        case 3:
            peek();
            break;
        case 4:
            display();
            break;
        case 5:
            printf("Exiting program...\n");
            break;
        default:
            printf("Invalid option. Try again.\n");
        }
    } while (option != 5);

    return 0;
}
