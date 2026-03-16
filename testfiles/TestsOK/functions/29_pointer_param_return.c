/* fonction modifiant un pointeur et renvoyant la valeur écrite */
int set_and_get(int *p, int v) {
    *p = v;
    return *p;
}

int main() {
    int x = 5;
    int y = set_and_get(&x, 17);
    return x + y; /* 17 + 17 = 34 */
}

