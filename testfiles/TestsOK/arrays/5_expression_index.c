// Array with expression as index
int main() {
    int arr[5];
    
    arr[0] = 10;
    arr[1] = 20;
    arr[2] = 30;
    arr[3] = 40;
    arr[4] = 50;
    
    int x = 1;
    return arr[x + 1];  // Expected: 30
}
