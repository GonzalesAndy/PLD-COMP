#include <stdio.h>

int main() {
    int x = 5;
    int y = 9;
    int* p = &x;
    int* q = &y;

    *p += 3;
    *q -= 2;
    p = &y;
    *p += x;

    return (x + y) & 255;
}

