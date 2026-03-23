#include <stdio.h>

int f4(int x) { return x + 4; }
int g4(int x) { return x * 3; }

int main() {
    int i;
    int r = 0;

    for (i = 0; i < 7; i++) {
        int a = f4(i);
        int b = g4(i);
        if ((a > b) || (i == 0)) {
            r += a;
        } else {
            r += b;
        }
        if ((r & 1) == 0) {
            r += (a ^ b) & 7;
        } else {
            r -= (a | b) & 3;
        }
    }

    return r & 255;
}

