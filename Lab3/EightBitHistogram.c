uint16_t EightBitHistogram(uint16_t width, uint16_t height, uint8_t * p_image, uint16_t * p_histogram)
{
    uint32_t image_size = width * height; // 32 bits pq o máximo que pode dar em uma multiplicação é o dobro de bits (Muita atenção na aula B) ) 

    if (image_size > 65536) // Se a imagem for maior que 64kb retorna 0
        return 0;

    for (int i=0;i < 256;i++) // 256 pq o vetor vai de 0 a 255 (8 bits)
        p_histogram[i] = 0;
    
    /* Fiz primeiramente assim, mas está errado:

    for (int i=0;i<height;i++) // Para cada linha:
        for (int j=0;j<width;j++) // Para cada coluna:
            p_histogram[p_image[i][j]]++;  // soma 1 na posicao correspondente a cor do pixel em questão
    
    */

    // Na verdade é um ponteiro, não uma matriz, então:
    for (int i=0;i<image_size;i++)
        p_histogram[p_image[i]]++;

    return image_size;
}