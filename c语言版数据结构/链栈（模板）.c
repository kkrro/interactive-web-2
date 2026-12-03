#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct {
    Node *top;
    int count;
} LinkStack;

// 初始化
void InitStack(LinkStack *s) {
    s->top = NULL;
    s->count = 0;
}

// 判空
int StackEmpty(LinkStack *s) {
    return s->top == NULL;
}

// 入栈（头插）
void Push(LinkStack *s, int e) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    if (newNode == NULL) exit(1);
    newNode->data = e;
    newNode->next = s->top;//这个指向很重要
    s->top = newNode;
    s->count++;
}

// 出栈
int Pop(LinkStack *s, int *e) {
    if (StackEmpty(s)) {
        printf("栈空，出栈失败\n");
        return 0;
    }
    Node *temp = s->top;
    *e = temp->data;
    s->top = temp->next;
    free(temp);
    s->count--;
    return 1;
}

// 取栈顶
int GetTop(LinkStack *s, int *e) {
    if (StackEmpty(s)) {
        printf("栈空，无栈顶元素\n");
        return 0;
    }
    *e = s->top->data;
    return 1;
}

// 销毁
void DestroyStack(LinkStack *s) {
    Node *p = s->top;
    while (p != NULL) {
        Node *temp = p;
        p = p->next;
        free(temp);
    }
    s->top = NULL;
    s->count = 0;
}