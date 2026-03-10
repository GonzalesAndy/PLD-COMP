/* fonction avec branchement conditionnel (sans return intermediaire) */
int abs_val(int x) {
    int result = x;
    if (x < 0) {
        result = -x;
    }
    return result;
}
int main() {
    int a = abs_val(-15);
    int b = abs_val(7);
    return a + b;
}
