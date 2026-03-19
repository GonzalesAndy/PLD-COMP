// Partial array initialization (should pad with zeros)
int main() {
    int arr[5] = {1, 2, 3};
    
    return arr[4];  // Expected: 0 (uninitialized should be 0)
}
