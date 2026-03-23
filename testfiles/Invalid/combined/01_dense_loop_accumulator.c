#include <stdio.h>

int g1 = 1;

int mix1(int a, int b) {
    int r = (a + b) ^ (a & b);
    if (r < 0) return -r;
    return r;
}

int main() {
    int arr[8] = {1,2,3,4,5,6,7,8};
    int i = 0;
    int sum = 0;
    int* p = &sum;

    while (i < 8) {
        int t = mix1(arr[i], i);
        if ((i % 2) == 0) {
            *p += t;
        } else {
            *p -= (t & 3);
        }
        if (*p > 100) break;
        i++;
    }

    for (i = 0; i < 8; i++) {
        if (i == 3) continue;
        *p += arr[i];
    }

    return sum & 255;
}

