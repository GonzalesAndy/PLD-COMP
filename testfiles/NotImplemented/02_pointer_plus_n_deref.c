int get_at(int* p, int n) {
    return *(p + n);
}

int main() {
    int t[3];
    t[0] = 10;
    t[1] = 20;
    t[2] = 30;
    return get_at(&t[0], 2);
}
