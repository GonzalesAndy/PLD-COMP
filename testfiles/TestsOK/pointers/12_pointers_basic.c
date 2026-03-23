int main() {
    int x = 5;
    int y = 7;
    int* p = &x;

    *p = *p + y;

    return x;
}

