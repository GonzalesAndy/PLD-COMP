double foo() {
    double a = 45.3;
    double b = a;
    return b;
}

int main() {
    double res = foo();
    return res; // tronque et retourne 45
}