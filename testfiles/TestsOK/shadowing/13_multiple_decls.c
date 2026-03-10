int main() {
    int a = 1, b = 2;
    {
        int a = 10, c = 3;
        b = a + c;
    }
    return b;
}
