#include <stdio.h>

int eval9(int x) {
    int r = x;
    {
        int x = r + 2;
        r = x * 2;
    }
    return r + x;
}

int main() {
    int i;
    int acc = 0;
    for (i = 0; i < 6; i++) {
        acc += eval9(i);
    }
    return acc & 255;
}

