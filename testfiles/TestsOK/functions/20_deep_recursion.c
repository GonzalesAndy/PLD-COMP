/* recursion profonde pour tester la pile */
int depth(int n) {
    int result = 0;
    if (n > 0) {
        result = 1 + depth(n - 1);
    }
    return result;
}
int main() {
    return depth(100);
}
