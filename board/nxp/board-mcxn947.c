#include <board.h>
#include <stdint.h>
#include "mcxn947.h"

#define SYSCON_BASE     0x40000000
#define SYSCON_PRESETCTRLCLR 0x140
#define SYSCON_SYSTICKCLKDIV_CPU0 0x300
#define SYSCON_SYSTICKCLKDIV_CPU1 0x304

#define SCG0_BASE       0x40044000
#define SCG_TRIM_LOCK_REG   0x8
#define SCG_CSR_REG     0x10
#define SCG_CSR_SCS_MASK                        (0xF000000U)
#define SCG_CSR_SCS_SHIFT                       (24U)
#define SCG_CSR_SCS(x)                           (((uint32_t)(((uint32_t)(x)) << SCG_CSR_SCS_SHIFT)) & SCG_CSR_SCS_MASK)

#define SCG_RCCR_REG    0x14
#define SCG_RCCR_SCS_MASK                        (0xF000000U)
#define SCG_RCCR_SCS_SHIFT                       (24U)
#define SCG_RCCR_SCS(x)                          (((uint32_t)(((uint32_t)(x)) << SCG_RCCR_SCS_SHIFT)) & SCG_RCCR_SCS_MASK)

#define SCG_FIRCCSR_REG 0x300
#define SCG_FIRCCSR_LK_MASK                      (0x800000U)
#define SCG_FIRCCSR_LK_SHIFT                     (23U)
/* 48MHZ clock for peripherals */
#define SCG_FIRCCSR_FIRC_SCLK_PERIPH_EN_MASK     (0x10U)
/* 144MHz clock for peripherals */
#define SCG_FIRCCSR_FIRC_FCLK_PERIPH_EN_MASK     (0x20U)

#define SCG_FIRCCFG_REG 0x308

#define SCG_APLLCSR_REG 0x500
#define SCG_APLLCSR_APLLPWREN_MASK               (0x1U)
#define SCG_APLLCSR_APLLCLKEN_MASK               (0x2U)

#define SCG_APLLCTRL_REG 0x504
#define SCG_APLLCTRL_SOURCE_MASK                 (0x6000000U)
#define SCG_APLLCTRL_SOURCE_SHIFT                (25U)
#define SCG_APLLCTRL_SOURCE(x)                   (((uint32_t)(((uint32_t)(x)) << SCG_APLLCTRL_SOURCE_SHIFT)) & SCG_APLLCTRL_SOURCE_MASK)
#define SCG_APLLCTRL_SELI_MASK                   (0x3F0U)
#define SCG_APLLCTRL_SELI_SHIFT                  (4U)
/*! SELI - Bandwidth select I (integration) value. */
#define SCG_APLLCTRL_SELI(x)                     (((uint32_t)(((uint32_t)(x)) << SCG_APLLCTRL_SELI_SHIFT)) & SCG_APLLCTRL_SELI_MASK)
#define SCG_APLLCTRL_SELP_MASK                   (0x7C00U)
#define SCG_APLLCTRL_SELP_SHIFT                  (10U)
/*! SELP - Bandwidth select P (proportional) value. */
#define SCG_APLLCTRL_SELP(x)                     (((uint32_t)(((uint32_t)(x)) << SCG_APLLCTRL_SELP_SHIFT)) & SCG_APLLCTRL_SELP_MASK)

#define SCG_APLLSTAT_REG 0x508
#define SCG_APLLNDIV_REG 0x50C
#define SCG_APLLNDIV_NREQ_SHIFT                  (31U)

#define SCG_APLLMDIV_REG 0x510
#define SCG_APLLMDIV_MREQ_SHIFT                  (31U)

#define SCG_APLLPDIV_REG 0x514
#define SCG_APLLPDIV_PREQ_SHIFT                 (31U)

#define SCG_APLLLOCK_CFG_REG    0x518
#define SCG_APLLSSCG0_REG   0x524
#define SCG_APLLSSCG1_REG   0x528

#define SCG_LDOCSR_REG 0x800


#define LPUART4_BASE    0x400b4000

#define CLK_GATE_REG_OFFSET_SHIFT 8U
#define CLK_GATE_REG_OFFSET_MASK  0xFFFFFF00U
#define CLK_GATE_BIT_SHIFT_SHIFT  0U
#define CLK_GATE_BIT_SHIFT_MASK   0x000000FFU

