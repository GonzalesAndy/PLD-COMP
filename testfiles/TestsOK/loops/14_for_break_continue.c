int main() {
    int sum = 0;
    int i;
    for (i = 0; i < 20; i = i + 1) {
        if (i < 5) continue;
        if (i == 15) break;
        sum = sum + i;
    }
    return sum;
}
