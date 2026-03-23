int main() {
    int x = 2;
    int r = 0;

    switch (x) {
        case 1:
            r = 10;
            break;
        case 2:
            r = 42;
            break;
        default:
            r = 99;
            break;
    }

    return r;
}
