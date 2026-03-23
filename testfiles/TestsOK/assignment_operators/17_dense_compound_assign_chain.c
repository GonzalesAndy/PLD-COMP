#include <stdio.h>

int main() {
    int x = 10;
    int i = 0;

    while (i < 5) {
        x += i;
        x -= 1;
        x *= 2;
        x /= 2;
        i++;
    }

    x++;
    --x;

    return x & 255;
}

