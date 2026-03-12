/* utiliser le retour d'une fonction dans une expression */
int square(int x) {
    return x * x;
}
int main() {
    int a = square(5) + 3;
    return a;
}

