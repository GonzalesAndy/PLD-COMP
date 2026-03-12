/* passer le resultat d'un appel en argument d'un autre appel */
int add(int a, int b) {
    return a + b;
}
int mul(int a, int b) {
    return a * b;
}
int main() {
    return mul(add(2, 3), add(4, 1));
}

