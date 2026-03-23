int main() {
    int x = 5;
    int y = 0;

    y = (x = 9);
    y = y + (-x);
    y = y + (!0);
    y = y + (!1);

    return y;
}

