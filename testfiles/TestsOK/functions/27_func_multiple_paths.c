/* classification par if/else sans return intermediaire */
int classify(int x) {
    int result = 0;
    if (x > 100) {
        result = 3;
    } else {
        if (x > 10) {
            result = 2;
        } else {
            if (x > 0) {
                result = 1;
            }
        }
    }
    return result;
}
int main() {
    int a = classify(200);
    int b = classify(50);
    int c = classify(5);
    int d = classify(0);
    return a * 27 + b * 9 + c * 3 + d;
}

