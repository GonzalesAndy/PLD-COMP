// break and continue in the same loop
// skip even i with continue, break when i==7; accumulates odd i<7: 1+3+5 = 9
int main() {
    int i;
    int sum;
    i = 0;
    sum = 0;
    while (i < 10) {
        if (i % 2 == 0) {
            i = i + 1;
            continue;
        }
        if (i == 7) {
            break;
        }
        sum = sum + i;
        i = i + 1;
    }
    return sum;
}
