// continue: skip odd values, accumulate even values 0+2+4+6+8 = 20
int main() {
    int i;
    int sum;
    i = 0;
    sum = 0;
    while (i < 10) {
        if (i % 2 != 0) {
            i = i + 1;
            continue;
        }
        sum = sum + i;
        i = i + 1;
    }
    return sum;
}