#define CLK_GATE_DEFINE(reg_offset, bit_shift)                                  \
    ((((reg_offset) << CLK_GATE_REG_OFFSET_SHIFT) & CLK_GATE_REG_OFFSET_MASK) | \
     (((bit_shift) << CLK_GATE_BIT_SHIFT_SHIFT) & CLK_GATE_BIT_SHIFT_MASK))

#define CLK_GATE_ABSTRACT_REG_OFFSET(x) (((uint32_t)(x)&CLK_GATE_REG_OFFSET_MASK) >> CLK_GATE_REG_OFFSET_SHIFT)
#define CLK_GATE_ABSTRACT_BITS_SHIFT(x) (((uint32_t)(x)&CLK_GATE_BIT_SHIFT_MASK) >> CLK_GATE_BIT_SHIFT_SHIFT)

#define AHB_CLK_CTRL0  0
#define AHB_CLK_CTRL1  1
#define AHB_CLK_CTRL2  2
#define AHB_CLK_CTRL3  3

enum _clock_gates {
    CLOCK_PORT1 = CLK_GATE_DEFINE(AHB_CLK_CTRL0, 14),
    CLOCK_LPUART4 = CLK_GATE_DEFINE(AHB_CLK_CTRL1, 15),
    CLOCK_SCG = CLK_GATE_DEFINE(AHB_CLK_CTRL2, 26),

    CLOCK_FLEXCOMM0 = CLK_GATE_DEFINE(AHB_CLK_CTRL1, 11),
    CLOCK_FLEXCOMM1 = CLK_GATE_DEFINE(AHB_CLK_CTRL1, 12),
    CLOCK_FLEXCOMM2 = CLK_GATE_DEFINE(AHB_CLK_CTRL1, 13),
    CLOCK_FLEXCOMM3 = CLK_GATE_DEFINE(AHB_CLK_CTRL1, 14),
    CLOCK_FLEXCOMM4 = CLK_GATE_DEFINE(AHB_CLK_CTRL1, 15),
};

/* TODO: Clean this madness up */
#define CLK_ATTACH_ID(mux, sel, pos) \
    ((((uint32_t)(mux) << 0U) | (((uint32_t)(sel) + 1U) & 0xFU) << 12U) << ((uint32_t)(pos)*16U))
#define MUX_A(mux, sel)           CLK_ATTACH_ID((mux), (sel), 0U)

#define GET_ID_ITEM(connection)      ((connection)&0xFFFFU)
#define GET_ID_NEXT_ITEM(connection) ((connection) >> 16U)
#define GET_ID_ITEM_MUX(connection)  (((uint16_t)connection) & 0xFFFU)
#define GET_ID_ITEM_SEL(connection)  ((uint8_t)((((uint32_t)(connection)&0xF000U) >> 12U) - 1U))

#define CM_SCGRCCRSCSCLKSEL 0x3FEU
#define CM_FCCLKSEL4        ((0x2C0 - 0x260) / 4)

enum _clock_muxes {
    FRO12M_TO_MAIN = MUX_A(CM_SCGRCCRSCSCLKSEL, 2),
    PLL0_TO_MAIN = MUX_A(CM_SCGRCCRSCSCLKSEL, 5),
    FRO12M_TO_FLEXCOMM4 = MUX_A(CM_FCCLKSEL4, 2),
};

enum _clock_divs {
    AHB_CLK_DIV = (0x380 - 0x300) / 4,
};

static uint32_t readl(uint32_t address)
{
    volatile uint32_t* ptr = (uint32_t*)address;
    return *ptr;
}

static void writel(uint32_t value, uint32_t address)
{
    volatile uint32_t* ptr = (uint32_t*)address;
    *ptr = value;
}

static void clock_enable(uint32_t clock)
{
    uint32_t reg_offset = CLK_GATE_ABSTRACT_REG_OFFSET(clock);
    uint32_t bit_shift = CLK_GATE_ABSTRACT_BITS_SHIFT(clock);

    // 0x220 is the clock setup offset, and is output-only
    writel(1 << bit_shift, SYSCON_BASE + 0x220 + (reg_offset * 4));
}

