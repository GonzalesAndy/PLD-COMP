int g = 2;
int h;

int incg(int v) {
    g = g + v;
    return g;
}

int main() {
    h = 3;
    return incg(h);
}

