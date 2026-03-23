#include <stdio.h>

// Fonction qui prend 2 paramètres
int add(int a, int b) {
    return a + b;
}

int main() {
    // Appel incorrect : trop de paramètres
    int result = add(5, 10, 15);
    
    printf("Résultat: %d\n", result);
    return 0;
}