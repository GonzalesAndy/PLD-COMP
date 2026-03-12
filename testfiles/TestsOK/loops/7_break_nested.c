// break in nested loops: break only exits the innermost loop
// outer runs 5 times, inner breaks at j==3, r = 5*3 = 15
int main() {
    int i;
    int j;
    int r;
    i = 0;
    r = 0;
    while (i < 5) {
        j = 0;
        while (j < 10) {
            if (j == 3) {
                break;
            }
            r = r + 1;
            j = j + 1;
        }
        i = i + 1;
    }
    return r;
}
