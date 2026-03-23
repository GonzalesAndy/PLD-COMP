#include <stdio.h>

int main() {
    int a[5] = {1,2,3,4,5};
    int i = 0;
    int tmp = a[0];
    int s = 0;

    while (i < 4) {
        a[i] = a[i + 1];
        i++;
    }
    a[4] = tmp;

    for (i = 0; i < 5; i++) s += a[i];

    return s & 255;
}

