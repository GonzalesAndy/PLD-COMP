#include <stdio.h>

int main() {
    int a[6] = {12,7,19,3,25,8};
    int i = 0;
    int out = 0;

    while (i < 6) {
        int v = a[i];
        v = (v % 5) + (v / 2);
        v = (v ^ i) + (v & 3);
        out += v;
        if (v > 10) out -= 2;
        i++;
    }

    if ((out >= 20) && (out <= 80)) out += 5;
    else out -= 5;

    return out & 255;
}

