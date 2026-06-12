#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// 报错
void error_message(const char *s){
    fprintf(stderr, "%s\n", s);
    exit(1);
}
// 暴力匹配
int Index_BF(const char *str,const char *pattern){
    int n = strlen(str);
    int m = strlen(pattern);
    for(int i = 0; i <= (n - m); i++){
        int j = 0;
        while (j < m){
            if (str[i] == pattern[j]){
                i++; j++;
            }
            else{
                i = i - j;
                break;;
            }
        }
        if (j == m){
            return i - j;
        }
    }
    return -1;
}

// 暴力匹配优化先检测首尾
int Index_FL(const char *str, const char *pattern){
    int n = strlen(str);
    int m = strlen(pattern);
    for(int i = 0; i <= (n-m); i++){
        if (str[i] != pattern[0] || str[i+m-1] != pattern[m-1])
            continue;
        i++;
        int j = 1;
        while (j < m-1){
            if (str[i] == pattern[j]){
                i++; j++;
            }
            else{
                i = i - j;
                break;
            }
        }
        if (j == m-1){
            return i - j;
        }
    }
    return -1;
}

// KMP辅助数组 next
void get_next(const char *pattern, int *next){
    int m = strlen(pattern);
    int i = 0;
    int j = -1;
    next[0] = -1;

    while (i < m - 1){
        if (j == -1 || pattern[i] == pattern[j]){
            i++; j++;
            next[i] = j;
        }
        else{
            j = next[j];
        }
    }
}

// KMP算法
int kmp(const char *str, const char *pattern){
    int i = 0;
    int j = 0;
    int n = strlen(str);
    int m = strlen(pattern);
    int *next = malloc(sizeof(int) * m);
    if (!next) error_message("申请数组next失败");
    get_next(pattern, next);

    while (i < n && j < m){
        if (j == -1 || str[i] == pattern[j]){
            i++; j++;
        }
        else{
            j = next[j];
        }
    }

    free(next);
    if (j == m){
        return i - j;
    }
    else{
        return -1;
    }

}


int main(){
    char s1[] = "abcdJLUacds";
    char s2[] = "JLU";
    printf("%d\n",Index_BF(s1, s2));
    printf("%d\n",Index_FL(s1, s2));

    char s3[] = "ABABABABC";
    char s4[] = "ABABABC";
    printf("%d\n",kmp(s3, s4));
}
