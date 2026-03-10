// while + if/else: accumulate even numbers only from 0 to 9; returns 20
int main() {
    int x;
    int sum;
    x = 0;
    sum = 0;
    while (x < 10) {
        if (x % 2 == 0) {
            sum = sum + x;
        } else {
            sum = sum + 0;
        }
        x = x + 1;
    }
    return sum;
}
