int main() {
    int x = 1;
    int sum = 0;

    {
        int x = 2;
        sum = sum + x;
        {
            int x = 3;
            sum = sum + x;
        }
        sum = sum + x;
    }

    sum = sum + x;
    return sum;
}

