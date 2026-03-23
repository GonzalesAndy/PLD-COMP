#include <stdio.h>

int state6 = 0;

int step6(int in) {
    state6 = (state6 + in) & 3;
    return state6;
}

int main() {
    int i = 0;
    int sum = 0;
    for (i = 0; i < 12; i++) {
        int s = step6(i);
        switch (s) {
            case 0: sum += i; break;
            case 1: sum += i * 2; break;
            case 2: sum -= i; break;
            default: sum += 1; break;
        }
    }
    return sum & 255;
}

