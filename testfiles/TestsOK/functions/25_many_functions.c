/* beaucoup de fonctions definies et utilisees ensemble */
int f1(int x) { return x + 1; }
int f2(int x) { return x * 2; }
int f3(int x) { return x - 3; }
int f4(int x) { return x / 2; }

int main() {
    int a = f1(10);
    int b = f2(a);
    int c = f3(b);
    int d = f4(c);
    return d;
}

