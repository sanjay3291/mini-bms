#ifndef ADC_H
#define ADC_H
#include <stdint.h>
#include <stdbool.h>

/* Lesson 6: one reading at a time */
void adc_init(void);
uint32_t adc_read_once(uint32_t channel);                  /* 0 to 4095, waits a few us */
uint32_t adc_raw_to_mv(uint32_t raw, uint32_t vdda_mv);
uint32_t adc_measure_vdda_mv(void);                        /* from the internal reference */

/* Lesson 7: 1 kHz scan of 6 inputs with DMA */
#define ADC_NUM_CHANNELS     6U    /* A0..A3 = cell 1..4, A4..A5 = NTC 1..2 */
#define ADC_SCANS_PER_BLOCK 10U    /* one finished block every 10 ms */

typedef struct {
    uint32_t sequence;                       /* +1 for every finished block */
    uint16_t avg_raw[ADC_NUM_CHANNELS];      /* average of ADC_SCANS_PER_BLOCK samples */
} adc_block_t;

void adc_scan_start(void);                   /* do not call adc_read_once after this */
bool adc_latest(adc_block_t *out);           /* false until the first block is ready */
uint32_t adc_error_count(void);              /* ADC overruns + DMA transfer errors */
#endif
