int main() {
    int acc = 1;

    acc = acc + 2;
    int x = 3;

    {
        int y = x + 4;
        acc = acc + y;
    }

    int z = acc * x;
    return z;
}

