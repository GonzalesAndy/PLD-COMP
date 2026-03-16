/* utilisation de double : la grammaire l'accepte mais le backend ne gère pas ce type */
double fois_deux(double x) {
    return x * 2.0;
}

int main() {
    double y = fois_deux(1.5);
    return (int)y; /* devrait être rejeté tant que double n'est pas supporté */
}

