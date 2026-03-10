// nested if/else: inner branch only reachable when outer is taken
int main() {
    int x;
    int r;
    x = 5;
    r = 0;
    if (x > 3) {
        if (x > 4) {
            r = 2;
        } else {
            r = 1;
        }
    } else {
        r = 0;
    }
    return r;
}
