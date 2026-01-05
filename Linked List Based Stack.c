#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

// ----------------- Stack (Linked List) -----------------
typedef struct Node {
    char data;
    struct Node *next;
} Node;

Node *top = NULL;

// Push a character
void push(char c) {
    Node *newNode = (Node*) malloc(sizeof(Node));
    newNode->data = c;
    newNode->next = top;
    top = newNode;
}

// Pop a character
char pop() {
    if (top == NULL) {
        return '\0';
    }
    Node *temp = top;
    char val = temp->data;
    top = top->next;
    free(temp);
    return val;
}

// Peek top element
char peek() {
    if (top == NULL)
        return '\0';
    return top->data;
}

int isEmpty() {
    return top == NULL;
}

// Precedence function
int precedence(char c) {
    if (c == '^')
        return 3;
    else if (c == '*' || c == '/')
        return 2;
    else if (c == '+' || c == '-')
        return 1;
    else
        return 0;
}

// ----------------- (i) INFIX → POSTFIX -----------------
void infixToPostfix(char infix[], char postfix[]) {
    top = NULL; // reset stack
    int i, k = 0;
    char c;

    for (i = 0; infix[i] != '\0'; i++) {
        c = infix[i];

        if (isalnum(c)) {
            postfix[k++] = c; // operand → output
        } 
        else if (c == '(') {
            push(c);
        } 
        else if (c == ')') {
            while (!isEmpty() && peek() != '(')
                postfix[k++] = pop();
            pop(); // remove '('
        } 
        else { // operator
            while (!isEmpty() && precedence(peek()) >= precedence(c))
                postfix[k++] = pop();
            push(c);
        }
    }

    while (!isEmpty())
        postfix[k++] = pop();

    postfix[k] = '\0';
}

// ----------------- (ii) POSTFIX EVALUATION -----------------
typedef struct Node2 {
    int data;
    struct Node2 *next;
} Node2;

Node2 *top2 = NULL;

void pushInt(int x) {
    Node2 *newNode = (Node2*) malloc(sizeof(Node2));
    newNode->data = x;
    newNode->next = top2;
    top2 = newNode;
}

int popInt() {
    if (top2 == NULL) {
        printf("Underflow\n");
        return 0;
    }
    Node2 *temp = top2;
    int val = temp->data;
    top2 = top2->next;
    free(temp);
    return val;
}

int evaluatePostfix(char exp[]) {
    top2 = NULL; // reset stack
    int i;
    char c;
    int val1, val2;

    for (i = 0; exp[i] != '\0'; i++) {
        c = exp[i];

        if (isdigit(c)) {
            pushInt(c - '0'); // single-digit operand
        } else {
            val2 = popInt();
            val1 = popInt();

            switch (c) {
                case '+': pushInt(val1 + val2); break;
                case '-': pushInt(val1 - val2); break;
                case '*': pushInt(val1 * val2); break;
                case '/': pushInt(val1 / val2); break;
                case '^': {
                    int res = 1;
                    for (int j = 0; j < val2; j++)
                        res *= val1;
                    pushInt(res);
                    break;
                }
            }
        }
    }
    return popInt();
}

// ----------------- MAIN FUNCTION -----------------
int main() {
    char infix[100], postfix[100];
    int choice;

    printf("1. Infix to Postfix\n2. Evaluate Postfix\nEnter choice: ");
    scanf("%d", &choice);
    getchar(); // clear newline

    switch (choice) {
        case 1:
            printf("Enter infix expression: ");
            gets(infix);
            infixToPostfix(infix, postfix);
            printf("Postfix: %s\n", postfix);
            break;

        case 2:
            printf("Enter postfix expression: ");
            gets(postfix);
            printf("Result: %d\n", evaluatePostfix(postfix));
            break;

        default:
            printf("Invalid choice\n");
    }

    return 0;
}