/* Binary Search Tree: construct, traverse (inorder, preorder, postorder) and display */
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left;
    struct Node *right;
};

struct Node *root = NULL;

struct Node *createNode(int val) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = val;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

struct Node *insert(struct Node *node, int val) {
    if (node == NULL)
        return createNode(val);
    if (val < node->data)
        node->left = insert(node->left, val);
    else if (val > node->data)
        node->right = insert(node->right, val);
    else
        printf("%d already exists. Duplicates not allowed.\n", val);
    return node;
}

void inorder(struct Node *node) {
    if (node != NULL) {
        inorder(node->left);
        printf("%d ", node->data);
        inorder(node->right);
    }
}

void preorder(struct Node *node) {
    if (node != NULL) {
        printf("%d ", node->data);
        preorder(node->left);
        preorder(node->right);
    }
}

void postorder(struct Node *node) {
    if (node != NULL) {
        postorder(node->left);
        postorder(node->right);
        printf("%d ", node->data);
    }
}

/* Display the tree sideways: right subtree on top, root on the left */
void display(struct Node *node, int level) {
    if (node == NULL)
        return;
    display(node->right, level + 1);
    for (int i = 0; i < level; i++)
        printf("      ");
    printf("%d\n", node->data);
    display(node->left, level + 1);
}

void freeTree(struct Node *node) {
    if (node != NULL) {
        freeTree(node->left);
        freeTree(node->right);
        free(node);
    }
}

int main() {
    int n, option, val;

    printf("Enter number of elements: ");
    scanf("%d", &n);
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &val);
        root = insert(root, val);
    }

    do {
        printf("\n=== BINARY SEARCH TREE MENU ===\n");
        printf("1. Insert\n");
        printf("2. Inorder traversal\n");
        printf("3. Preorder traversal\n");
        printf("4. Postorder traversal\n");
        printf("5. Display tree\n");
        printf("6. Exit\n");
        printf("Enter option (1-6): ");
        scanf("%d", &option);

        switch (option) {
        case 1:
            printf("Enter value to insert: ");
            scanf("%d", &val);
            root = insert(root, val);
            break;
        case 2:
            if (root == NULL) printf("Tree is empty.\n");
            else { printf("Inorder  : "); inorder(root); printf("\n"); }
            break;
        case 3:
            if (root == NULL) printf("Tree is empty.\n");
            else { printf("Preorder : "); preorder(root); printf("\n"); }
            break;
        case 4:
            if (root == NULL) printf("Tree is empty.\n");
            else { printf("Postorder: "); postorder(root); printf("\n"); }
            break;
        case 5:
            if (root == NULL) printf("Tree is empty.\n");
            else { printf("Tree (rotated 90 degrees, root on the left):\n"); display(root, 0); }
            break;
        case 6:
            printf("Exiting program...\n");
            break;
        default:
            printf("Invalid option. Try again.\n");
        }
    } while (option != 6);

    freeTree(root);
    return 0;
}
