#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *left, *right;
    int lthread, rthread;
};

struct Node *root = NULL;

void insert(int key)
{
    struct Node *ptr = root;
    struct Node *parent = NULL;

    while (ptr != NULL)
    {
        if (key == ptr->data)
        {
            printf("Duplicate value not allowed\n");
            return;
        }

        parent = ptr;

        if (key < ptr->data)
        {
            if (ptr->lthread == 0)
                ptr = ptr->left;
            else
                break;
        }
        else
        {
            if (ptr->rthread == 0)
                ptr = ptr->right;
            else
                break;
        }
    }

    struct Node *newNode =
        (struct Node *)malloc(sizeof(struct Node));

    newNode->data = key;
    newNode->lthread = 1;
    newNode->rthread = 1;

    if (parent == NULL)
    {
        root = newNode;
        newNode->left = NULL;
        newNode->right = NULL;
    }
    else if (key < parent->data)
    {
        newNode->left = parent->left;
        newNode->right = parent;
        parent->lthread = 0;
        parent->left = newNode;
    }
    else
    {
        newNode->left = parent;
        newNode->right = parent->right;
        parent->rthread = 0;
        parent->right = newNode;
    }
}

struct Node *leftMost(struct Node *node)
{
    if (node == NULL)
        return NULL;

    while (node->lthread == 0)
        node = node->left;

    return node;
}

void inorder()
{
    struct Node *ptr = leftMost(root);

    printf("Inorder Traversal: ");

    while (ptr != NULL)
    {
        printf("%d ", ptr->data);

        if (ptr->rthread == 1)
            ptr = ptr->right;
        else
            ptr = leftMost(ptr->right);
    }

    printf("\n");
}

int main()
{
    int n, i, value;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    printf("Enter elements:\n");

    for (i = 0; i < n; i++)
    {
        scanf("%d", &value);
        insert(value);
    }

    inorder();

    return 0;
}
