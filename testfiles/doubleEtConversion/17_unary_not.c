int main() {
    double a = 3.14;
    double b = 0.0;
    int res = 0;
    
    // Le not (!) donne int (0 ou 1) même sur un double
    if (!a) { res = res + 1; } // Non executé (a n'est pas 0.0)
    if (!b) { res = res + 2; } // Executé (b est 0.0)

    return res; // Retourne 2
}