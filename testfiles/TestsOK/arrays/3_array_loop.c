// Array with loop
int main() {
    int arr[3];
    int i = 0;
    
    while (i < 3) {
        arr[i] = i + 1;
        i = i + 1;
    }
    
    return arr[2];  // Expected: 3
}
