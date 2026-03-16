int main() {
    double a = 3.14;
    double b = 3.14;
    double c = 2.71;
    int res = 0;

    if (a == b) { res = res + 1; }   // exécuté (+1)
    if (a != c) { res = res + 2; }   // exécuté (+2)
    if (a == c) { res = res + 4; }   // non exécuté

    return res; // retourne 3
}