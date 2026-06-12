#include<stdio.h>

#define a 4
#define b 2

int fibonacci(int n){
    if (n==1) return a;
    if (n==2) return b;
    return fibonacci(n-1)+fibonacci(n-2);
}

int main(){
    for(int i=2;i<20;i++)
        printf("%.12f ",(double)fibonacci(i) / fibonacci(i-1));
    return 0;
}
