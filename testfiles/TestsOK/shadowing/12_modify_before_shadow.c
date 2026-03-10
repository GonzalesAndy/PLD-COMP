int main() {
    int a = 5;
    {
        a = 10;
        int a = 20;
    }
    return a;
}
