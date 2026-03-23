#include <stdio.h>

int g18 = 0;

int touch18() {
    g18++;
    return g18;
}

int main() {
    int a = 0;
    int b = 1;

    if (a && touch18()) g18 += 100;
    if (b || touch18()) g18 += 10;

    return g18 & 255;
}

