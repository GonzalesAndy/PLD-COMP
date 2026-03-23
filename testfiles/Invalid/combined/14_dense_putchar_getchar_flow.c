#include <stdio.h>

int main() {
    int c1 = getchar();
    int c2 = getchar();
    int s = 0;

    if (c1 == EOF) c1 = 'A';
    if (c2 == EOF) c2 = 'B';

    s = (c1 + c2) & 127;
    putchar(c1);
    putchar(c2);
    putchar('\n');

    return s;
}

