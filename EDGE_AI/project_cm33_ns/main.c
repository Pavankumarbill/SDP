#include "cy_pdl.h"
#include "cybsp.h"
#include "cycfg.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

#define SLAVE_ADDR          (0x24U)
#define SUBADDR_RAW_POS     (0x00U)
#define I2C_TIMEOUT_MS      (100U)

/* Use generated I2C_CTRL_HW and I2C_CTRL_config from cycfg_peripherals.h */
#define I2C_CTRL_CFG        I2C_CTRL_config

/* 0U = P8[2] wired to PSoC 4000T P3[0], 1U = onboard SW2 (P8[3]) for bring-up */
#define USE_SW2_PIN         (0U)

#define CHG_IRQ_PORT        (GPIO_PRT8)
#if (USE_SW2_PIN != 0U)
#define CHG_IRQ_PIN         (3U)
#else
#define CHG_IRQ_PIN         (2U)
#endif
#define CHG_IRQ_HSIOM       (HSIOM_SEL_GPIO)
#define CHG_IRQ_NUM         (ioss_interrupts_gpio_8_IRQn)
#define CHG_IRQ_PRIO        (3U)

static cy_stc_scb_i2c_context_t i2c_ctx;
static cy_stc_scb_uart_context_t uart_ctx;
static volatile bool level_changed = false;

static void uart_puts(const char *s);
static void chg_pin_isr(void);
static void init_chg_pin_irq(void);
static bool read_level_16(uint16_t *out_val, cy_en_scb_i2c_status_t *out_err);

int main(void)
{
    if (cybsp_init() != CY_RSLT_SUCCESS)
    {
        CY_ASSERT(0U);
    }

    (void)Cy_SCB_UART_Init(CYBSP_DEBUG_UART_HW, &CYBSP_DEBUG_UART_config, &uart_ctx);
    Cy_SCB_UART_Enable(CYBSP_DEBUG_UART_HW);
    uart_puts("BOOT\r\n");

    if (Cy_SCB_I2C_Init(I2C_CTRL_HW, &I2C_CTRL_CFG, &i2c_ctx) != CY_SCB_I2C_SUCCESS)
    {
        uart_puts("I2C init err\r\n");
        CY_ASSERT(0U);
    }
    Cy_SCB_I2C_Enable(I2C_CTRL_HW);

    init_chg_pin_irq();
    __enable_irq();

    for (;;)
    {
        if (level_changed)
        {
            uint16_t level = 0U;
            cy_en_scb_i2c_status_t err = CY_SCB_I2C_SUCCESS;
            char msg[32];

            NVIC_DisableIRQ(CHG_IRQ_NUM);
            level_changed = false;
            NVIC_EnableIRQ(CHG_IRQ_NUM);

            if (read_level_16(&level, &err))
            {
                (void)snprintf(msg, sizeof(msg), "%u\r\n", (unsigned int)level);
            }
            else
            {
                (void)snprintf(msg, sizeof(msg), "I2C err: 0x%06lX\r\n", (unsigned long)err);
            }
            uart_puts(msg);
        }
    }
}

static void chg_pin_isr(void)
{
    if (Cy_GPIO_GetInterruptStatus(CHG_IRQ_PORT, CHG_IRQ_PIN) != 0UL)
    {
        Cy_GPIO_ClearInterrupt(CHG_IRQ_PORT, CHG_IRQ_PIN);
        level_changed = true;
    }
}

static void init_chg_pin_irq(void)
{
    const cy_stc_sysint_t cfg =
    {
        .intrSrc      = CHG_IRQ_NUM,
        .intrPriority = CHG_IRQ_PRIO,
    };

    Cy_GPIO_Pin_FastInit(CHG_IRQ_PORT, CHG_IRQ_PIN, CY_GPIO_DM_PULLUP, 1UL, CHG_IRQ_HSIOM);
    Cy_GPIO_SetInterruptEdge(CHG_IRQ_PORT, CHG_IRQ_PIN, CY_GPIO_INTR_FALLING);
    Cy_GPIO_ClearInterrupt(CHG_IRQ_PORT, CHG_IRQ_PIN);
    Cy_GPIO_SetInterruptMask(CHG_IRQ_PORT, CHG_IRQ_PIN, 1UL);

    if (Cy_SysInt_Init(&cfg, chg_pin_isr) != CY_RSLT_SUCCESS)
    {
        uart_puts("SysInt init err\r\n");
    }
    NVIC_ClearPendingIRQ(CHG_IRQ_NUM);
    NVIC_EnableIRQ(CHG_IRQ_NUM);
}

static bool read_level_16(uint16_t *out_val, cy_en_scb_i2c_status_t *out_err)
{
    cy_en_scb_i2c_status_t st;
    uint8_t raw[2] = { 0U, 0U };

    st = Cy_SCB_I2C_MasterSendStart(I2C_CTRL_HW, SLAVE_ADDR, CY_SCB_I2C_WRITE_XFER, I2C_TIMEOUT_MS, &i2c_ctx);
    if (st != CY_SCB_I2C_SUCCESS) goto fail;

    st = Cy_SCB_I2C_MasterWriteByte(I2C_CTRL_HW, SUBADDR_RAW_POS, I2C_TIMEOUT_MS, &i2c_ctx);
    if (st != CY_SCB_I2C_SUCCESS) goto fail;

    st = Cy_SCB_I2C_MasterSendReStart(I2C_CTRL_HW, SLAVE_ADDR, CY_SCB_I2C_READ_XFER, I2C_TIMEOUT_MS, &i2c_ctx);
    if (st != CY_SCB_I2C_SUCCESS) goto fail;

    st = Cy_SCB_I2C_MasterReadByte(I2C_CTRL_HW, CY_SCB_I2C_ACK, &raw[0], I2C_TIMEOUT_MS, &i2c_ctx);
    if (st != CY_SCB_I2C_SUCCESS) goto fail;

    st = Cy_SCB_I2C_MasterReadByte(I2C_CTRL_HW, CY_SCB_I2C_NAK, &raw[1], I2C_TIMEOUT_MS, &i2c_ctx);
    if (st != CY_SCB_I2C_SUCCESS) goto fail;

    st = Cy_SCB_I2C_MasterSendStop(I2C_CTRL_HW, I2C_TIMEOUT_MS, &i2c_ctx);
    if (st != CY_SCB_I2C_SUCCESS)
    {
        *out_err = st;
        return false;
    }

    *out_val = ((uint16_t)raw[1] << 8U) | (uint16_t)raw[0];
    *out_err = CY_SCB_I2C_SUCCESS;
    return true;

fail:
    (void)Cy_SCB_I2C_MasterSendStop(I2C_CTRL_HW, I2C_TIMEOUT_MS, &i2c_ctx);
    *out_err = st;
    return false;
}

static void uart_puts(const char *s)
{
    while (*s != '\0')
    {
        while (Cy_SCB_UART_Put(CYBSP_DEBUG_UART_HW, (uint32_t)(*s)) == 0UL) {}
        s++;
    }
}