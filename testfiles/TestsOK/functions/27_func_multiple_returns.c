/* fonction avec multiples return via if/else */
int classify(int x) {
    if (x > 100) {
        return 3;
    }
    if (x > 10) {
        return 2;
    }
    if (x > 0) {
        return 1;
    }
    return 0;
}
int main() {
    int a = classify(200);
    int b = classify(50);
    int c = classify(5);
    int d = classify(0);
    return a * 27 + b * 9 + c * 3 + d;
}

