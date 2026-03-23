int g = 0;

int bump() {
    g = g + 1;
    return g;
}

int main() {
    int a = 0;
    int b = 1;

    if (a && bump()) {
        g = g + 100;
    }

    if (b || bump()) {
        g = g + 10;
    }

    return g;
}

