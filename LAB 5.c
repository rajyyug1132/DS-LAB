#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node *head = NULL;

struct Node *createNode(int val) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = val;
    newNode->next = NULL;
    return newNode;
}

void insertAtBeginning(int val) {
    struct Node *newNode = createNode(val);
    newNode->next = head;
    head = newNode;
    printf("%d inserted at the beginning.\n", val);
}

void insertAtEnd(int val) {
    struct Node *newNode = createNode(val);
    if (head == NULL) {
        head = newNode;
    } else {
        struct Node *temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
    printf("%d inserted at the end.\n", val);
}

/* Positions start from 1 */
void insertAtPosition(int val, int pos) {
    if (pos < 1) {
        printf("Invalid position!\n");
        return;
    }
    if (pos == 1) {
        insertAtBeginning(val);
        return;
    }
    struct Node *temp = head;
    for (int i = 1; i < pos - 1 && temp != NULL; i++)
        temp = temp->next;

    if (temp == NULL) {
        printf("Position %d is out of range!\n", pos);
        return;
    }
    struct Node *newNode = createNode(val);
    newNode->next = temp->next;
    temp->next = newNode;
    printf("%d inserted at position %d.\n", val, pos);
}

void display() {
    if (head == NULL) {
        printf("\nList is empty.\n");
        return;
    }
    printf("\nLinked List: ");
    for (struct Node *temp = head; temp != NULL; temp = temp->next)
        printf("%d -> ", temp->data);
    printf("NULL\n");
}

int main() {
    int option, value, pos;

    do {
        printf("\n=== SINGLY LINKED LIST: INSERTION ===\n");
        printf("1. Insert at Beginning\n");
        printf("2. Insert at End\n");
        printf("3. Insert at Position\n");
        printf("4. Display\n");
        printf("5. Exit\n");
        printf("Enter option (1-5): ");
        scanf("%d", &option);

        switch (option) {
        case 1:
            printf("Enter data: ");
            scanf("%d", &value);
            insertAtBeginning(value);
            break;
        case 2:
            printf("Enter data: ");
            scanf("%d", &value);
            insertAtEnd(value);
            break;
        case 3:
            printf("Enter data: ");
            scanf("%d", &value);
            printf("Enter position: ");
            scanf("%d", &pos);
            insertAtPosition(value, pos);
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

    while (head != NULL) {
        struct Node *temp = head;
        head = head->next;
        free(temp);
    }
    return 0;
}
