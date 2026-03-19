// Array with nested loops
int main() {
    int arr[10];
    int i = 0;
    
    while (i < 5) {
        int j = 0;
        while (j < 2) {
            arr[i * 2 + j] = i + j;
            j = j + 1;
        }
        i = i + 1;
    }
    
    return arr[9];  // Expected: 4 + 1 = 5
}
