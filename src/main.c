#include "main.h"
#include "milis.h"
#include "swspi.h"
#include "swi2c.h"
#include "bme280.h"

void init(void)
{
    CLK_HSIPrescalerConfig(CLK_PRESCALER_HSIDIV1);
    init_milis();
    GPIOINIT(LED, GPIO_MODE_OUT_PP_LOW_SLOW);
    swi2c_init();
    swspi_init();
}

// Sedm číslic v režimu Code B, levá číslice jako symbol veličiny.
void display_number(int32_t value, uint8_t label)
{
    uint8_t i, digit, negative = value < 0;
    uint32_t number = negative ? -(uint32_t)value : (uint32_t)value;
    for (i = 0; i < 7; i++) {
        digit = 15; // prázdná číslice
        if (number || i <= 2) {
            digit = number % 10;
            number /= 10;
            if (i == 2) digit |= 0x80; // desetinná tečka
        } else if (negative) {
            digit = 10; // minus
            negative = 0;
        }
        swspi_tx2x8(SWSPI_DIGIT0 + i, digit);
    }
    swspi_tx2x8(SWSPI_DIGIT7, label);
}

int main(void)
{
    uint32_t time, page_time, pressure = 0, humidity = 0;
    int32_t temperature = 0;
    uint8_t measuring = 0, ready = 0, valid = 0, page = 0, i;
    init();

    // Inicializace displeje podle školního příkladu.
    swspi_tx2x8(SWSPI_SHUTDOWN, SWSPI_DISPLAY_OFF);
    swspi_tx2x8(SWSPI_SCAN_LIMIT, 7);
    swspi_tx2x8(SWSPI_DECODE_MODE, 0x7f);
    swspi_tx2x8(SWSPI_INTENSITY, 1);
    swspi_tx2x8(SWSPI_DISPLAY_TEST, SWSPI_DISPLAY_TEST_OFF);
    for (i = SWSPI_DIGIT0; i < SWSPI_DIGIT7; i++) swspi_tx2x8(i, 15);
    swspi_tx2x8(SWSPI_DIGIT7, 0);
    swspi_tx2x8(SWSPI_SHUTDOWN, SWSPI_DISPLAY_ON);

    time = milis() - 2000;
    page_time = milis();
    while (1) {
        if (!measuring && milis() - time >= 2000) {
            time = milis();
            if (!ready) ready = bme_init();
            if (ready && bme_start()) {
                // Cas mereni pocitame az od dokonceni I2C zapisu.
                time = milis();
                measuring = 1;
            } else { ready = 0; valid = 0; }
        }
        if (measuring && milis() - time >= 50) {
            valid = bme_measure(&temperature, &pressure, &humidity);
            ready = valid;
            measuring = 0;
            if (valid) REVERSE(LED);
        }
        if (milis() - page_time >= 2000) {
            page_time = milis();
            if (!valid) {
                for (i = SWSPI_DIGIT0; i < SWSPI_DIGIT7; i++) swspi_tx2x8(i, 15);
                swspi_tx2x8(SWSPI_DIGIT7, 0x4f); // E
            } else {
                if (page == 0) display_number(temperature, 0x4e); // C
                if (page == 1) display_number(pressure, 0x67); // P
                if (page == 2) display_number(humidity, 0x37); // H
                page = (page + 1) % 3;
            }
        }
    }
}
#include "__assert__.h"
