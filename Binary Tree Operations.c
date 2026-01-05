    #include <stdio.h>
#include <stdlib.h>

#define MAX 100

// Structure for a tree node
struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};

// Stack for iterative traversals
struct Stack {
    struct Node* arr[MAX];
    int top;
};

// Stack operations
void initStack(struct Stack* s) {
    s->top = -1;
}

int isEmpty(struct Stack* s) {
    return s->top == -1;
}

void push(struct Stack* s, struct Node* node) {
    s->arr[++(s->top)] = node;
}

struct Node* pop(struct Stack* s) {
    if (isEmpty(s)) return NULL;
    return s->arr[(s->top)--];
}

struct Node* peek(struct Stack* s) {
    if (isEmpty(s)) return NULL;
    return s->arr[s->top];
}

// Create a new node
struct Node* newNode(int data) {
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    node->data = data;
    node->left = node->right = NULL;
    return node;
}

// i) Inorder Traversal (Iterative)
void inorder(struct Node* root) {
    struct Stack s;
    initStack(&s);
    struct Node* curr = root;

    while (curr != NULL || !isEmpty(&s)) {
        while (curr != NULL) {
            push(&s, curr);
            curr = curr->left;
        }
        curr = pop(&s);
        printf("%d ", curr->data);
        curr = curr->right;
    }
}

// ii) Preorder Traversal (Iterative)
void preorder(struct Node* root) {
    if (root == NULL) return;

    struct Stack s;
    initStack(&s);
    push(&s, root);

    while (!isEmpty(&s)) {
        struct Node* curr = pop(&s);
        printf("%d ", curr->data);

        if (curr->right)
            push(&s, curr->right);
        if (curr->left)
            push(&s, curr->left);
    }
}

// iii) Postorder Traversal (Iterative)
void postorder(struct Node* root) {
    if (root == NULL) return;

    struct Stack s1, s2;
    initStack(&s1);
    initStack(&s2);
    push(&s1, root);

    while (!isEmpty(&s1)) {
        struct Node* curr = pop(&s1);
        push(&s2, curr);

        if (curr->left)
            push(&s1, curr->left);
        if (curr->right)
            push(&s1, curr->right);
    }

    while (!isEmpty(&s2)) {
        struct Node* curr = pop(&s2);
        printf("%d ", curr->data);
    }
}

// iv) Print parent of a given element
void printParent(struct Node* root, int key) {
    if (root == NULL) return;
    if ((root->left && root->left->data == key) ||
        (root->right && root->right->data == key)) {
        printf("Parent of %d is %d\n", key, root->data);
        return;
    }
    printParent(root->left, key);
    printParent(root->right, key);
}

// v) Print depth (height) of the tree
int height(struct Node* root) {
    if (root == NULL) return 0;
    int leftH = height(root->left);
    int rightH = height(root->right);
    return (leftH > rightH ? leftH : rightH) + 1;
}

// vi) Print ancestors of a given element
int printAncestors(struct Node* root, int key) {
    if (root == NULL) return 0;
    if (root->data == key) return 1;

    if (printAncestors(root->left, key) || printAncestors(root->right, key)) {
        printf("%d ", root->data);
        return 1;
    }
    return 0;
}

// vii) Count number of leaf nodes
int countLeaves(struct Node* root) {
    if (root == NULL) return 0;
    if (root->left == NULL && root->right == NULL)
        return 1;
    return countLeaves(root->left) + countLeaves(root->right);
}

// Driver code
int main() {
    /* Constructing the following tree:
              1
            /   \
           2     3
          / \   / \
         4  5  6   7
    */
    struct Node* root = newNode(1);
    root->left = newNode(2);
    root->right = newNode(3);
    root->left->left = newNode(4);
    root->left->right = newNode(5);
    root->right->left = newNode(6);
    root->right->right = newNode(7);

    printf("Inorder (Iterative): ");
    inorder(root);
    printf("\n");

    printf("Preorder (Iterative): ");
    preorder(root);
    printf("\n");

    printf("Postorder (Iterative): ");
    postorder(root);
    printf("\n");

    printParent(root, 5);

    printf("Height of tree: %d\n", height(root));

    printf("Ancestors of 5: ");
    printAncestors(root, 5);
    printf("\n");

    printf("Number of leaf nodes: %d\n", countLeaves(root));

    return 0;
}
