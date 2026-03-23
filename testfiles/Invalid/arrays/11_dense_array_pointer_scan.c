#include <stdio.h>

int main() {
    int a[10] = {2,4,6,8,10,12,14,16,18,20};
    int i = 0;
    int s = 0;
    int* p = a;

    while (i < 10) {
        s += *(p + i);
        if ((i % 2) == 0) s -= i;
        else s += i;
        i++;
    }

    return s & 255;
}

