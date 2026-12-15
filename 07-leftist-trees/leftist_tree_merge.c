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

void inorder(struct Node *root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->key);
        inorder(root->right);
    }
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

    printf("Inorder Traversal: ");
    inorder(root);

    printf("\nMinimum Element: %d\n", root->key);

    return 0;
}
