// continue skips the rest of the body; code after continue is unreachable
// s is never incremented; loop terminates and returns i = 10
int main() {
    int i;
    int s;
    i = 0;
    s = 0;
    while (i < 10) {
        i = i + 1;
        continue;
        s = s + 1;
    }
    return i;
}
