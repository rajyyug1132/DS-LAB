/*
 * Doubly linked list: find the adjacent pair with the minimum sum
 * (leftmost one on a tie) and replace the pair with a single node
 * holding their sum.
 */
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
};

struct Node *insertEnd(struct Node *head, int val) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = val;
    newNode->prev = NULL;
    newNode->next = NULL;
    if (head == NULL)
        return newNode;
    struct Node *temp = head;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = newNode;
    newNode->prev = temp;
    return head;
}

void display(struct Node *head) {
    for (struct Node *temp = head; temp != NULL; temp = temp->next)
        printf("%d ", temp->data);
    printf("\n");
}

struct Node *mergeMinPair(struct Node *head) {
    if (head == NULL || head->next == NULL) {
        printf("At least 2 nodes are needed to form a pair.\n");
        return head;
    }

    struct Node *best = head;
    int minSum = head->data + head->next->data;
    for (struct Node *p = head->next; p->next != NULL; p = p->next) {
        if (p->data + p->next->data < minSum) {
            minSum = p->data + p->next->data;
            best = p;
        }
    }

    printf("Minimum sum pair: (%d, %d) -> sum = %d\n",
           best->data, best->next->data, minSum);

    /* Keep the first node of the pair, store the sum, unlink the second */
    struct Node *second = best->next;
    best->data = minSum;
    best->next = second->next;
    if (second->next != NULL)
        second->next->prev = best;
    free(second);
    return head;
}

int main() {
    struct Node *head = NULL;
    int n, val;

    printf("Enter number of nodes: ");
    scanf("%d", &n);
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &val);
        head = insertEnd(head, val);
    }

    printf("Original list: ");
    display(head);

    head = mergeMinPair(head);

    printf("List after replacing the minimum sum pair: ");
    display(head);

    while (head != NULL) {
        struct Node *temp = head;
        head = head->next;
        free(temp);
    }
    return 0;
}
