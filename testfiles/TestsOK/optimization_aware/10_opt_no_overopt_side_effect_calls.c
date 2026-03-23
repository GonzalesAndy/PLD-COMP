int g = 0;

int bump() {
    g = g + 1;
    return g;
}

int main() {
    int a = bump();
    int b = bump();
    return a + b;
}

