#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 100

typedef struct {
    char data[MAX_SIZE];
    int top;
} CharStack;

void initCharStack(CharStack *s) {
    s->top = -1;
}

int isCharStackEmpty(CharStack *s) {
    return s->top == -1;
}

void pushChar(CharStack *s, char c) {
    s->data[++s->top] = c;
}

char popChar(CharStack *s) {
    if (isCharStackEmpty(s)) return '\0';
    return s->data[s->top--];
}

char peekChar(CharStack *s) {
    if (isCharStackEmpty(s)) return '\0';
    return s->data[s->top];
}

int precedence(char op) {
    switch (op) {
        case '+':
        case '-':
            return 1;
        case '*':
        case '/':
        case '%':
            return 2;
        case '^':
            return 3;
    }
    return 0;
}

int isLeftAssociative(char op) {
    return op != '^';
}

int isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '%' || c == '^';
}

void infixToPostfix(const char *infix, char *postfix) {
    CharStack opStack;
    initCharStack(&opStack);
    
    int j = 0;
    int i = 0;
    
    while (infix[i] != '\0') {
        char c = infix[i];
        
        if (c == ' ') {
            i++;
            continue;
        }
        
        if (isalnum(c)) {
            while (isalnum(infix[i])) {
                postfix[j++] = infix[i++];
            }
            postfix[j++] = ' ';
            continue;
        }
        
        if (c == '(') {
            pushChar(&opStack, c);
        }
        else if (c == ')') {
            while (!isCharStackEmpty(&opStack) && peekChar(&opStack) != '(') {
                postfix[j++] = popChar(&opStack);
                postfix[j++] = ' ';
            }
            popChar(&opStack);
        }
        else if (isOperator(c)) {
            while (!isCharStackEmpty(&opStack) && 
                   peekChar(&opStack) != '(' &&
                   (precedence(peekChar(&opStack)) > precedence(c) ||
                    (precedence(peekChar(&opStack)) == precedence(c) && isLeftAssociative(c)))) {
                postfix[j++] = popChar(&opStack);
                postfix[j++] = ' ';
            }
            pushChar(&opStack, c);
        }
        
        i++;
    }
    
    while (!isCharStackEmpty(&opStack)) {
        postfix[j++] = popChar(&opStack);
        postfix[j++] = ' ';
    }
    
    postfix[j] = '\0';
}

void reverse(char *str) {
    int n = strlen(str);
    for (int i = 0; i < n / 2; i++) {
        char temp = str[i];
        str[i] = str[n - 1 - i];
        str[n - 1 - i] = temp;
    }
}

void swapParentheses(char *str) {
    for (int i = 0; str[i]; i++) {
        if (str[i] == '(') str[i] = ')';
        else if (str[i] == ')') str[i] = '(';
    }
}

void infixToPrefix(const char *infix, char *prefix) {
    char reversedInfix[MAX_SIZE];
    strcpy(reversedInfix, infix);
    
    reverse(reversedInfix);
    swapParentheses(reversedInfix);
    
    char postfix[MAX_SIZE];
    infixToPostfix(reversedInfix, postfix);
    
    strcpy(prefix, postfix);
    reverse(prefix);
}

typedef struct {
    double data[MAX_SIZE];
    int top;
} DoubleStack;

void initDoubleStack(DoubleStack *s) {
    s->top = -1;
}

void pushDouble(DoubleStack *s, double val) {
    s->data[++s->top] = val;
}

double popDouble(DoubleStack *s) {
    return s->data[s->top--];
}

double power(double base, double exp) {
    double result = 1;
    for (int i = 0; i < (int)exp; i++) {
        result *= base;
    }
    return result;
}

double evaluatePostfix(const char *postfix) {
    DoubleStack stack;
    initDoubleStack(&stack);
    
    int i = 0;
    while (postfix[i] != '\0') {
        if (postfix[i] == ' ') {
            i++;
            continue;
        }
        
        if (isdigit(postfix[i])) {
            double num = 0;
            while (isdigit(postfix[i])) {
                num = num * 10 + (postfix[i] - '0');
                i++;
            }
            pushDouble(&stack, num);
            continue;
        }
        
        if (isOperator(postfix[i])) {
            double b = popDouble(&stack);
            double a = popDouble(&stack);
            double result;
            
            switch (postfix[i]) {
                case '+': result = a + b; break;
                case '-': result = a - b; break;
                case '*': result = a * b; break;
                case '/': result = a / b; break;
                case '%': result = (int)a % (int)b; break;
                case '^': result = power(a, b); break;
                default: result = 0;
            }
            pushDouble(&stack, result);
        }
        i++;
    }
    
    return popDouble(&stack);
}

