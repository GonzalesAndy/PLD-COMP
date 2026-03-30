int sum(int a[], int n) {
    int i = 0;
    int s = 0;
    while (i < n) {
        s = s + a[i];
        i = i + 1;
    }
    return s;
}

int main() {
    int t[4];
    t[0] = 1;
    t[1] = 2;
    t[2] = 3;
    t[3] = 4;
    return sum(t, 4);
}
