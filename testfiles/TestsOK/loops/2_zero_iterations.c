// zero iterations: condition false from the start, body never executes
int main() {
    int x;
    x = 42;
    while (x < 0) {
        x = x + 1;
    }
    return x;
}
