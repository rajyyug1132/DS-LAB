#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

/* LeetCode 203: Remove Linked List Elements */
struct ListNode *removeElements(struct ListNode *head, int val) {
    struct ListNode dummy;
    dummy.next = head;
    struct ListNode *curr = &dummy;

    while (curr->next != NULL) {
        if (curr->next->val == val) {
            struct ListNode *del = curr->next;
            curr->next = del->next;
            free(del);
        } else {
            curr = curr->next;
        }
    }
    return dummy.next;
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
    int n, val;

    printf("Enter number of nodes: ");
    scanf("%d", &n);
    printf("Enter %d elements: ", n);
    struct ListNode *head = buildList(n);
    printf("Enter val to remove: ");
    scanf("%d", &val);

    printf("Input : ");
    printList(head);
    head = removeElements(head, val);
    printf("Output: ");
    printList(head);
    return 0;
}
