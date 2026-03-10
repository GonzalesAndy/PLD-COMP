/* appels imbriques : f(g(x)) */
int double_it(int x) {
    return x * 2;
}
int add_one(int x) {
    return x + 1;
}
int main() {
    return double_it(add_one(20));
}

