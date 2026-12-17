#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key;
    int height;
    struct Node *left, *right;
} Node;

int height(Node *n) { return n ? n->height : 0; }
int max(int a, int b) { return a > b ? a : b; }
int getBalance(Node *n) { return n ? height(n->left) - height(n->right) : 0; }

Node *newNode(int key) {
    Node *n = (Node *)malloc(sizeof(Node));
    n->key = key;
    n->left = n->right = NULL;
    n->height = 1;
    return n;
}

Node *rightRotate(Node *y) {
    Node *x = y->left;
    Node *T2 = x->right;
    x->right = y;
    y->left = T2;
    y->height = 1 + max(height(y->left), height(y->right));
    x->height = 1 + max(height(x->left), height(x->right));
    return x;
}

Node *leftRotate(Node *x) {
    Node *y = x->right;
    Node *T2 = y->left;
    y->left = x;
    x->right = T2;
    x->height = 1 + max(height(x->left), height(x->right));
    y->height = 1 + max(height(y->left), height(y->right));
    return y;
}

Node *insert(Node *node, int key) {
    if (node == NULL) return newNode(key);
    if (key < node->key)       node->left  = insert(node->left, key);
    else if (key > node->key)  node->right = insert(node->right, key);
    else                       return node;

    node->height = 1 + max(height(node->left), height(node->right));
    int balance = getBalance(node);

    if (balance > 1 && key < node->left->key) {
        printf("  [Imbalance at %d: LL -> right rotate]\n", node->key);
        return rightRotate(node);
    }
    if (balance < -1 && key > node->right->key) {
        printf("  [Imbalance at %d: RR -> left rotate]\n", node->key);
        return leftRotate(node);
    }
    if (balance > 1 && key > node->left->key) {
        printf("  [Imbalance at %d: LR -> left then right rotate]\n", node->key);
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    if (balance < -1 && key < node->right->key) {
        printf("  [Imbalance at %d: RL -> right then left rotate]\n", node->key);
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }
    return node;
}

void inorder(Node *root) {
    if (!root) return;
    inorder(root->left);
    printf("%d ", root->key);
    inorder(root->right);
}

void preorder(Node *root) {
    if (!root) return;
    printf("%d ", root->key);
    preorder(root->left);
    preorder(root->right);
}

void freeTree(Node *root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main(void) {
    Node *root = NULL;
    int choice, key;
    int demo[] = {10, 20, 30, 40, 50, 25};
    int n = sizeof(demo) / sizeof(demo[0]);

    printf("=== Demo inserts ===\n");
    for (int i = 0; i < n; i++) {
        printf("Insert %d\n", demo[i]);
        root = insert(root, demo[i]);
    }
    printf("Inorder  : "); inorder(root);  printf("\n");
    printf("Preorder : "); preorder(root); printf("\n");
    printf("Root = %d, height = %d\n\n", root->key, root->height);

    do {
        printf("1) Insert  2) Show  0) Exit : ");
        if (scanf("%d", &choice) != 1) break;
        if (choice == 1) {
            printf("Enter key: ");
            scanf("%d", &key);
            root = insert(root, key);
        } else if (choice == 2) {
            printf("Inorder  : "); inorder(root);  printf("\n");
            printf("Preorder : "); preorder(root); printf("\n");
        }
    } while (choice != 0);

    freeTree(root);
    return 0;
}
