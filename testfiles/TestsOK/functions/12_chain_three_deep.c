/* chaine d'appels a 3 niveaux de profondeur */
int inc(int x) {
    return x + 1;
}
int dbl(int x) {
    return x * 2;
}
int process(int x) {
    return dbl(inc(x));
}
int main() {
    return process(10);
}

