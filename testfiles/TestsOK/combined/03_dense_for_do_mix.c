#include <stdio.h>

int main() {
    int i = 0;
    int j = 0;
    int acc = 0;
    int t[10] = {0,1,2,3,4,5,6,7,8,9};

    for (i = 0; i < 10; i++) {
        if ((i % 3) == 0) continue;
        acc += (t[i] * 2) - (i / 2);
        if (acc > 40) break;
    }

    do {
        acc += j;
        j++;
    } while (j < 5);

    switch (j) {
        case 5: acc += 11; break;
        default: acc += 1; break;
    }

    return acc & 255;
}

