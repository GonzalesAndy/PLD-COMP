/* expression très profonde (≈10 niveaux) pour mettre en évidence un manque de temporaires */
int main() {
    int a = 1, b = 2, c = 3, d = 4, e = 5, f = 6, g = 7, h = 8, i = 9, j = 10;
    int r = ((((((((((a + b) - c) * d) + e) - f) * g) + h) - i) * j) + a) - b;
    return r; /* attendu: -81 */
}

