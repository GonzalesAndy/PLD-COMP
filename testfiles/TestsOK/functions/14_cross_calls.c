/* fonctions qui s'appellent entre elles */
int double_it(int x) {
    return x * 2;
}
int add_three(int x) {
    return x + 3;
}
int main() {
    int a = double_it(5);
    int b = add_three(a);
    int c = double_it(b);
    return c;
}

