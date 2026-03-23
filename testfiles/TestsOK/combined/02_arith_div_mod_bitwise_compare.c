int main() {
    int a = 21;
    int b = 4;
    int r = 0;

    r = r + (a + b);
    r = r + (a - b);
    r = r + (a * b);
    r = r + (a / b);
    r = r + (a % b);
    r = r + (a | b);
    r = r + (a & b);
    r = r + (a ^ b);

    if (a > b) r = r + 1;
    if (a < b) r = r + 10;
    if (a == b) r = r + 100;
    if (a != b) r = r + 1000;

    return r;
}

