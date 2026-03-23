#include <stdio.h>

int main() {
    int a[8] = {1,2,3};
    int i = 0;
    int s = 0;

    for (i = 0; i < 8; i++) {
        a[i] = a[i] + i;
        s += a[i];
    }

    if (s > 20) s += 7;
    else s -= 7;

    return s & 255;
}

