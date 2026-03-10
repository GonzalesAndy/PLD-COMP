/* utiliser le retour d'une fonction dans une condition */
int is_positive(int x) {
    int r = 0;
    if (x > 0) {
        r = 1;
    }
    return r;
}
int main() {
    int result = 0;
    if (is_positive(5)) {
        result = 42;
    }
    return result;
}
