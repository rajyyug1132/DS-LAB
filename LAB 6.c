#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node *head = NULL;

void createList(int n) {
    struct Node *tail = NULL;
    printf("Enter %d elements:\n", n);
    for (int i = 0; i < n; i++) {
        struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
        scanf("%d", &newNode->data);
        newNode->next = NULL;
        if (head == NULL)
            head = newNode;
        else
            tail->next = newNode;
        tail = newNode;
    }
}

void deleteFromBeginning() {
    if (head == NULL) {
        printf("\nList is empty. Deletion not possible.\n");
        return;
    }
    struct Node *temp = head;
    head = head->next;
    printf("Deleted %d from the beginning.\n", temp->data);
    free(temp);
}

void deleteFromEnd() {
    if (head == NULL) {
        printf("\nList is empty. Deletion not possible.\n");
        return;
    }
    if (head->next == NULL) {
        printf("Deleted %d from the end.\n", head->data);
        free(head);
        head = NULL;
        return;
    }
    struct Node *temp = head;
    while (temp->next->next != NULL)
        temp = temp->next;
    printf("Deleted %d from the end.\n", temp->next->data);
    free(temp->next);
    temp->next = NULL;
}

/* Positions start from 1 */
void deleteFromPosition(int pos) {
    if (head == NULL) {
        printf("\nList is empty. Deletion not possible.\n");
        return;
    }
    if (pos < 1) {
        printf("Invalid position!\n");
        return;
    }
    if (pos == 1) {
        deleteFromBeginning();
        return;
    }
    struct Node *prev = head;
    for (int i = 1; i < pos - 1 && prev->next != NULL; i++)
        prev = prev->next;

    if (prev->next == NULL) {
        printf("Position %d is out of range!\n", pos);
        return;
    }
    struct Node *target = prev->next;
    prev->next = target->next;
    printf("Deleted %d from position %d.\n", target->data, pos);
    free(target);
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
    int n, option, pos;

    printf("Enter number of nodes: ");
    scanf("%d", &n);
    createList(n);
    display();

    do {
        printf("\n=== SINGLY LINKED LIST: DELETION ===\n");
        printf("1. Delete from Beginning\n");
        printf("2. Delete from End\n");
        printf("3. Delete from Position\n");
        printf("4. Display\n");
        printf("5. Exit\n");
        printf("Enter option (1-5): ");
        scanf("%d", &option);

        switch (option) {
        case 1:
            deleteFromBeginning();
            break;
        case 2:
            deleteFromEnd();
            break;
        case 3:
            printf("Enter position: ");
            scanf("%d", &pos);
            deleteFromPosition(pos);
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

    while (head != NULL)
        deleteFromBeginning();
    return 0;
}
