/* Singly linked list: sort, reverse and concatenate */
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node *insertEnd(struct Node *head, int val) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = val;
    newNode->next = NULL;
    if (head == NULL)
        return newNode;
    struct Node *temp = head;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = newNode;
    return head;
}

struct Node *readList(int n) {
    struct Node *head = NULL;
    int val;
    for (int i = 0; i < n; i++) {
        scanf("%d", &val);
        head = insertEnd(head, val);
    }
    return head;
}

void display(struct Node *head) {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }
    for (struct Node *temp = head; temp != NULL; temp = temp->next)
        printf("%d -> ", temp->data);
    printf("NULL\n");
}

/* Bubble sort by swapping data */
void sortList(struct Node *head) {
    int swapped;
    struct Node *end = NULL;
    if (head == NULL)
        return;
    do {
        swapped = 0;
        struct Node *p = head;
        while (p->next != end) {
            if (p->data > p->next->data) {
                int t = p->data;
                p->data = p->next->data;
                p->next->data = t;
                swapped = 1;
            }
            p = p->next;
        }
        end = p;
    } while (swapped);
}

struct Node *reverseList(struct Node *head) {
    struct Node *prev = NULL, *curr = head, *next;
    while (curr != NULL) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    return prev;
}

struct Node *concatenate(struct Node *first, struct Node *second) {
    if (first == NULL)
        return second;
    struct Node *temp = first;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = second;
    return first;
}

int main() {
    int n1, n2;

    printf("Enter number of nodes in list 1: ");
    scanf("%d", &n1);
    printf("Enter %d elements: ", n1);
    struct Node *list1 = readList(n1);

    printf("Enter number of nodes in list 2: ");
    scanf("%d", &n2);
    printf("Enter %d elements: ", n2);
    struct Node *list2 = readList(n2);

    printf("\nList 1            : ");
    display(list1);
    printf("List 2            : ");
    display(list2);

    sortList(list1);
    printf("\nSorted List 1     : ");
    display(list1);

    list1 = reverseList(list1);
    printf("Reversed List 1   : ");
    display(list1);

    list1 = concatenate(list1, list2);
    printf("List 1 + List 2   : ");
    display(list1);

    return 0;
}
