int main() {
    int x = 20;
    int y = 22;
    int *px = &x;
    int *py = &y;
    int z = *px + *py;
    return z;
}
