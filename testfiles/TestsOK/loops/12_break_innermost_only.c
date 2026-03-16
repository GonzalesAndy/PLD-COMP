// break only exits the innermost loop; outer loop keeps running
// outer runs 5 times; inner always breaks immediately → r = 5
int main() {
    int i;
    int j;
    int r;
    i = 0;
    r = 0;
    while (i < 5) {
        j = 0;
        while (j < 100) {
            break;
        }
        r = r + 1;
        i = i + 1;
    }
    return r;
}
