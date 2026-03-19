// Array with conditional
int main() {
    int arr[3];
    
    arr[0] = 10;
    arr[1] = 20;
    arr[2] = 30;
    
    if (arr[0] < arr[1]) {
        return arr[2];  // Expected: 30
    }
    
    return 0;
}
