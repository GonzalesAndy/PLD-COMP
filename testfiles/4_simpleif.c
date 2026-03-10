int main() {
    int x;
    x= 5;
    if (x > 4) {
        x = x + 1;
        if (x == 6) {
            x = x * 3;
        } else {
            x = x / 2;
        }
    } else {
        x = x - 1;
    }
    x = x * 2;
    return x;
}
