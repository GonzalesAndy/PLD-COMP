#include <stdint.h>
#include <inttypes.h>

int main() {
    int32_t a = 12;
    uint8_t b = 3;
    float f = 2.5f;
    double d = f + a + b;
    return (int)d;
}

