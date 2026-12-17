#ifndef BOARD_H
#define BOARD_H

/* Nucleo-F411RE board facts (UM1724) */
#define LED_PORT        GPIOA
#define LED_PIN         5U      /* LD2, active high */

#define BUTTON_PORT     GPIOC
#define BUTTON_PIN      13U     /* B1, active low, external pull-up on the board */

#define VCP_UART        USART2  /* routed to the ST-LINK virtual COM port */
#define VCP_TX_PIN      2U      /* PA2, AF7 */
#define VCP_RX_PIN      3U      /* PA3, AF7 */

#define HCLK_HZ         100000000UL
#define PCLK1_HZ        50000000UL   /* APB1 max is 50 MHz */
#define PCLK2_HZ        100000000UL

#endif
