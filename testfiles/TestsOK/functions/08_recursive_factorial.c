/* recursion : factorielle sans return intermediaire */
int fact(int n) {
    int result = 1;
    if (n > 1) {
        result = n * fact(n - 1);
    }
    return result;
}
int main() {
    return fact(5);
}
