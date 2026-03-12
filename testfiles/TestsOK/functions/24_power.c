/* exponentiation par recursion (sans return intermediaire) */
int power(int base, int exp) {
    int result = 1;
    if (exp > 0) {
        result = base * power(base, exp - 1);
    }
    return result;
}
int main() {
    return power(2, 7);
}
