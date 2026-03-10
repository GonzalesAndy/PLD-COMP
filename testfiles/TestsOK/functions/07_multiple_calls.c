/* plusieurs appels de fonctions differentes */
int mul(int a, int b) {
    return a * b;
}
int sub(int a, int b) {
    return a - b;
}
int main() {
    int x = mul(3, 4);
    int y = sub(x, 2);
    return y;
}

