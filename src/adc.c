#include "stm32f411xe.h"
#include "adc.h"

/* The register setup is given and explained. Your parts are marked TODO.
 *
 * Header pin:  A0   A1   A2   A3   A4   A5
 * Chip pin:    PA0  PA1  PA4  PB0  PC1  PC0
 * ADC channel: 0    1    4    8    11   10    (17 = the internal reference) */

#define VREFINT_CHANNEL 17U
#define VREFINT_CAL (*(const volatile uint16_t *)0x1FFF7A2AUL)   /* factory count at VDDA = 3300 mV */

/* ==== Lesson 6: one reading at a time ==== */

/* ---- Setup, given ---- */

/* Each channel has a 3-bit sampling time: channels 0 to 9 in SMPR2, 10 to 18 in SMPR1. */
static void set_sample_time(uint32_t channel, uint32_t code)
{
    if (channel >= 10U) {
        uint32_t pos = (channel - 10U) * 3U;
        ADC1->SMPR1 = (ADC1->SMPR1 & ~(7UL << pos)) | (code << pos);
    } else {
        uint32_t pos = channel * 3U;
        ADC1->SMPR2 = (ADC1->SMPR2 & ~(7UL << pos)) | (code << pos);
    }
}

void adc_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOBEN | RCC_AHB1ENR_GPIOCEN;
    RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;
    (void)RCC->APB2ENR;

    /* Analog mode (11) disconnects the pin's digital input, which would add noise. */
    GPIOA->MODER |= GPIO_MODER_MODER0 | GPIO_MODER_MODER1 | GPIO_MODER_MODER4;
    GPIOB->MODER |= GPIO_MODER_MODER0;
    GPIOC->MODER |= GPIO_MODER_MODER0 | GPIO_MODER_MODER1;

    /* ADC clock = PCLK2 / 4 = 25 MHz (36 MHz is the limit). TSVREFE switches on the
     * internal reference. VBATE stays off: we do not measure the VBAT pin. */
    ADC->CCR &= ~(ADC_CCR_ADCPRE | ADC_CCR_VBATE);
    ADC->CCR |= ADC_CCR_ADCPRE_0 | ADC_CCR_TSVREFE;

    static const uint8_t channels[] = { 0, 1, 4, 8, 10, 11 };
    for (uint32_t i = 0; i < sizeof channels; i++) {
        set_sample_time(channels[i], 4U);             /* code 4 = 84 cycles = 3.4 us */
    }
    set_sample_time(VREFINT_CHANNEL, 7U);             /* code 7 = 480 cycles: a weak source */

    ADC1->CR2 |= ADC_CR2_ADON;                        /* switch on, then let it settle */
    for (volatile uint32_t i = 0; i < 1000U; i++) { }
}

/* A sequence of one conversion, with this channel in first place. */
static inline void adc_select(uint32_t channel)
{
    ADC1->SQR1 &= ~ADC_SQR1_L;                        /* length code 0 = one conversion */
    ADC1->SQR3 = channel;
}

/* ---- Yours ---- */

uint32_t adc_read_once(uint32_t channel)
{
    /* TODO (Task 6.2): select the channel, start (SWSTART in ADC1->CR2),
     * wait for "end of conversion" (EOC in ADC1->SR), return ADC1->DR.
     * Reading DR also clears EOC. */
    (void)channel;
    return 0U;
}

uint32_t adc_raw_to_mv(uint32_t raw, uint32_t vdda_mv)
{
    /* TODO (Task 6.2) */
    (void)raw;
    (void)vdda_mv;
    return 0U;
}

uint32_t adc_measure_vdda_mv(void)
{
    /* TODO (Task 6.2): use VREFINT_CHANNEL, VREFINT_CAL and your formula from Task 6.1 */
    return 0U;
}

/* ==== Lesson 7: timer-triggered scan with DMA ==== */

#define HALF_LEN (ADC_SCANS_PER_BLOCK * ADC_NUM_CHANNELS)        /* 60 readings */

static volatile uint16_t s_dma[2U * HALF_LEN];                   /* the DMA writes here */

/* ---- Setup, given ---- */

