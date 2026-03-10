/* recursion : fibonacci sans return intermediaire */
int fib(int n) {
    int result = n;
    if (n > 1) {
        result = fib(n - 1) + fib(n - 2);
    }
    return result;
}
int main() {
    return fib(10);
}
