/* Doubly linked list: create, insert to the left of a node, delete by value, display */
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
};

struct Node *head = NULL;

struct Node *createNode(int val) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = val;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

void createList(int n) {
    struct Node *tail = NULL;
    int val;
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &val);
        struct Node *newNode = createNode(val);
        if (head == NULL) {
            head = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
        }
        tail = newNode;
    }
}

void insertLeft(int key, int val) {
    struct Node *temp = head;
    while (temp != NULL && temp->data != key)
        temp = temp->next;

    if (temp == NULL) {
        printf("Node %d not found. Insertion not possible.\n", key);
        return;
    }
    struct Node *newNode = createNode(val);
    newNode->next = temp;
    newNode->prev = temp->prev;
    if (temp->prev != NULL)
        temp->prev->next = newNode;
    else
        head = newNode; /* inserted before the first node */
    temp->prev = newNode;
    printf("%d inserted to the left of %d.\n", val, key);
}

void deleteValue(int key) {
    struct Node *temp = head;
    while (temp != NULL && temp->data != key)
        temp = temp->next;

    if (temp == NULL) {
        printf("Node %d not found. Deletion not possible.\n", key);
        return;
    }
    if (temp->prev != NULL)
        temp->prev->next = temp->next;
    else
        head = temp->next;
    if (temp->next != NULL)
        temp->next->prev = temp->prev;
    free(temp);
    printf("Node %d deleted.\n", key);
}

void display() {
    if (head == NULL) {
        printf("\nList is empty.\n");
        return;
    }
    struct Node *temp = head, *last = NULL;
    printf("\nForward : NULL <-> ");
    while (temp != NULL) {
        printf("%d <-> ", temp->data);
        last = temp;
        temp = temp->next;
    }
    printf("NULL\n");

    printf("Backward: NULL <-> ");
    while (last != NULL) {
        printf("%d <-> ", last->data);
        last = last->prev;
    }
    printf("NULL\n");
}

int main() {
    int n, option, key, value;

    printf("Enter number of nodes: ");
    scanf("%d", &n);
    createList(n);
    display();

    do {
        printf("\n=== DOUBLY LINKED LIST MENU ===\n");
        printf("1. Insert to the left of a node\n");
        printf("2. Delete node by value\n");
        printf("3. Display\n");
        printf("4. Exit\n");
        printf("Enter option (1-4): ");
        scanf("%d", &option);

        switch (option) {
        case 1:
            printf("Enter value of existing node: ");
            scanf("%d", &key);
            printf("Enter new value to insert: ");
            scanf("%d", &value);
            insertLeft(key, value);
            break;
        case 2:
            printf("Enter value to delete: ");
            scanf("%d", &key);
            deleteValue(key);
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

    while (head != NULL) {
        struct Node *temp = head;
        head = head->next;
        free(temp);
    }
    return 0;
}
