/* Queue implementation using a singly linked list */
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node *front = NULL;
struct Node *rear = NULL;

void enqueue(int val) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed! Queue Overflow.\n");
        return;
    }
    newNode->data = val;
    newNode->next = NULL;
    if (rear == NULL) {
        front = rear = newNode;
    } else {
        rear->next = newNode;
        rear = newNode;
    }
    printf("%d added to the queue.\n", val);
}

void dequeue() {
    if (front == NULL) {
        printf("\nError: Queue Underflow, queue is empty\n");
        return;
    }
    struct Node *temp = front;
    front = front->next;
    if (front == NULL)
        rear = NULL;
    printf("Removed value: %d\n", temp->data);
    free(temp);
}

void display() {
    if (front == NULL) {
        printf("\nQueue is empty.\n");
        return;
    }
    printf("\nQueue (front to rear): ");
    for (struct Node *temp = front; temp != NULL; temp = temp->next)
        printf("%d ", temp->data);
    printf("\n");
}

int main() {
    int option, value;

    do {
        printf("\n=== QUEUE USING LINKED LIST ===\n");
        printf("1. Enqueue\n");
        printf("2. Dequeue\n");
        printf("3. Display\n");
        printf("4. Exit\n");
        printf("Enter option (1-4): ");
        scanf("%d", &option);

        switch (option) {
        case 1:
            printf("Enter integer to enqueue: ");
            scanf("%d", &value);
            enqueue(value);
            break;
        case 2:
            dequeue();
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

    while (front != NULL)
        dequeue();
    return 0;
}