static void clock_attach(uint32_t clock)
{
    uint16_t item;
    uint16_t mux;
    uint8_t sel;

    for (int i = 0; i < 2; ++i) {
        item = GET_ID_ITEM(clock);
        mux = GET_ID_ITEM_MUX(item);
        sel = GET_ID_ITEM_SEL(item);

        if (clock == 0)
            break;

        if (item != 0) {
            if (mux == CM_SCGRCCRSCSCLKSEL) {
                uint32_t rccr = (readl(SCG0_BASE + SCG_RCCR_REG) & ~(SCG_RCCR_SCS_MASK)) | SCG_RCCR_SCS(sel);
                writel(rccr, SCG0_BASE + SCG_RCCR_REG);
                /* Make sure the settings apply */
                while ((readl(SCG0_BASE + SCG_CSR_REG) & SCG_CSR_SCS_MASK) != SCG_CSR_SCS(sel)) {}
            } else {
                uint32_t reg_address = SYSCON_BASE + 0x260 + (mux * 4);
                writel(sel, reg_address);
            }
        }

        clock = GET_ID_NEXT_ITEM(clock);
    }
}

static void clock_configure_pll0(uint32_t ctrl, uint32_t n_div, uint32_t m_div, uint32_t p_div)
{
    /* Enable the LDO */
    uint32_t ldocsr = readl(SCG0_BASE + SCG_LDOCSR_REG);
    ldocsr |= 0x1;
    writel(ldocsr, SCG0_BASE + SCG_LDOCSR_REG);

    /* Power off PLL0 before modifying configurations */
    uint32_t csr = readl(SCG0_BASE + SCG_APLLCSR_REG);
    csr &= ~(SCG_APLLCSR_APLLPWREN_MASK | SCG_APLLCSR_APLLCLKEN_MASK);
    writel(csr, SCG0_BASE + SCG_APLLCSR_REG);

    writel(ctrl, SCG0_BASE + SCG_APLLCTRL_REG);

    writel(n_div, SCG0_BASE + SCG_APLLNDIV_REG);
    writel(n_div | (1U << SCG_APLLNDIV_NREQ_SHIFT), SCG0_BASE + SCG_APLLNDIV_REG); // Latch

    writel(m_div, SCG0_BASE + SCG_APLLMDIV_REG);
    writel((m_div | (1 << SCG_APLLMDIV_MREQ_SHIFT)), SCG0_BASE + SCG_APLLMDIV_REG);

    writel(p_div, SCG0_BASE + SCG_APLLPDIV_REG);
    writel((p_div | (1 << SCG_APLLPDIV_PREQ_SHIFT)), SCG0_BASE + SCG_APLLPDIV_REG);

    /* Unlock the APLL LOCK configuration register */
    writel(0x5a5a0001, SCG0_BASE + SCG_TRIM_LOCK_REG);

    /* TODO: Fix this assumption that we're using 48MHz clock (do we need to?) */
    uint32_t clk_rate = (48 * 1000 * 1000) / n_div;
    writel(clk_rate / 2000 + 300, SCG0_BASE + SCG_APLLLOCK_CFG_REG);

    /* Power on PLL */
    csr = readl(SCG0_BASE + SCG_APLLCSR_REG);
    csr |= (SCG_APLLCSR_APLLCLKEN_MASK | SCG_APLLCSR_APLLPWREN_MASK);
    writel(csr, SCG0_BASE + SCG_APLLCSR_REG);

    while ((readl(SCG0_BASE + SCG_APLLCSR_REG) & 0x1000000) == 0)
    {
    }
}

static void clock_set_pll0_monitor_mode(uint32_t mode)
{
    uint32_t csr = readl(SCG0_BASE + SCG_APLLCSR_REG);
    csr &= ~(0x10000 | 0x20000);
    csr |= mode;
    writel(csr, SCG0_BASE + SCG_APLLCSR_REG);
}

