#include <stdio.h>

void emit_a() {
    putchar('A');
}

int add3(int a, int b, int c) {
    return a + b + c;
}

int main() {
    emit_a();
    putchar('\n');
    return add3(3, 4, 5);
}
