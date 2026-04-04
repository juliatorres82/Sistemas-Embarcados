#include <stdint.h>
#include <stdio.h> // Trocamos iostream por stdio.h

extern "C" uint16_t EightBitHistogram(uint16_t width, uint16_t height, uint8_t * p_image, uint16_t * p_histogram);

#define WIDTH0 4
#define HEIGHT0 3

const uint8_t image0[HEIGHT0][WIDTH0] = {
    { 20, 16, 16, 18 },
    { 255, 255, 0, 0 },
    { 32, 32, 32, 32 }
};

int main(int argc, char ** argv)
{
    uint16_t meu_histograma[256];

    uint16_t pixels_processados = EightBitHistogram(WIDTH0, HEIGHT0, (uint8_t*)image0, meu_histograma);

    // Usando printf ao invés de std::cout
    printf("Pixels processados (esperado 12): %u\n", pixels_processados);

    return 0;
}