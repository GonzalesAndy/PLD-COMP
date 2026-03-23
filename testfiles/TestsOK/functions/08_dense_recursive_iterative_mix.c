#include <stdio.h>

int fib8(int n) {
    if (n <= 1) return n;
    return fib8(n - 1) + fib8(n - 2);
}

int main() {
    int i = 0;
    int s = 0;
    while (i < 7) {
        s += fib8(i);
        if ((i % 2) == 0) s += 1;
        i++;
    }
    return s & 255;
}

