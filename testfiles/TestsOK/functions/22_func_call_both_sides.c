/* appels de fonctions des deux cotes d'un operateur */
int left() { return 10; }
int right() { return 3; }
int main() {
    return left() * right() + left() - right();
}

