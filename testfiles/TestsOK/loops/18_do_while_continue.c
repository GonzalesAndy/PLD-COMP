int main() {
    int i = 0;
    int count = 0;
    do {
        i = i + 1;
        if (i % 2 == 0) continue;
        count = count + 1;
    } while (i < 10);
    return count;
}
