/* algorithme PGCD recursif (sans return intermediaire) */
int gcd(int a, int b) {
    int result = a;
    if (b != 0) {
        result = gcd(b, a - (a / b) * b);
    }
    return result;
}
int main() {
    return gcd(48, 18);
}
