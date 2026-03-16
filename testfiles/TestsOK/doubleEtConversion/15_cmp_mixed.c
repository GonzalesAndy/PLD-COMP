int main() {
    double a = 5.5;
    int b = 5;
    int c = 6;
    int res = 0;

    if (a > b) { res = res + 1; } // 5.5 > 5.0 (exécuté)
    if (a < c) { res = res + 2; } // 5.5 < 6.0 (exécuté)

    return res; // 3
}