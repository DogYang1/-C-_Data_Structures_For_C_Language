#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>

#define MAXSIZE 5

typedef int ElemType;

typedef struct{
    ElemType *data;
    int front;
    int rear;
    int capacity;
}queue;

// 初始化
queue *init_queue(){
    queue *q = malloc(sizeof(queue)) ;
    if (!q) return NULL;
    // 分配 MAXSIZE + 1 个元素空间, 留一个作为空标志
    q->data = malloc(sizeof(ElemType) * (MAXSIZE + 1) );
    if (!(q->data)) {free(q); return NULL;}
    q->front = 0;
    q->rear = 0;
    q->capacity = MAXSIZE;  // 存储真实容量
    return q;
}

// 销毁队列
void queue_destroy(queue *q) {
    if (q) {
        free(q->data);
        free(q);
    }
}

// 判断队列是否空
bool queue_is_empty(const queue *q){
    return q->front == q->rear;
}

// 判断队列是否满
bool queue_is_full(const queue *q){
    return (q->rear + 1) % (q->capacity + 1) == q->front;
}

// 求队列当前元素长度
int queue_length(const queue *q){
    return (q->rear - q->front + q->capacity + 1) % (q->capacity +1);
}

// 出队
bool dequeue(queue *q, ElemType *e){
    if (queue_is_empty(q)){
        return false;
    }
    if (e){
        *e = q->data[q->front];
    }
    q->front = (q->front + 1) % (q->capacity + 1);
    return true;
}

// 入队
bool enqueue(queue *q, ElemType e){
    if (queue_is_full(q)){
        return false;
    }
    q->data[q->rear] = e;
    q->rear = (q->rear + 1) % (q->capacity + 1);
    return true;
}

// 清空队列
void queue_clear(queue *q){
    q->front = 0;
    q->rear = 0;
}

// 获取队首元素
bool queue_get_front(const queue *q, ElemType *e){
    if (queue_is_empty(q)){
        return false;
    }
    if (e){
        *e = q->data[q->front];
    }
    return true;
}


// 遍历队列
void queue_traverse(const queue *q, void (*visit)(ElemType)){
    int i = q->front;
    int total = q->capacity + 1;
    while (i != q->rear){
        visit(q->data[i]);
        i = (i + 1) % total;
    }
}

void print_elem(ElemType e) {
    printf("%d ", e);
}

int main(void) {
    queue *q = init_queue();
    if (!q){
        printf("创建循环队列失败\n");
        return 1;
    }
    
    enqueue(q, 10);
    enqueue(q, 20);
    enqueue(q, 30);

    ElemType e;
    if (dequeue(q, &e)){
        print_elem(e);
    }
    if (queue_get_front(q, &e)){
        print_elem(e);
    }

    



    return 0;
}
