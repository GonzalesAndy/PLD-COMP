#include <stdio.h>

int main() {
    int i = 0;
    int r = 0;

    while (i < 12) {
        int x = (i << 1) ^ (i | 3);
        if ((x >= 0) && (x <= 31)) {
            r += x & 7;
        } else {
            r -= 1;
        }
        i++;
    }

    return r & 255;
}

