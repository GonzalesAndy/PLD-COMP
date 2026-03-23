#include <stdio.h>

int gcount = 0;

int fib(int n) {
    if (n <= 1) return n;
    return fib(n - 1) + fib(n - 2);
}

int main() {
    int arr[6] = {0, 1, 2, 3, 4, 5};
    int i = 0;
    int sum = 0;
    int* p = &sum;

    for (i = 0; i < 6; i++) {
        if ((arr[i] % 2) == 0) {
            *p += arr[i];
            continue;
        }
        *p += fib(arr[i]);
        if (*p > 20) break;
    }

    do {
        gcount++;
    } while (gcount < 2);

    switch (gcount) {
        case 2:
            sum += 7;
            break;
        default:
            sum += 1;
            break;
    }

    if ((sum > 0) && (gcount == 2)) {
        putchar('O');
        putchar('K');
        putchar('\n');
    }

    return sum;
}
