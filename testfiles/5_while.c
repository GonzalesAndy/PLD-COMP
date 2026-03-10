// hard while test
int main() {
    int x;
    x = 0;
    while (x < 10) {
        if (x % 2 == 0) {
            while (x < 5) {
                x = x + 1;
            }
        } else {
            while (x < 20) {
                x = x + 2;
            }
        }
        
    }
    return x;
}