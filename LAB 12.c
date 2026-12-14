/* Hashing with linear probing
   Hash function H(K) = K mod m, collisions resolved by linear probing */
#include <stdio.h>
#define MAX 20
#define EMPTY -1

int HT[MAX];
int m;

int hash(int key) {
    return key % m;
}

void insert(int key) {
    int index = hash(key);
    for (int i = 0; i < m; i++) {
        int pos = (index + i) % m;
        if (HT[pos] == key) {
            printf("Key %d already exists at address %d.\n", key, pos);
            return;
        }
        if (HT[pos] == EMPTY) {
            HT[pos] = key;
            if (i == 0)
                printf("Key %d inserted at address %d.\n", key, pos);
            else
                printf("Collision at address %d. Key %d inserted at address %d after %d probe(s).\n",
                       index, key, pos, i);
            return;
        }
    }
    printf("Hash table is full. Key %d cannot be inserted.\n", key);
}

void search(int key) {
    int index = hash(key);
    for (int i = 0; i < m; i++) {
        int pos = (index + i) % m;
        if (HT[pos] == EMPTY)
            break;
        if (HT[pos] == key) {
            printf("Key %d found at address %d.\n", key, pos);
            return;
        }
    }
    printf("Key %d not found.\n", key);
}

void display() {
    printf("\nAddress\tKey\n");
    for (int i = 0; i < m; i++) {
        if (HT[i] == EMPTY)
            printf("%d\t--\n", i);
        else
            printf("%d\t%d\n", i, HT[i]);
    }
}

int main() {
    int option, key;

    printf("Enter size of hash table m (max %d): ", MAX);
    scanf("%d", &m);
    if (m < 1 || m > MAX) {
        printf("Invalid table size.\n");
        return 0;
    }
    for (int i = 0; i < m; i++)
        HT[i] = EMPTY;

    do {
        printf("\n=== HASHING (LINEAR PROBING) MENU ===\n");
        printf("1. Insert key\n");
        printf("2. Search key\n");
        printf("3. Display hash table\n");
        printf("4. Exit\n");
        printf("Enter option (1-4): ");
        scanf("%d", &option);

        switch (option) {
        case 1:
            printf("Enter key (non-negative integer): ");
            scanf("%d", &key);
            if (key < 0) printf("Key must be non-negative.\n");
            else insert(key);
            break;
        case 2:
            printf("Enter key to search: ");
            scanf("%d", &key);
            search(key);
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
