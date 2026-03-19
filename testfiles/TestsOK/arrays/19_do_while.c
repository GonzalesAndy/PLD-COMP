// Array with do-while loop
int main() {
    int arr[5];
    int i = 0;
    
    do {
        arr[i] = i * 3;
        i = i + 1;
    } while (i < 5);
    
    return arr[4];  // Expected: 4 * 3 = 12
}
