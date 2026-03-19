// Array boundary - first and last element
int main() {
    int arr[10];
    int i = 0;
    
    while (i < 10) {
        arr[i] = i * 2;
        i = i + 1;
    }
    
    // First element
    int first = arr[0];
    // Last element
    int last = arr[9];
    
    return first + last;  // Expected: 0 + 18 = 18
}
