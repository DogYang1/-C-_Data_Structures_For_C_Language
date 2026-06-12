#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>

typedef int ElemType;

typedef struct QueueNode{
    ElemType data;
    struct QueueNode *next;
}QueueNode;

typedef struct{
    QueueNode *front;
    QueueNode *rear;
}Queue;

// 初始化
Queue *init_Queue(){
    Queue *q = malloc(sizeof(Queue));
    if (!q) return NULL;
    QueueNode *node = malloc(sizeof(QueueNode));
    if (!node) {free(q); return NULL;}
    node->next = NULL;
    q->front = node;
    q->rear = node;
    return q;
}

// 判空
bool is_empty(const Queue *q){
    if (!q) return true;
    return q->front == q->rear;
}

// 入队 (尾节点为队尾)
bool enqueue(Queue *q, ElemType e){
    if (!q) return false;
    QueueNode *node = malloc(sizeof(QueueNode));
    if (!node) return false;
    node->data = e;
    node->next = NULL;
    q->rear->next = node;
    q->rear = node;
    return true;
}

// 出队 (首节点为队首)
bool dequeue(Queue *q, ElemType *e){
    if (!q || !e) return false;
    QueueNode *node = q->front->next;
    if (!node) return false;
    *e = node->data;
    q->front->next = node->next;
    if (q->rear == node) q->rear = q->front;
    free(node);
    return true;
}

// 获取队头元素
bool get_front (const Queue *q, ElemType *e){
    if (is_empty(q) || !e) return false;
    *e = q->front->next->data;
    return true;
}

// 销毁队列
void destroy_queue(Queue *q){
    if (q){
        QueueNode *node = q->front;
        while (node){
            QueueNode *next =  node->next;
            free(node);
            node = next;
        }
        free(q);
    }
}

// 清空队列
void clear_queue(Queue *q){
    if (q){
        QueueNode *node = q->front->next;
        while (node){
            QueueNode *next = node->next;
            free(node);
            node = next;
        }
        q->front->next = NULL;
        q->rear = q->front;
    }
}

// 求队列长度
int queue_size(const Queue *q){
    if (!q) return 0;
    int len=0;
    const QueueNode *node = q->front->next;
    while (node){
        len++;
        node = node->next;
    } 
    return len;
}

// 遍历队列
void queue_traverse(const Queue *q, void (*visit)(const ElemType *)){
    if (!q || !visit) return;
    const QueueNode *node = q->front->next;
    while (node){
        visit(&node->data);
        node = node->next;
    }
}

void print_int(const int *e) {
    printf("%d ", *e);
}

int main(){
    Queue *q = init_Queue();
    enqueue(q, 10);
    enqueue(q, 20);
    enqueue(q, 30);
    queue_traverse(q, print_int);
}
