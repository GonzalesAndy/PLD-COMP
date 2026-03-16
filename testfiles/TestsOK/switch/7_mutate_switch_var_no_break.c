int main() {
    int x = 1;
    int res = 0;

    switch (x) {
        case 1:
            res = res + 1;
            x = 2;
        case 2:
            if (x == 2) {
                res = res + 10;
            } else {
                res = res + 100;
            }
        case 3:
            if (x == 2) {
                res = res + 1000;
            }
            break;
        default:
            res = res + 10000;
    }

    return res;
}
