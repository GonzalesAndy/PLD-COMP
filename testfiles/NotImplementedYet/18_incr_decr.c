// Array element with increment/decrement
int main() {
    int arr[5];
    
    arr[0] = 10;
    arr[1] = 20;
    arr[2] = 30;
    
    arr[0]++;  // arr[0] = 11
    ++arr[1];  // arr[1] = 21
    arr[2]--;  // arr[2] = 29
    
    return arr[0] + arr[1] + arr[2];  // 11 + 21 + 29 = 61
}
