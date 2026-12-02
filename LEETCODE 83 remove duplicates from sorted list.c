#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

/* LeetCode 83: Remove Duplicates from Sorted List */
struct ListNode *deleteDuplicates(struct ListNode *head) {
    struct ListNode *curr = head;

    while (curr != NULL && curr->next != NULL) {
        if (curr->val == curr->next->val) {
            struct ListNode *dup = curr->next;
            curr->next = dup->next;
            free(dup);
        } else {
            curr = curr->next;
        }
    }
    return head;
}

struct ListNode *buildList(int n) {
    struct ListNode *head = NULL, *tail = NULL;
    for (int i = 0; i < n; i++) {
        struct ListNode *node = (struct ListNode *)malloc(sizeof(struct ListNode));
        scanf("%d", &node->val);
        node->next = NULL;
        if (head == NULL)
            head = node;
        else
            tail->next = node;
        tail = node;
    }
    return head;
}

void printList(struct ListNode *head) {
    printf("[");
    for (struct ListNode *p = head; p != NULL; p = p->next)
        printf("%d%s", p->val, p->next ? "," : "");
    printf("]\n");
}

int main() {
    int n;

    printf("Enter number of nodes: ");
    scanf("%d", &n);
    printf("Enter %d sorted elements: ", n);
    struct ListNode *head = buildList(n);

    printf("Input : ");
    printList(head);
    head = deleteDuplicates(head);
    printf("Output: ");
    printList(head);
    return 0;
}
