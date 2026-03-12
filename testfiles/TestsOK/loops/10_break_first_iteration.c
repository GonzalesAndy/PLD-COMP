// break on first iteration: body executes once, break fires, value unchanged = 42
int main() {
    int x;
    x = 42;
    while (x > 0) {
        break;
        x = 0;
    }
    return x;
}
