int main() {
    int a = 2;
    int b = 1;
    int out = 0;

    switch (a) {
        case 1:
            out = 10;
            break;
        case 2:
            switch (b) {
                case 0:
                    out = 20;
                    break;
                case 1:
                    out = 21;
                    break;
                default:
                    out = 22;
                    break;
            }
            break;
        default:
            out = 30;
            break;
    }

    return out;
}
