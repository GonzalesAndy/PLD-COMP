int main() {
    double a = -1.5;
    double b = 0.0;
    double c = 2.5;
    int res = 0;

    if (a < b)  { res = res + 1; } // exécuté (+1)
    if (c > b)  { res = res + 2; } // exécuté (+2)
    if (a <= a) { res = res + 4; } // exécuté (+4)
    if (c >= b) { res = res + 8; } // exécuté (+8)

    return res; // retourne 15
}