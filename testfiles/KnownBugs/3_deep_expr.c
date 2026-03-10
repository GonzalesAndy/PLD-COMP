/* expressions tres profondes imbriquees : peut causer pb de temporaires */
int main() {
    int x;
    x = (1 + 2) * (3 + 4) + (5 - 6) * (7 + 8);
    return x;
}

