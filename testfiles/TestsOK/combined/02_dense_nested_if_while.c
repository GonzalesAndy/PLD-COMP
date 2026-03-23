#include <stdio.h>

int score2(int x) {
    if (x < 0) return -x;
    if (x == 0) return 1;
    return x * 2;
}

int main() {
    int i = 0;
    int total = 0;
    int hist[6] = {3,1,4,1,5,9};

    while (i < 6) {
        int s = score2(hist[i] - i);
        if (s > 5) {
            total += s;
            if ((s % 2) == 0) total += 1;
            else total -= 1;
        } else {
            total -= s;
        }
        i++;
    }

    if ((total > 0) && (i == 6)) {
        total += 7;
    } else {
        total -= 7;
    }

    return total & 255;
}

