int main() {
    int a = 5;
    int b = 0;
    int c = 3;
    
    // Mixed logical and arithmetic
    int result1 = (a > 2) && (b < 1);     // 1 && 1 = 1
    int result2 = (a == 0) || (c != 0);   // 0 || 1 = 1
    int result3 = a && b || c;            // (5 && 0) || 3 = 0 || 1 = 1
    
    // Nested with arithmetic
    int result4 = (a + b) && (c - 1);     // 5 && 2 = 1
    int result5 = (a * 0) || (c / 2);     // 0 || 1 = 1
    
    // Complex combination
    int result6 = (a > b) && (c || b) && (a - c);  // 1 && 1 && 2 = 1
    
    return result1 + result2 + result3 + result4 + result5 + result6;  // Should return 6
}