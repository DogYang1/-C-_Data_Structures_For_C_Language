#include<stdio.h>
#include<stdlib.h>
#include <stdbool.h>

#define INITIAL_CAP 100
// 顺序栈结构
typedef int ElemType;

// typedef struct{
//     ElemType data[MAXSIZE];
//     int top;
// }stack;

// // 初始化
// void init_stack(stack *s){
//     s->top = -1;
// }

typedef struct{
    ElemType *data;
    int top;
    int capacity;
}stack;

// 动态内存分配
stack *init_stack(void){
    // 分配结构体本身
    stack *s = (stack *)malloc(sizeof(stack));
    if (s == NULL) return NULL;

    // 分配存放元素的数组
    s->data = (ElemType *)malloc(sizeof(ElemType) * INITIAL_CAP);
    if (s->data == NULL){
        free(s);
        return NULL;
    }
    
    s->top = -1;
    s->capacity =INITIAL_CAP;
    return s;
}

// 判断栈是否为空
bool is_empty(const stack *s){
    if (s->top == -1){
        return true;
    }
    else{
        return false;
    }
}

// 判断栈是否为满
bool is_full(const stack *s){
    if(s->top == s->capacity -1){
        return true;
    }
    return false;
}

// 压栈
bool push(stack *s, const ElemType e){
    if (s->top + 1 >= s->capacity){
        int new_cap = s->capacity * 2;
        ElemType *tmp = (ElemType *)realloc(s->data, sizeof(ElemType) * new_cap);
        if (!tmp) return false;
        s->data = tmp;
        s->capacity = new_cap; 
    }
    s->top++;
    s->data[s->top] = e;
    return true;
}

// 出栈
bool pop(stack *s, ElemType *e){
    if (s->top == -1){
        return false;
    }
    *e = s->data[s->top];
    s->top--;
    return true;
}

// 获取栈顶元素
bool get_top(stack *s, ElemType *e){
    if (s->top == -1){
        return false;
    }
    *e = s->data[s->top];
    return true;
}

// 销毁栈
void destroy(stack *s){
    if (s){
        free(s->data);
        free(s);   
    }
}

// 栈的长度
int stack_size(const stack *s){
    if (!s) return -1;
    return s->top + 1;
}

// // 遍历栈
// void traverse_stack(const stack *s){

// }

// 清空栈
void stack_clear(stack *s){
    if (s) s->top = -1;
}
