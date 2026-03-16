// continue in nested loops: continue only affects the innermost loop
// outer runs 4 times; inner skips j==1 → adds 0+2+3+4=9 per outer = 36
int main() {
    int i;
    int j;
    int sum;
    i = 0;
    sum = 0;
    while (i < 4) {
        j = 0;
        while (j < 5) {
            if (j == 1) {
                j = j + 1;
                continue;
            }
            sum = sum + j;
            j = j + 1;
        }
        i = i + 1;
    }
    return sum;
}
