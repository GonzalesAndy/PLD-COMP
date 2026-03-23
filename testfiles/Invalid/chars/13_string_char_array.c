#include <stdio.h>

int main() {
    char msg[] = "Hi!";
    int i = 0;

    while (msg[i] != 0) {
        putchar(msg[i]);
        i = i + 1;
    }
    putchar('\n');

    return i;
}
