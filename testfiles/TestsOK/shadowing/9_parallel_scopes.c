int main() {
    int x = 1;
    {
        int y = 2;
        x = x + y;
    }
    {
        int y = 3;
        x = x + y;
    }
    return x;
}
