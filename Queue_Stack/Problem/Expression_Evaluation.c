#include<stdio.h>
#include<stdlib.h>
#include "../Stack/Sequential_Stack.h"
#include<ctype.h>
#include<string.h>

typedef enum{
    LEFT_PARE, RIGHT_PARE,
    ADD, SUB, MUL, DIV, MOD,
    EOS, NUM
} contentType;

const char op_chars[] = {'(', ')', '+', '-', '*', '/', '%', '\0'};

void error_message(const char *s) {
    fprintf(stderr, "%s\n", s);
    exit(EXIT_FAILURE);
}

contentType get_token(const char *expr, char *symbol, const int index){
    *symbol = expr[index];
    if (isdigit(*symbol)) return NUM;
    switch (*symbol){
        case '(' :
            return LEFT_PARE;
        case ')' :
            return RIGHT_PARE;
        case '+' :
            return ADD;
        case '-' :
            return SUB;
        case  '*' :
            return MUL;
        case '/' :
            return DIV;
        case '%':
            return MOD;
        case '\0':
            return EOS;
        default :
            error_message("输入字符类型有误");
    }
}

// 后缀表达式求值
int eval(const char *expr){
    char symbol;
    int op1, op2;
    int index = 0;
    contentType token;
    token = get_token(expr, &symbol, index);
    index++;
    ElemType result;
    stack *p = init_stack();
    while(token != EOS){
        if (token == NUM) push(p, symbol - '0');
        else{
            pop(p, &op2);
            pop(p, &op1);
            switch (token){
                case ADD:
                    push(p, op1 + op2);
                    break;
                case SUB:
                    push(p, op1 - op2);
                    break;
                case MUL:
                    push(p, op1 * op2);
                    break;
                case DIV:
                    push(p, op1 / op2);
                    break;
                case MOD:
                    push(p, op1 % op2);
                    break;;
                default:
                    break;
            }
        }
        token = get_token(expr, &symbol, index);
        index++;
    }
    pop(p, &result);
    destroy(p);
    return result;
}

// 中缀表达式转化为后缀表达式
char* postfix(const char *expr){
    int in_stack[] = {0, 19, 12, 12, 13, 13, 13, 0};
    int out_stack[] = {20, 19, 12, 12, 13, 13, 13, 0};
    contentType token;
    int index = 0;
    stack *s = init_stack();
    push(s, EOS);
    char symbol;
    ElemType e;
    char *result = malloc(sizeof(char) * (strlen(expr)+1) );
    int index_result = 0;
    token = get_token(expr, &symbol, index);
    index++;

    while (token != EOS){
        if (token == NUM){
            result[index_result] = symbol;
            index_result++;
        }
        else if (token == RIGHT_PARE){
            while (s->data[s->top] != LEFT_PARE){
                pop(s, &e);
                result[index_result] = op_chars[e];
                index_result++;
            }
            pop(s, &e);
        }
        else{
            while (in_stack[s->data[s->top]] >= out_stack[token]){
                pop(s, &e);
                result[index_result] = op_chars[e];
                index_result++;
            }
            push(s, token);
        }
        token = get_token(expr, &symbol, index);
        index++;
    }
    while (s->data[s->top] != EOS) {
    pop(s, &e);
    result[index_result] = op_chars[e];
    index_result++;
    }
    result[index_result] = '\0';
    destroy(s);
    return result;
}

int main(){
    system("chcp 65001");
    char s[] = "(3+4*2)/(1-5)*6";
    char *p = postfix(s);
    printf("%s\n", p);
    printf("%d ", eval(p));
    return 0;
}
