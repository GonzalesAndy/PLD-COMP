int main() {
    int x = 1;
    int r = 0;

    switch (x) {
        case 1:
            r = r + 5;
        case 2:
            r = r + 7;
            break;
        default:
            r = r + 100;
            break;
    }

    return r;
}
