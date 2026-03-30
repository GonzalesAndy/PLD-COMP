#include <stdio.h>

void print_uint(int x) {
    if (x >= 10) {
        print_uint(x / 10);
    }
    putchar('0' + (x % 10));
}

void print_int(int x) {
    if (x < 0) {
        putchar('-');
        x = -x;
    }
    print_uint(x);
}

int main() {
    int n = 8;
    int inf = 100000000;

    int dist[64];
    int i = 0;
    while (i < 64) {
        dist[i] = inf;
        i = i + 1;
    }

    i = 0;
    while (i < n) {
        dist[i * n + i] = 0;
        i = i + 1;
    }

    dist[0 * n + 1] = 3;
    dist[0 * n + 2] = 8;
    dist[0 * n + 4] = -4;

    dist[1 * n + 3] = 1;
    dist[1 * n + 4] = 7;

    dist[2 * n + 1] = 4;

    dist[3 * n + 0] = 2;
    dist[3 * n + 2] = -5;

    dist[4 * n + 3] = 6;

    dist[5 * n + 6] = 2;
    dist[6 * n + 7] = 2;
    dist[7 * n + 5] = -1;

    int k = 0;
    while (k < n) {
        i = 0;
        while (i < n) {
            int j = 0;
            while (j < n) {
                int dik = dist[i * n + k];
                int dkj = dist[k * n + j];
                if (dik < inf && dkj < inf) {
                    int cand = dik + dkj;
                    if (cand < dist[i * n + j]) {
                        dist[i * n + j] = cand;
                    }
                }
                j = j + 1;
            }
            i = i + 1;
        }
        k = k + 1;
    }

    i = 0;
    while (i < n) {
        int j = 0;
        while (j < n) {
            int v = dist[i * n + j];
            if (v >= inf) {
                putchar('I');
                putchar('N');
                putchar('F');
            } else {
                print_int(v);
            }

            if (j + 1 < n) {
                putchar(' ');
            }
            j = j + 1;
        }
        putchar('\n');
        i = i + 1;
    }

    int checksum = 0;
    i = 0;
    while (i < n) {
        int j = 0;
        while (j < n) {
            int v = dist[i * n + j];
            if (v < inf) {
                checksum = checksum + v * (i + 1) * (j + 2);
            }
            j = j + 1;
        }
        i = i + 1;
    }

    return checksum;
}