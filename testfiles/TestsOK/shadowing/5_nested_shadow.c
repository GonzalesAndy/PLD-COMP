int main() {
    int y = 5;
    {
        int y = 15;
        {
            int y = 25;
            y = y + 1;
        }
        y = y + 1;
    }
    return y;
}
