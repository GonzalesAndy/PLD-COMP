int main() {
    double a = 5.0;
    int b = 2;
    int c = a & b; // ERREUR : Operateur & interdit sur double !
    return c;
}