static void clock_set_frohf_rate(uint32_t freq)
{
    /* Select 48MHz or 144MHz clock for FIRC */
    writel(freq == 48000000 ? 0 : 1, SCG0_BASE + SCG_FIRCCFG_REG);

    /* Unlock FIRCCSR */
    uint32_t firccsr = readl(SCG0_BASE + SCG_FIRCCSR_REG);
    firccsr &= ~SCG_FIRCCSR_LK_MASK;
    writel(firccsr, SCG0_BASE + SCG_FIRCCSR_REG);

    /* Enable peripheral clocks */
    firccsr = readl(SCG0_BASE + SCG_FIRCCSR_REG);
    firccsr |= SCG_FIRCCSR_FIRC_SCLK_PERIPH_EN_MASK | SCG_FIRCCSR_FIRC_FCLK_PERIPH_EN_MASK;
    writel(firccsr, SCG0_BASE + SCG_FIRCCSR_REG);

    /* Enable FIRC */
    firccsr = readl(SCG0_BASE + SCG_FIRCCSR_REG);
    firccsr |= 0x1;
    writel(firccsr, SCG0_BASE + SCG_FIRCCSR_REG);

    /* Wait until FIRC is stable */
    while ((readl(SCG0_BASE + SCG_FIRCCSR_REG) & 0x1000000) == 0)
    {
    }
}

static void clock_set_div(uint32_t clock, uint32_t div)
{
    /* Halt first */
    writel(3 << 29, SYSCON_BASE + SYSCON_SYSTICKCLKDIV_CPU0 + (clock * 4));
    /* Set divider */
    writel(div - 1, SYSCON_BASE + SYSCON_SYSTICKCLKDIV_CPU0 + (clock * 4));
}

static void reset_peripheral(uint32_t peripheral)
{
    const uint32_t regIndex = (peripheral & 0xFFFF0000) >> 16;
    const uint32_t bitPos   = (peripheral & 0xFFFF);
    const uint32_t bitMask  = 1 << bitPos;

    writel(bitMask, SYSCON_BASE + SYSCON_PRESETCTRLCLR + (regIndex * 4));
}

#define UART_CLOCK_RATE 12000000
#define UART_BAUD_RATE 115200

typedef enum
{
    LP_FLEXCOMM_PERIPH_NONE,               /*!< No peripheral */
    LP_FLEXCOMM_PERIPH_LPUART,             /*!< LPUART peripheral */
    LP_FLEXCOMM_PERIPH_LPSPI,              /*!< LPSPI Peripheral */
    LP_FLEXCOMM_PERIPH_LPI2C,              /*!< LPI2C Peripheral */
    LP_FLEXCOMM_PERIPH_LPI2CAndLPUART = 7, /*!< LPI2C and LPUART Peripheral */
} LP_FLEXCOMM_PERIPH_T;

#define FLEXCOMM0_BASE 0x40092000
#define FLEXCOMM1_BASE 0x40093000
#define FLEXCOMM2_BASE 0x40094000
#define FLEXCOMM3_BASE 0x40095000
#define FLEXCOMM4_BASE 0x400B4000

#define FLEXCOMM_PSELID_REG  0xFF8

static const enum _clock_gates flexcomm_clock_gates[] = {
    CLOCK_FLEXCOMM0,
    CLOCK_FLEXCOMM1,
    CLOCK_FLEXCOMM2,
    CLOCK_FLEXCOMM3,
    CLOCK_FLEXCOMM4,
};

static const uint32_t flexcomm_base_addresses[] = {
    FLEXCOMM0_BASE,
    FLEXCOMM1_BASE,
    FLEXCOMM2_BASE,
    FLEXCOMM3_BASE,
    FLEXCOMM4_BASE,
};

static void flexcomm_init(uint32_t instance, LP_FLEXCOMM_PERIPH_T periph, int lock)
{
    clock_enable(flexcomm_clock_gates[instance]);
    reset_peripheral((1U << 16) | (instance + 10)); // AHB1, FLEXCOMM instance

    writel(periph | (lock ? 0x8 : 0), flexcomm_base_addresses[instance] + FLEXCOMM_PSELID_REG);
}

#define LPUART_BAUD_OSR_MASK                     (0x1F000000U)
#define LPUART_BAUD_OSR_SHIFT                    (24U)
#define LPUART_BAUD_OSR(x)                       (((uint32_t)(((uint32_t)(x)) << LPUART_BAUD_OSR_SHIFT)) & LPUART_BAUD_OSR_MASK)
#define LPUART_BAUD_SBR_MASK                     (0x1FFFU)
#define LPUART_BAUD_SBR_SHIFT                    (0U)
/*! SBR - Baud Rate Modulo Divisor */
#define LPUART_BAUD_SBR(x)                       (((uint32_t)(((uint32_t)(x)) << LPUART_BAUD_SBR_SHIFT)) & LPUART_BAUD_SBR_MASK)

