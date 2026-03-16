int main() {
    int x = 1;
    int res = 0;

    switch (x) {
        case 1:
            res = res + 1;
        case 2:
            res = res + 2;
        case 3:
            res = res + 4;
        default:
            res = res + 8;
    }

    return res;
}
