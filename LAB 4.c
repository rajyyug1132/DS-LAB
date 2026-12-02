#include <stdio.h>

#define CAP 4

int CQ_ARR[CAP];
int front = -1;
int rear = -1;

int isFull() {
    return (rear + 1) % CAP == front;
}

int isEmpty() {
    return front == -1;
}

void insert(int val) {
    if (isFull()) {
        printf("\nError: Circular Queue Overflow, cannot insert %d\n", val);
        return;
    }
    if (isEmpty())
        front = 0;
    rear = (rear + 1) % CAP;
    CQ_ARR[rear] = val;
    printf("%d inserted at index %d.\n", val, rear);
}

int delete() {
    if (isEmpty()) {
        printf("\nError: Circular Queue Underflow, queue is empty\n");
        return -1;
    }
    int removed = CQ_ARR[front];
    if (front == rear) {
        /* last element removed, reset queue */
        front = -1;
        rear = -1;
    } else {
        front = (front + 1) % CAP;
    }
    return removed;
}

void display() {
    if (isEmpty()) {
        printf("\nCircular Queue is empty.\n");
        return;
    }
    printf("\nCircular Queue contents (front -> rear):\n");
    int i = front;
    while (1) {
        printf("%d ", CQ_ARR[i]);
        if (i == rear)
            break;
        i = (i + 1) % CAP;
    }
    printf("\nFront index: %d, Rear index: %d\n", front, rear);
}

int main() {
    int option, value, result;

    do {
        printf("\n=== CIRCULAR QUEUE MENU ===\n");
        printf("1. Insert\n");
        printf("2. Delete\n");
        printf("3. Display\n");
        printf("4. Exit\n");
        printf("Enter option (1-4): ");
        scanf("%d", &option);

        switch (option) {
        case 1:
            printf("Enter integer to insert: ");
            scanf("%d", &value);
            insert(value);
            break;
        case 2:
            result = delete();
            if (result != -1)
                printf("Deleted value: %d\n", result);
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

    return 0;
}