#define LPUART_STAT_RXEDGIF_MASK                 (0x40000000U)
#define LPUART_STAT_IDLE_MASK                    (0x100000U)
#define LPUART_STAT_OR_MASK                      (0x80000U)
#define LPUART_STAT_NF_MASK                      (0x40000U)
#define LPUART_STAT_FE_MASK                      (0x20000U)
#define LPUART_STAT_PF_MASK                      (0x10000U)
#define LPUART_STAT_LBKDIF_MASK                  (0x80000000U)
#define LPUART_STAT_MA1F_MASK                    (0x8000U)
#define LPUART_STAT_MA2F_MASK                    (0x4000U)

static void uart_init(void)
{
    uint32_t osrTemp;
    uint32_t sbrTemp;
    uint32_t calculatedBaud;
    uint32_t tempDiff;
    uint32_t baudDiff = UART_BAUD_RATE;
    uint32_t osr = 0;
    uint16_t sbr = 0;
    uint32_t temp;

    for (osrTemp = 4; osrTemp <= 32; osrTemp++) {
        /* Calculate the temporary sbr value */
        sbrTemp = ((((uint64_t)UART_CLOCK_RATE * 2U) / ((uint64_t)UART_BAUD_RATE * (uint64_t)osrTemp)) + 1U) / 2U;

        /* Set sbrTemp to 1 if the srcClock_Hz can not satisfy the desired baud rate */
        if (sbrTemp == 0U)
        {
            sbrTemp = 1U;
        }
        else if (sbrTemp > 0x1FFF)
        {
            sbrTemp = 0x1FFF;
        }

        /* Calculate the baud rate based on the temporary OSR and SBR values */
        calculatedBaud = (UART_CLOCK_RATE / ((uint32_t)osrTemp * (uint32_t)sbrTemp));
        tempDiff       = calculatedBaud > UART_BAUD_RATE ? (calculatedBaud - UART_BAUD_RATE) :
                                                                 (UART_BAUD_RATE - calculatedBaud);

        if (tempDiff <= baudDiff)
        {
            baudDiff = tempDiff;
            osr      = osrTemp; /* update and store the best OSR value calculated */
            sbr      = (uint16_t)sbrTemp; /* update store the best SBR value calculated */
        }
    }

    /* Setup FLEXCOMM as UART */
    flexcomm_init(4, LP_FLEXCOMM_PERIPH_LPUART, 0);

    /* Global reset */
    uint32_t global_reg = readl(LPUART4_BASE + 0x08);
    global_reg |= 0x2;
    writel(global_reg, LPUART4_BASE + 0x08);
    global_reg &= ~0x2;
    writel(global_reg, LPUART4_BASE + 0x08);

    /* 0x10 is the baud rate register */
    temp = readl(LPUART4_BASE + 0x10);
    if ((osr > 3) && (osr < 8)) {
        /* Enable BOTHEDGE sampling */
        temp |= 0x20000;
    }

    /* Write the OSR value to baud register */
    temp = (temp & ~LPUART_BAUD_OSR_MASK) | LPUART_BAUD_OSR(osr - 1);
    /* Write the SBR value to baud register */
    temp = (temp & ~LPUART_BAUD_SBR_MASK) | LPUART_BAUD_SBR(sbr);
    writel(temp, LPUART4_BASE + 0x10);

    /* Set the bit-count and parity mode */
    temp = readl(LPUART4_BASE + 0x10);
    temp &= ~(0x20000000);
    writel(temp, LPUART4_BASE + 0x10);

    /* 0x18 is the CONTROL register */
    temp = readl(LPUART4_BASE + 0x18);
    temp &= ~(0x1 | 0x2 | 0x4 | 0x10 | 0x700);
    writel(temp, LPUART4_BASE + 0x18);

    temp = readl(LPUART4_BASE + 0x10);
    temp &= ~(0x2000);
    temp |= ((0) << 13) & 0x2000; // Set stop bit to 1
    writel(temp, LPUART4_BASE + 0x10);

    /* Watermark */
    temp = readl(LPUART4_BASE + 0x2C);
    temp |= (1 << 16) | 0; // RX watermark: 1, TX watermark: 0
    writel(temp, LPUART4_BASE + 0x2C);

    /* FIFO */
    temp = readl(LPUART4_BASE + 0x28);
    temp |= (0x8 | 0x80); // Enable TX and RX FIFO
    temp |= (0x4000 | 0x8000); // Flush all FIFOs
    writel(temp, LPUART4_BASE + 0x28);

    temp = (LPUART_STAT_IDLE_MASK | LPUART_STAT_OR_MASK | LPUART_STAT_NF_MASK |
            LPUART_STAT_FE_MASK | LPUART_STAT_PF_MASK | LPUART_STAT_RXEDGIF_MASK);
    temp &= ~0x20000000U; // Disable MSB mode

    /* Enable line break detect mode */
    temp |= LPUART_STAT_LBKDIF_MASK;

    /* Enable address matching */
    temp |= (LPUART_STAT_MA1F_MASK | LPUART_STAT_MA2F_MASK);

    temp |= readl(LPUART4_BASE + 0x14);
    writel(temp, LPUART4_BASE + 0x14);

    temp = readl(LPUART4_BASE + 0x18);
    temp |= (0x40000 | 0x80000); // Enable TX and RX
    writel(temp, LPUART4_BASE + 0x18);
}

