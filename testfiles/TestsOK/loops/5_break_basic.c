// break: exit loop early when i==5; sum = 0+1+2+3+4 = 10
int main() {
    int i;
    int sum;
    i = 0;
    sum = 0;
    while (i < 10) {
        if (i == 5) {
            break;
        }
        sum = sum + i;
        i = i + 1;
    }
    return sum;
}
