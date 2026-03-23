#include <stdio.h>

int score10(int x) {
    if (x < 0) return -1;
    if (x == 0) return 5;
    if (x < 3) return 7;
    return 9;
}

int main() {
    int vals[5] = {-1,0,1,3,5};
    int i = 0;
    int s = 0;
    while (i < 5) {
        s += score10(vals[i]);
        i++;
    }
    return s & 255;
}

