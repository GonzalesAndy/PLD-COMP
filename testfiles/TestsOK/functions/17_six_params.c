/* fonction avec 6 parametres (limite des registres x86-64) */
int sixargs(int a, int b, int c, int d, int e, int f) {
    return a + b + c + d + e + f;
}
int main() {
    return sixargs(1, 2, 3, 4, 5, 6);
}

