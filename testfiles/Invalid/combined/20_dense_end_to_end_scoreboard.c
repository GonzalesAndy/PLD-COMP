#include <stdio.h>

int eval20(int x) {
    if (x < 0) return -x;
    return x;
}

int main() {
    int in = getchar();
    int arr[6] = {2,4,6,8,10,12};
    int i = 0;
    int score = (in == EOF) ? 0 : (in & 15);

    for (i = 0; i < 6; i++) {
        score += eval20(arr[i] - i);
        if ((i % 2) == 0) continue;
        score -= i;
    }

    putchar('0' + (score % 10));
    putchar('\n');

    return score & 255;
}

