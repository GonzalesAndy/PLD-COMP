/* somme des chiffres d'un nombre, recursif */
int sum_digits(int n) {
    int result = 0;
    if (n > 0) {
        result = n - (n / 10) * 10 + sum_digits(n / 10);
    }
    return result;
}
int main() {
    return sum_digits(12345);
}
