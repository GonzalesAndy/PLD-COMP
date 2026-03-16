/* profondeur sans parenthèses : vérifie la priorité native (mult > add > shift > bitwise) */
int main() {
    int a = 1, b = 2, c = 3, d = 20, e = 5, f = 7, g = 4, h = 8, i = 3, j = 1;
    int r = a + b * c - d / e + f % g - h << i | j;
    return r; /* attendu: -15 */
}

