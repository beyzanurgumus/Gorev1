#include <stdio.h>

int main(){
    int n = 11;
    int count = 0;

    while (n > 0){
        count += (n & 1);
        n = n >> 1;
    }

    printf("%d", count);
}