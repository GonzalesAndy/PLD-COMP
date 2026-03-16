int main() {
    int i = 0;
    int acc = 0;

    while (i < 3) {
        switch (i) {
            case 1:
                acc = acc + 10;
                break;
            default:
                acc = acc + 1;
        }
        i = i + 1;
    }

    return acc;
}
