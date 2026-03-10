// boundary equality: exact equality at the limit value
int main() {
    int x;
    int r;
    x = 10;
    r = 0;
    if (x == 10) {
        r = 10;
    } else {
        r = 0;
    }
    if (x == 9) {
        r = 0;
    }
    return r;
}
