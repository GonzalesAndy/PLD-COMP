int main() {
    int a = 1;
    int b = 2;
    {
        int a = 10;
        b = a + b;
    }
    return b;
}
