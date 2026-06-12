#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>

// 栈的链式结构
typedef int ElemType;

typedef struct stack{
    ElemType data;
    struct stack *next;
}stack;

// 初始化
stack *init_stack(){
    stack *s = (stack *)malloc(sizeof(stack));
    if (!s) return NULL;
    s->next = NULL;
    return s;
}

// 判断栈是否为空
bool is_empty(stack *s){
    return s->next == NULL;
}

// 压栈
bool push(stack *s, ElemType e){
    stack *p = (stack *)malloc(sizeof(stack));
    if (!p) return false;
    p->data = e;
    p->next = s->next;
    s->next = p;
    return true;
}

// 出栈
bool pop(stack *s, ElemType *e){
    if (!(s->next)) return false;
    *e = s->next->data;
    stack *q = s->next;
    s->next = s->next->next;
    free(q);
    return true;
}

// 获取栈顶
bool get_top(const stack *s, ElemType *e){
    if (!(s->next)) return false;
    *e = s->next->data;
    return true;
}

// 销毁栈
void destroy_stack(stack *s){
    stack *p;
    while(s){
        p = s->next;
        free(s);
        s = p;
    }
}

// 清空栈
void clear_stack(stack *s){
    if (!s) return;
    stack *p = s->next, *q;
    s->next = NULL;
    while(p){
        q = p->next;
        free(p);
        p = q;
    }
}

// 栈的长度
int stack_size(const stack *s){
    int len = 0;
    const stack *p = s->next;
    while(p) {len++; p = p->next;}
    return len;
}

// // 遍历栈
// void traverse_stack(const stack *s){

// }

int main(){
    stack *p = init_stack();
    push(p, 10);
    push(p, 20);
    push(p, 30);

    ElemType e;
    pop(p, &e);
    printf("%d ",e);

    get_top(p, &e);
    printf("%d ",e);


    return 0;
}
