int main() {
    int a = 10;
    double b = 2.0;
    int c = 3;
    // a/c donne 3 (div entière), b*3 donne 6.0, 6.0 + 3 = 9.0
    double res = b * c + a / c; 
    return res; // Retourne 9
}