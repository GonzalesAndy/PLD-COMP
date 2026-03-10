/* composition complexe de fonctions dans une expression */
int add(int a, int b) { return a + b; }
int mul(int a, int b) { return a * b; }
int sub(int a, int b) { return a - b; }

int main() {
    /* (3+4) * (10-2) - 5 = 7 * 8 - 5 = 51 */
    int r = sub(mul(add(3, 4), sub(10, 2)), 5);
    return r;
}

