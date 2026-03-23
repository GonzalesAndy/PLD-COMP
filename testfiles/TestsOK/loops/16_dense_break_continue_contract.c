#include <stdio.h>

int main() {
    int i;
    int s = 0;

    for (i = 0; i < 20; i++) {
        if (i == 2) continue;
        if (i == 17) break;
        s += i;
    }

    return s & 255;
}