int validateExpression(const char *expr) {
    int parenCount = 0;
    int lastWasOperator = 1;
    
    for (int i = 0; expr[i]; i++) {
        char c = expr[i];
        
        if (c == ' ') continue;
        
        if (c == '(') {
            parenCount++;
            lastWasOperator = 1;
        } else if (c == ')') {
            parenCount--;
            if (parenCount < 0) return 0;
            lastWasOperator = 0;
        } else if (isOperator(c)) {
            if (lastWasOperator && c != '-') return 0;
            lastWasOperator = 1;
        } else if (isalnum(c)) {
            lastWasOperator = 0;
        }
    }
    
    return parenCount == 0 && !lastWasOperator;
}

void printSteps(const char *infix) {
    printf("\nAdim adim donusum:\n");
    printf("%-20s %-20s %-20s\n", "Token", "Cikis", "Stack");
    printf("------------------------------------------------------------\n");
    
    CharStack opStack;
    initCharStack(&opStack);
    
    char output[MAX_SIZE] = "";
    int outIdx = 0;
    
    for (int i = 0; infix[i]; i++) {
        char c = infix[i];
        if (c == ' ') continue;
        
        char token[20] = {c, '\0'};
        
        if (isdigit(c)) {
            output[outIdx++] = c;
            output[outIdx++] = ' ';
            output[outIdx] = '\0';
        } else if (c == '(') {
            pushChar(&opStack, c);
        } else if (c == ')') {
            while (!isCharStackEmpty(&opStack) && peekChar(&opStack) != '(') {
                output[outIdx++] = popChar(&opStack);
                output[outIdx++] = ' ';
                output[outIdx] = '\0';
            }
            popChar(&opStack);
        } else if (isOperator(c)) {
            while (!isCharStackEmpty(&opStack) && 
                   peekChar(&opStack) != '(' &&
                   precedence(peekChar(&opStack)) >= precedence(c)) {
                output[outIdx++] = popChar(&opStack);
                output[outIdx++] = ' ';
                output[outIdx] = '\0';
            }
            pushChar(&opStack, c);
        }
        
        char stackStr[MAX_SIZE] = "";
        for (int j = 0; j <= opStack.top; j++) {
            int len = strlen(stackStr);
            stackStr[len] = opStack.data[j];
            stackStr[len + 1] = '\0';
        }
        
        printf("%-20s %-20s %-20s\n", token, output, stackStr);
    }
    
    while (!isCharStackEmpty(&opStack)) {
        output[outIdx++] = popChar(&opStack);
        output[outIdx++] = ' ';
    }
    output[outIdx] = '\0';
    
    printf("\nSonuc: %s\n", output);
}

int main() {
    char infix[MAX_SIZE];
    char postfix[MAX_SIZE];
    char prefix[MAX_SIZE];
    
    printf("=== SHUNTING YARD ALGORITMASI ===\n");
    printf("Infix -> Postfix Donusumu\n\n");
    
    const char *examples[] = {
        "3 + 4 * 2",
        "(3 + 4) * 2",
        "3 + 4 * 2 / (1 - 5) ^ 2",
        "A * B + C * D",
        "((A + B) * C - D) / E"
    };
    
    int numExamples = sizeof(examples) / sizeof(examples[0]);
    
    for (int i = 0; i < numExamples; i++) {
        printf("\n========================================\n");
        printf("Ornek %d: %s\n", i + 1, examples[i]);
        
        infixToPostfix(examples[i], postfix);
        printf("Postfix: %s\n", postfix);
        
        infixToPrefix(examples[i], prefix);
        printf("Prefix:  %s\n", prefix);
        
        if (i < 3) {
            double result = evaluatePostfix(postfix);
            printf("Sonuc:   %.2f\n", result);
        }
    }
    
    printf("\n========================================\n");
    printf("Detayli Gosterim: 3 + 4 * 2\n");
    printSteps("3 + 4 * 2");
    
    printf("\n========================================\n");
    printf("Kendi ifadenizi girin (veya 'q' cikis): ");
    fgets(infix, MAX_SIZE, stdin);
    infix[strcspn(infix, "\n")] = 0;
    
    if (infix[0] != 'q') {
        if (validateExpression(infix)) {
            infixToPostfix(infix, postfix);
            printf("Postfix: %s\n", postfix);
            printSteps(infix);
        } else {
            printf("Gecersiz ifade!\n");
        }
    }
    
    return 0;
}
