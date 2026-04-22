
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
typedef struct {
    int data[100];
    int top;
} Stack;

void Stack_Init(Stack* s) {
    s->top = -1;
}

bool Stack_IsEmpty(Stack* s) {
    return s->top == -1;
}

bool Stack_IsFull(Stack* s) {
    return s->top == 99;
}

void Stack_Push(Stack* s, int x) {
    if (!Stack_IsFull(s)) {
        s->data[++(s->top)] = x;
    }
}

int Stack_Pop(Stack* s) {
    if (!Stack_IsEmpty(s)) {
        return s->data[(s->top)--];
    }
    return -1;
}

int Stack_Peek(Stack* s) {
    if (!Stack_IsEmpty(s)) {
        return s->data[s->top];
    }
    return -1;
}
