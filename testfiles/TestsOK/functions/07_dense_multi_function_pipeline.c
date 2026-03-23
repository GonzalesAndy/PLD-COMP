#include <stdio.h>

int a7(int x) { return x + 1; }
int b7(int x) { return x * 2; }
int c7(int x) { return x - 3; }

int main() {
    int i;
    int acc = 0;
    for (i = 0; i < 9; i++) {
        int t = c7(b7(a7(i)));
        if (t > 5) acc += t;
        else acc -= t;
        acc += (t & 1);
    }
    return acc & 255;
}