void adc_scan_start(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_DMA2EN;
    (void)RCC->AHB1ENR;

    /* PA8 (header D7) as an output, to show the handler on the logic analyzer. */
    GPIOA->MODER &= ~GPIO_MODER_MODER8;
    GPIOA->MODER |= GPIO_MODER_MODER8_0;

    /* 1. The DMA stream. It can only be changed while it's off. */
    DMA2_Stream0->CR &= ~DMA_SxCR_EN;
    while (DMA2_Stream0->CR & DMA_SxCR_EN) { }
    DMA2->LIFCR = DMA_LIFCR_CTCIF0 | DMA_LIFCR_CHTIF0 | DMA_LIFCR_CTEIF0
                | DMA_LIFCR_CDMEIF0 | DMA_LIFCR_CFEIF0;          /* forget old flags */

    DMA2_Stream0->PAR  = (uint32_t)&ADC1->DR;         /* take from here */
    DMA2_Stream0->M0AR = (uint32_t)s_dma;             /* put it here */
    DMA2_Stream0->NDTR = 2U * HALF_LEN;               /* this many readings, not bytes */
    DMA2_Stream0->CR   = DMA_SxCR_PL_1                           /* high priority; CHSEL 0 = ADC1 */
                       | DMA_SxCR_MSIZE_0 | DMA_SxCR_PSIZE_0     /* 16 bits on both sides */
                       | DMA_SxCR_MINC                           /* memory address moves along */
                       | DMA_SxCR_CIRC                           /* start over at the end */
                       | DMA_SxCR_HTIE | DMA_SxCR_TCIE           /* bells at half and at the end */
                       | DMA_SxCR_TEIE;                          /* and on an error */
    NVIC_SetPriority(DMA2_Stream0_IRQn, 1);
    NVIC_EnableIRQ(DMA2_Stream0_IRQn);
    DMA2_Stream0->CR |= DMA_SxCR_EN;                  /* ready before the first reading arrives */

    /* 2. The ADC: six channels per trigger, in the order of A0 to A5. */
    ADC1->SQR1 = (ADC_NUM_CHANNELS - 1U) << ADC_SQR1_L_Pos;
    ADC1->SQR3 = (0U << 0) | (1U << 5) | (4U << 10) | (8U << 15) | (11U << 20) | (10U << 25);
    ADC1->SR   = 0U;
    ADC1->CR1 |= ADC_CR1_SCAN;                        /* work through the whole list */
    ADC1->CR2 &= ~(ADC_CR2_EXTSEL | ADC_CR2_EXTEN | ADC_CR2_CONT);
    ADC1->CR2 |= ADC_CR2_DMA | ADC_CR2_DDS            /* ask the DMA, and never stop asking */
               | ADC_CR2_EXTSEL_3                     /* 1000 = TIM3 TRGO starts a scan */
               | ADC_CR2_EXTEN_0;                     /* on its rising edge */
}

/* Each of these answers "did this bell ring?" and clears the flag, so it's true once per ring. */
static inline bool take_first_half_done(void)
{
    if ((DMA2->LISR & DMA_LISR_HTIF0) == 0U) { return false; }
    DMA2->LIFCR = DMA_LIFCR_CHTIF0;
    return true;
}

static inline bool take_second_half_done(void)
{
    if ((DMA2->LISR & DMA_LISR_TCIF0) == 0U) { return false; }
    DMA2->LIFCR = DMA_LIFCR_CTCIF0;
    return true;
}

static inline bool take_dma_error(void)
{
    if ((DMA2->LISR & DMA_LISR_TEIF0) == 0U) { return false; }
    DMA2->LIFCR = DMA_LIFCR_CTEIF0;
    return true;
}

static inline bool take_adc_overrun(void)
{
    if ((ADC1->SR & ADC_SR_OVR) == 0U) { return false; }
    ADC1->SR = ~ADC_SR_OVR;
    return true;
}

/* ---- Yours ---- */

void DMA2_Stream0_IRQHandler(void)
{
    GPIOA->BSRR = GPIO_BSRR_BS8;                      /* D7 high: handler running */

    /* TODO (Task 7.2): for each half that is done, average it into your latest block
     * and count the block. Count errors too. */

    GPIOA->BSRR = GPIO_BSRR_BR8;                      /* D7 low: handler finished */
}

bool adc_latest(adc_block_t *out)
{
    /* TODO (Task 7.3): hand over a copy that can't be half old and half new */
    (void)out;
    return false;
}

uint32_t adc_error_count(void)
{
    /* TODO (Task 7.3) */
    return 0U;
}
