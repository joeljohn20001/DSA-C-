#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX 100

struct Stack {
    int top;
    char arr[MAX];
};

struct IntStack {
    int top;
    int arr[MAX];
};

void initStack(struct Stack* stack) {
    stack->top = -1;
}

void initIntStack(struct IntStack* stack) {
    stack->top = -1;
}

int isEmpty(struct Stack* stack) {
    return stack->top == -1;
}

int isIntStackEmpty(struct IntStack* stack) {
    return stack->top == -1;
}

void push(struct Stack* stack, char value) {
    stack->arr[++stack->top] = value;
}

void pushInt(struct IntStack* stack, int value) {
    stack->arr[++stack->top] = value;
}

char pop(struct Stack* stack) {
    if (!isEmpty(stack)) {
        return stack->arr[stack->top--];
    }
    return '\0';
}

int popInt(struct IntStack* stack) {
    if (!isIntStackEmpty(stack)) {
        return stack->arr[stack->top--];
    }
    return -1;
}

char peek(struct Stack* stack) {
    return stack->arr[stack->top];
}

int precedence(char ch) {
    switch (ch) {
        case '+':
        case '-':
            return 1;
        case '*':
        case '/':
            return 2;
        case '^':
            return 3;
    }
    return 0;
}

void infixToPostfix(char* infix, char* postfix) {
    struct Stack stack;
    initStack(&stack);
    int i, j = 0;

    for (i = 0; infix[i] != '\0'; i++) {
        char ch = infix[i];

        if (isalnum(ch)) {
            postfix[j++] = ch;
        } else if (ch == '(') {
            push(&stack, ch);
        } else if (ch == ')') {
            while (!isEmpty(&stack) && peek(&stack) != '(') {
                postfix[j++] = pop(&stack);
            }
            pop(&stack);
        } else {
            while (!isEmpty(&stack) && precedence(peek(&stack)) >= precedence(ch)) {
                postfix[j++] = pop(&stack);
            }
            push(&stack, ch);
        }
    }

    while (!isEmpty(&stack)) {
        postfix[j++] = pop(&stack);
    }

    postfix[j] = '\0';
}

int evaluatePostfix(char* postfix) {
    struct IntStack stack;
    initIntStack(&stack);
    int i;

    for (i = 0; postfix[i] != '\0'; i++) {
        char ch = postfix[i];

        if (isdigit(ch)) {
            pushInt(&stack, ch - '0');
        } else {
            int val1 = popInt(&stack);
            int val2 = popInt(&stack);

            switch (ch) {
                case '+':
                    pushInt(&stack, val2 + val1);
                    break;
                case '-':
                    pushInt(&stack, val2 - val1);
                    break;
                case '*':
                    pushInt(&stack, val2 * val1);
                    break;
                case '/':
                    pushInt(&stack, val2 / val1);
                    break;
            }
        }
    }

    return popInt(&stack);
}

int isValidInfix(char* infix) {
    int i = 0;
    int prevWasOperator = 1;

    while (infix[i] != '\0') {
        char ch = infix[i];

        if (isalnum(ch)) {
            prevWasOperator = 0;
        } else if (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '^') {
            if (prevWasOperator) {
                printf("Invalid expression: Operator after another operator or at the beginning\n");
                return 0;
            }
            prevWasOperator = 1;
        } else if (ch == '(') {
            prevWasOperator = 1;
        } else if (ch == ')') {
            if (prevWasOperator) {
                printf("Invalid expression: Closing parenthesis without operand\n");
                return 0;
            }
            prevWasOperator = 0;
        } else {
            printf("Invalid character: %c\n", ch);
            return 0;
        }
        i++;
    }

    if (prevWasOperator) {
        printf("Invalid expression: Expression ends with an operator\n");
        return 0;
    }

    return 1;
}

int isValidPostfix(char* postfix) {
    struct IntStack stack;
    initIntStack(&stack);
    int i = 0;

    while (postfix[i] != '\0') {
        char ch = postfix[i];

        if (isdigit(ch)) {
            pushInt(&stack, ch - '0');
        } else if (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '^') {
            if (stack.top < 1) {
                printf("Invalid postfix expression: Not enough operands for operator %c\n", ch);
                return 0;
            }
            popInt(&stack);
            popInt(&stack);
            pushInt(&stack, 0);
        } else {
            printf("Invalid character in postfix expression: %c\n", ch);
            return 0;
        }

        i++;
    }

    if (stack.top != 0) {
        printf("Invalid postfix expression: Too many operands\n");
        return 0;
    }

    return 1;
}

int main() {
    char infix[MAX], postfix[MAX];

    printf("Enter an infix expression (e.g., D+(P+Q)*R): ");
    scanf("%s", infix);

    if (!isValidInfix(infix)) {
        printf("Invalid infix expression.\n");
        return 1;
    }

    infixToPostfix(infix, postfix);
    printf("Postfix expression: %s\n", postfix);

    printf("Enter postfix expression for evaluation (only numeric operands): ");
    scanf("%s", postfix);

    if (!isValidPostfix(postfix)) {
        printf("Invalid postfix expression.\n");
        return 1;
    }

    int result = evaluatePostfix(postfix);
    printf("Postfix evaluation result: %d\n", result);

    return 0;
}

