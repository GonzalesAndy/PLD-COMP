// Larger array
int main() {
    int arr[20];
    int i = 0;
    
    while (i < 20) {
        arr[i] = i;
        i = i + 1;
    }
    
    return arr[19];  // Expected: 19
}
