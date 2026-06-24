#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>
#include <stdbool.h>

#define VOLTS_MAX_OPTIONS 6
#define TIMEBASE_MAX_OPTIONS 9

typedef enum {
    RUN = 0,
    STOP = 1,
    SINGLE_SHOT = 2
} Mode;

typedef enum {
    BORDA_DESCIDA = 0,
    BORDA_SUBIDA = 1
} TipoBorda;

typedef enum {
    TIMEBASE_100US = 0,
    TIMEBASE_200US = 1,
    TIMEBASE_500US = 2,
    TIMEBASE_1MS   = 3,
    TIMEBASE_2MS   = 4,
    TIMEBASE_5MS   = 5,
    TIMEBASE_10MS  = 6,
    TIMEBASE_20MS  = 7,
    TIMEBASE_50MS  = 8
} EscalaHorizontal;

typedef enum {
    VOLTS_0_5 = 0,
    VOLTS_1_0 = 1,
    VOLTS_1_5 = 2,
    VOLTS_2_0 = 3,
    VOLTS_2_5 = 4,
    VOLTS_3_0 = 5
} EscalaVertical;

typedef struct {
    EscalaVertical escala_vertical;
    EscalaHorizontal escala_horizontal;
    float nivel_trigger;
    TipoBorda borda_trigger;
    Mode modo_atual;
} Config;

// 
extern const float LUT_EscalaVertical[VOLTS_MAX_OPTIONS];
extern const uint32_t LUT_EscalaHorizontal_us[TIMEBASE_MAX_OPTIONS];

/*
Na main tem que definir assim:

const float LUT_EscalaVertical[VOLTS_MAX_OPTIONS] = {
    0.5f, 1.0f, 1.5f, 2.0f, 2.5f, 3.0f
};

const uint32_t LUT_EscalaHorizontal_us[TIMEBASE_MAX_OPTIONS] = {
    100, 200, 500, 1000, 2000, 5000, 10000, 20000, 50000
};

*/

#endif /* CONFIG_H */