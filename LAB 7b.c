/* Stack implementation using a singly linked list */
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node *top = NULL;

void push(int val) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed! Stack Overflow.\n");
        return;
    }
    newNode->data = val;
    newNode->next = top;
    top = newNode;
    printf("%d pushed onto the stack.\n", val);
}

void pop() {
    if (top == NULL) {
        printf("\nError: Stack Underflow, stack is empty\n");
        return;
    }
    struct Node *temp = top;
    top = top->next;
    printf("Popped value: %d\n", temp->data);
    free(temp);
}

void display() {
    if (top == NULL) {
        printf("\nStack is empty.\n");
        return;
    }
    printf("\nStack (top to bottom): ");
    for (struct Node *temp = top; temp != NULL; temp = temp->next)
        printf("%d ", temp->data);
    printf("\n");
}

int main() {
    int option, value;

    do {
        printf("\n=== STACK USING LINKED LIST ===\n");
        printf("1. Push\n");
        printf("2. Pop\n");
        printf("3. Display\n");
        printf("4. Exit\n");
        printf("Enter option (1-4): ");
        scanf("%d", &option);

        switch (option) {
        case 1:
            printf("Enter integer to push: ");
            scanf("%d", &value);
            push(value);
            break;
        case 2:
            pop();
            break;
        case 3:
            display();
            break;
        case 4:
            printf("Exiting program...\n");
            break;
        default:
            printf("Invalid option. Try again.\n");
        }
    } while (option != 4);

    while (top != NULL) {
        struct Node *temp = top;
        top = top->next;
        free(temp);
    }
    return 0;
}
