#include <zephyr/kernel.h>

/*
 * Atividade 3 - LED verde piscando usando registradores
 *
 * Placa: FRDM-KL25Z
 * LED verde: PTB19
 *
 * Como o LED é active low:
 * - nível lógico 0 no pino -> LED aceso
 * - nível lógico 1 no pino -> LED apagado
 */

/* Registrador para habilitar clock das portas */
#define SIM_SCGC5       (*((volatile unsigned int *)0x40048038))

/* Registrador de controle do pino PTB19 */
#define PORTB_PCR19     (*((volatile unsigned int *)0x4004A04C))

/* Registradores GPIO da porta B */
#define GPIOB_PDOR      (*((volatile unsigned int *)0x400FF040))
#define GPIOB_PSOR      (*((volatile unsigned int *)0x400FF044))
#define GPIOB_PCOR      (*((volatile unsigned int *)0x400FF048))
#define GPIOB_PTOR      (*((volatile unsigned int *)0x400FF04C))
#define GPIOB_PDDR      (*((volatile unsigned int *)0x400FF054))

/* Máscaras utilizadas */
#define PORTB_CLOCK_MASK    (1U << 10)
#define GREEN_LED_MASK      (1U << 19)
#define GPIO_MUX_MASK       (7U << 8)
#define GPIO_MUX_ALT1       (1U << 8)

/*
 * Função de atraso aproximado.
 * O valor interno foi mantido conforme a solução original.
 */
void delayMs(int n)
{
    volatile int i;
    volatile int j;

    for (i = 0; i < n; i++) {
        for (j = 0; j < 21000; j++) {
            /* espera ativa */
        }
    }
}

/*
 * Configura o pino PTB19 como GPIO de saída.
 */
static void init_green_led(void)
{
    /* 1. Habilita o clock da porta B */
    SIM_SCGC5 |= PORTB_CLOCK_MASK;

    /*
     * 2. Configura o PTB19 como GPIO.
     * O campo MUX fica nos bits 10, 9 e 8.
     * Para GPIO, usamos MUX = 001.
     */
    PORTB_PCR19 &= ~GPIO_MUX_MASK;
    PORTB_PCR19 |= GPIO_MUX_ALT1;

    /* 3. Define PTB19 como saída */
    GPIOB_PDDR |= GREEN_LED_MASK;

    /*
     * 4. Começa com o LED apagado.
     * Como o LED é active low, colocar o pino em 1 apaga o LED.
     */
    GPIOB_PSOR = GREEN_LED_MASK;
}

/*
 * Alterna o estado do LED verde.
 */
static void toggle_green_led(void)
{
    GPIOB_PTOR = GREEN_LED_MASK;
}

void main(void)
{
    init_green_led();

    while (1) {
        toggle_green_led();
        delayMs(1000);

        toggle_green_led();
        delayMs(1000);
    }
}



