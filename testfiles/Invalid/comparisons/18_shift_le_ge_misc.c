int main() {
    int a = 3;
    int b = 16;
    int r = 0;

    r = r + (a << 2);
    r = r + (b >> 1);

    if (b >= a) r = r + 1;
    if (a <= b) r = r + 2;

    return r;
}

