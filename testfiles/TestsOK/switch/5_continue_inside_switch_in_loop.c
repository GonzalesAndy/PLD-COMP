int main() {
    int i = 0;
    int s = 0;

    while (i < 5) {
        i = i + 1;
        switch (i) {
            case 2:
                continue;
            case 4:
                s = s + 10;
                break;
            default:
                s = s + 1;
        }
        s = s + 100;
    }

    return s;
}
