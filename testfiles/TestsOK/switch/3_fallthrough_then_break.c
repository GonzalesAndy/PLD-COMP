int main() {
    int x = 1;
    int y = 0;

    switch (x) {
        case 1:
            y = 5;
        case 2:
            y = y + 1;
            break;
        default:
            y = 9;
    }

    return y;
}
