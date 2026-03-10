/* variables locales dans la fonction appelee */
int compute(int a, int b) {
    int sum = a + b;
    int diff = a - b;
    int product = sum * diff;
    return product;
}
int main() {
    return compute(10, 3);
}

