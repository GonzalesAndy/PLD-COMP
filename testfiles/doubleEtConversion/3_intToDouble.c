int main() {
    int a = 15;
    double b = a;  // conversion entier vers double
    int c = b;     // reconversion vers int
    return c;      // attendu : 15
}