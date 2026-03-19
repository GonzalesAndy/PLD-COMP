// Multiple modifications to same element
int main() {
    int arr[3];
    
    arr[0] = 5;
    arr[0] = arr[0] + 3;  // arr[0] = 8
    arr[0] = arr[0] * 2;  // arr[0] = 16
    
    return arr[0];  // Expected: 16
}
