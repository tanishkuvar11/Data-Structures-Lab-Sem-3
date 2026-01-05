#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

char stack[MAX];
int top = -1;

// Basic Stack Operations
void push(char c) {
    if (top == MAX - 1)
        printf("Stack overflow!\n");
    else
        stack[++top] = c;
}

char pop() {
    if (top == -1) {
        printf("Stack underflow!\n");
        return '\0';
    }
    return stack[top--];
}

int isEmpty() {
    return top == -1;
}

// ------------------ (i) Palindrome Check ------------------
int isPalindrome(char str[]) {
    int i;
    top = -1; // reset stack

    int len = strlen(str);

    // Push all characters (ignoring spaces/punctuation)
    for (i = 0; i < len; i++) {
        if (isalpha(str[i]))
            push(tolower(str[i]));
    }

    // Compare popping with forward string
    for (i = 0; i < len; i++) {
        if (isalpha(str[i])) {
            char ch = pop();
            if (tolower(str[i]) != ch)
                return 0;
        }
    }

    return 1;
}

// ------------------ (ii) Parenthesis Matching ------------------
int checkParentheses(char expr[]) {
    int i;
    top = -1; // reset stack

    for (i = 0; expr[i] != '\0'; i++) {
        char ch = expr[i];

        if (ch == '(' || ch == '{' || ch == '[')
            push(ch);

        else if (ch == ')' || ch == '}' || ch == ']') {
            if (isEmpty())
                return 0;

            char temp = pop();

            if ((ch == ')' && temp != '(') ||
                (ch == '}' && temp != '{') ||
                (ch == ']' && temp != '['))
                return 0;
        }
    }

    return isEmpty(); // if empty, all brackets matched
}

// ------------------ Main Function ------------------
int main() {
    char str[MAX], expr[MAX];
    int choice;

    printf("1. Check Palindrome\n2. Check Parentheses\nEnter choice: ");
    scanf("%d", &choice);
    getchar(); // clear newline

    switch (choice) {
        case 1:
            printf("Enter string: ");
            gets(str);
            if (isPalindrome(str))
                printf("Palindrome\n");
            else
                printf("Not a palindrome\n");
            break;

        case 2:
            printf("Enter expression: ");
            gets(expr);
            if (checkParentheses(expr))
                printf("Parentheses are balanced\n");
            else
                printf("Parentheses are NOT balanced\n");
            break;

        default:
            printf("Invalid choice\n");
    }

    return 0;
}