int main() {
    int i;
    int j = 0;
    int sum = 0;

    for (i = 0; i < 20; i = i + 1) {
        if (i == 3) continue;
        if (i == 13) break;
        sum = sum + i;
    }

    do {
        j = j + 1;
        sum = sum + 2;
    } while (j < 3);

    return sum;
}

