// nested while: inner loop resets each outer iteration; returns 20
int main() {
    int i;
    int j;
    int r;
    i = 0;
    r = 0;
    while (i < 4) {
        j = 0;
        while (j < 5) {
            r = r + 1;
            j = j + 1;
        }
        i = i + 1;
    }
    return r;
}
