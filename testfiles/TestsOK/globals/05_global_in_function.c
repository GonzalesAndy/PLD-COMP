int g = 10;

int add_to_g(int x) {
    g = g + x;
    return g;
}

int main() {
    add_to_g(5);
    return g;
}
