int main() {
    int a = 2;
    int b = 3;
    int res = 0;

    switch (a) {
        case 1:
            res = 100;
            break;

        case 2:
            res = 10;
            switch (b) {
                case 1:
                    res = res + 1;
                    break;
                case 3:
                    res = res + 3;
                    break;
                default:
                    res = res + 9;
            }
            res = res + 20;
            break;

        default:
            res = -1;
    }

    return res;
}
