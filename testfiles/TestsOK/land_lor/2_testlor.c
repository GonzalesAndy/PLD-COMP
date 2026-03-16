int main () {
    int a;
    int b = 5 || 2;
    int c = 0 || 1;
    a = 0 || b || c;
    return a;
}