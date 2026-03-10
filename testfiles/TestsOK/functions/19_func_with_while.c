/* fonction avec boucle while */
int sum_to(int n) {
    int s = 0;
    int i = 1;
    while (i < n + 1) {
        s = s + i;
        i = i + 1;
    }
    return s;
}
int main() {
    return sum_to(10);
}

