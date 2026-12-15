#include <stdio.h>
#include <stdlib.h>

#define SIZE 10

struct Node {
    int data;
    struct Node *next;
};

struct Node *hashTable[SIZE];

void initialize() {
    int i;

    for (i = 0; i < SIZE; i++) {
        hashTable[i] = NULL;
    }
}

void insert(int key) {
    int index = key % SIZE;

    struct Node *newNode =
        (struct Node *)malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    newNode->data = key;
    newNode->next = hashTable[index];
    hashTable[index] = newNode;

    printf("%d inserted successfully.\n", key);
}

void display() {
    int i;
    struct Node *temp;

    printf("\nHash Table:\n");

    for (i = 0; i < SIZE; i++) {
        printf("Index %d: ", i);

        temp = hashTable[i];

        while (temp != NULL) {
            printf("%d -> ", temp->data);
            temp = temp->next;
        }

        printf("NULL\n");
    }
}

int main() {
    int n, key, i;

    initialize();

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements:\n");

    for (i = 0; i < n; i++) {
        scanf("%d", &key);
        insert(key);
    }

    display();

    return 0;
}
