#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_N 50
#define MAX_K 20

typedef struct Node {
    int value;
    struct Node* left;
    struct Node* right;
} Node;

Node* insertNode(Node* root, int value) {
    if (root == NULL) {
        root = (Node*)malloc(sizeof(Node));
        root->value = value;
        root->left = root->right = NULL;
    } else if (value < root->value) {
        root->left = insertNode(root->left, value);
    } else {
        root->right = insertNode(root->right, value);
    }
    return root;
}

void inorderTraversal(Node* root, char* shape, int* index) {
    if (root == NULL) {
        shape[(*index)++] = 'N';
        return;
    }
    shape[(*index)++] = 'L';
    inorderTraversal(root->left, shape, index);
    shape[(*index)++] = 'R';
    inorderTraversal(root->right, shape, index);
}

void freeTree(Node* root) {
    if (root == NULL)
        return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main() {
    int n, k;
    scanf("%d %d", &n, &k);

    char shapes[MAX_N][MAX_K * 2 + 1];
    int count = 0;

    for (int i = 0; i < n; i++) {
        Node* root = NULL;
        for (int j = 0; j < k; j++) {
            int value;
            scanf("%d", &value);
            root = insertNode(root, value);
        }

        char shape[MAX_K * 2 + 1];
        int index = 0;
        inorderTraversal(root, shape, &index);
        shape[index] = '\0';

        int found = 0;
        for (int j = 0; j < count; j++) {
            if (strcmp(shapes[j], shape) == 0) {
                found = 1;
                break;
            }
        }
        if (!found) {
            strcpy(shapes[count++], shape);
        }

        freeTree(root);
    }

    printf("%d\n", count);

    return 0;
}