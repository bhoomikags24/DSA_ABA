#include <stdio.h>
#include <stdlib.h>

struct Node {
    int key;
    int npl;
    struct Node *left, *right;
};

int getNPL(struct Node *node) {
    if (node == NULL)
        return -1;

    return node->npl;
}

struct Node* merge(struct Node *h1, struct Node *h2) {
    struct Node *temp;

    if (h1 == NULL)
        return h2;

    if (h2 == NULL)
        return h1;

    if (h1->key > h2->key) {
        temp = h1;
        h1 = h2;
        h2 = temp;
    }

    h1->right = merge(h1->right, h2);

    if (getNPL(h1->left) < getNPL(h1->right)) {
        temp = h1->left;
        h1->left = h1->right;
        h1->right = temp;
    }

    h1->npl = getNPL(h1->right) + 1;

    return h1;
}

struct Node* insert(struct Node *root, int key) {
    struct Node *newNode =
        (struct Node*)malloc(sizeof(struct Node));

    if (newNode == NULL)
        return root;

    newNode->key = key;
    newNode->npl = 0;
    newNode->left = NULL;
    newNode->right = NULL;

    return merge(root, newNode);
}

struct Node* deleteMin(struct Node *root) {
    struct Node *newRoot;

    if (root == NULL) {
        printf("Tree is empty!\n");
        return NULL;
    }

    newRoot = merge(root->left, root->right);

    printf("Deleted minimum element: %d\n", root->key);

    free(root);

    return newRoot;
}

int main() {
    struct Node *root = NULL;
    int n, key, i;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements:\n");

    for (i = 0; i < n; i++) {
        scanf("%d", &key);
        root = insert(root, key);
    }

    if (root != NULL) {
        printf("Minimum Element: %d\n", root->key);
        root = deleteMin(root);

        if (root != NULL)
            printf("New Minimum Element: %d\n", root->key);
        else
            printf("Tree is empty.\n");
    }

    return 0;
}
