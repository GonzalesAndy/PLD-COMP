/* mélange logique, comparaison, arithmétique et bit-à-bit pour vérifier les priorités */
int main() {
    int a = 3, b = 4, c = 5, d = 6;
    int r = ((a < b) && (c > d - 1)) || ((a & 1) && ((b | c) == d + 3));
    return r; /* attendu: 0 */
}