static void setup_boot_clocks(void)
{
    // Setup clocks first and foremost
    clock_enable(CLOCK_SCG);
    clock_attach(FRO12M_TO_MAIN);

    /* TODO: Setup Flash cycles*/
    clock_set_frohf_rate(48000000);

    /* Configure PLL0 with the 48MHz clock */
    clock_configure_pll0(SCG_APLLCTRL_SOURCE(1) | SCG_APLLCTRL_SELI(27) | SCG_APLLCTRL_SELP(13),
                        8, 50, 1);
    clock_set_pll0_monitor_mode(0); // Disable monitor mode

    clock_attach(PLL0_TO_MAIN);

    clock_set_div(AHB_CLK_DIV, 1);
}

int mcxn947_early_init(void)
{
    clock_enable(CLOCK_PORT1);
    port_config_t rx_config = {
        .pull_select = 3, // pull-up
        .pull_value = 0, // low-pull
        .slew_rate = 0, // fast
        .passive_filter_enable = 0, // disable filter
        .open_drain_enable = 0, // disable open drain
        .drive_strength = 0, // low
        .mux = 2, // LPUART4 TX/RX
        .input_buffer = 1, // enable input buffer
        .invert_input = 0, // non-inverted
        .lock_register = 0, // do not lock
    };
    port_config_t tx_config = {
        .pull_select = 0, // no pull
        .pull_value = 0, // low-pull
        .slew_rate = 0, // fast
        .passive_filter_enable = 0, // disable filter
        .open_drain_enable = 0, // disable open drain
        .drive_strength = 0, // low
        .mux = 2, // LPUART4 TX/RX
        .input_buffer = 1, // enable input buffer
        .invert_input = 0, // non-inverted
        .lock_register = 0, // do not lock
    };

    writel(*(uint16_t*)&rx_config, 0x40117000 + 0x80 + (8 * 4)); // P1_8, LPUART4 RX
    writel(*(uint16_t*)&tx_config, 0x40117000 + 0x80 + (9 * 4)); // P1_9, LPUART4 TX

    setup_boot_clocks();

    /* Setup UART on FLEXCOMM 4 (P1_8 as RX, P1_9 as TX) */
    clock_attach(FRO12M_TO_FLEXCOMM4);
    uart_init();

    return 0;
}

/* Transmit data empty flag */
#define LPUART_STAT_TDRE_MASK                    (0x800000U)
#define LPUART_STAT_TC_MASK                      (0x400000U)

void uart_putc(char ch)
{
	/* wait until TX is ready */
    while ((readl(LPUART4_BASE + 0x14) & LPUART_STAT_TDRE_MASK) == 0)
    {
    }

    writel(ch, LPUART4_BASE + 0x1C);
}

void uart_puts(const char *s)
{
	while (*s != '\0') {
		uart_putc(*s);
		s++;
	}

    /* Ensure the transmit buffer is empty */
    while ((readl(LPUART4_BASE + 0x14) & LPUART_STAT_TC_MASK) == 0)
    {
    }
}

int mcxn947_late_init(void)
{
    return 0;
}

struct board_data board_ops = {
    .name = "mcxn947-board",
    .ops = {
        .early_init = mcxn947_early_init,
        .late_init = mcxn947_late_init,
        .drivers_init = NULL,
    },
};