#ifndef ESP32P4_I2C_H
#define ESP32P4_I2C_H

#include <stdint.h>

/*
 * ESP32-P4 (rev 3.x): two I2C controllers in the HP domain (I2C0 = instance 1, I2C1 = instance 2), master only here. The registers
 * of the controller are those of the ESP32-S3, but for its clock, whose divider is in HP_SYS_CLKRST. The signals go to the pads
 * through the GPIO matrix (dmi2c_port_set_pins).
 */
#define ESP32P4_I2C_COUNT               2U
#define ESP32P4_I2C_BASE(i)             ((i) == 0U ? 0x500C4000UL : 0x500C5000UL)
#define ESP32P4_I2C_FIFO_LEN            32U
#define ESP32P4_I2C_SOURCE_CLOCK_HZ     40000000UL      /* XTAL */

/* Registers (offsets) */
#define I2C_SCL_LOW_PERIOD_REG          0x00U
#define I2C_CTR_REG                     0x04U
#define I2C_SR_REG                      0x08U
#define I2C_TO_REG                      0x0CU
#define I2C_FIFO_CONF_REG               0x18U
#define I2C_DATA_REG                    0x1CU
#define I2C_INT_RAW_REG                 0x20U
#define I2C_INT_CLR_REG                 0x24U
#define I2C_INT_ENA_REG                 0x28U
#define I2C_INT_ST_REG                  0x2CU
#define I2C_SDA_HOLD_REG                0x30U
#define I2C_SDA_SAMPLE_REG              0x34U
#define I2C_SCL_HIGH_PERIOD_REG         0x38U
#define I2C_SCL_START_HOLD_REG          0x40U
#define I2C_SCL_RSTART_SETUP_REG        0x44U
#define I2C_SCL_STOP_HOLD_REG           0x48U
#define I2C_SCL_STOP_SETUP_REG          0x4CU
#define I2C_FILTER_CFG_REG              0x50U
#define I2C_COMD_REG(n)                 (0x58U + 4U * (n))
#define I2C_COMMANDS                    8U

/* CTR */
#define I2C_CTR_SDA_FORCE_OUT           (1UL << 0)
#define I2C_CTR_SCL_FORCE_OUT           (1UL << 1)
#define I2C_CTR_MS_MODE                 (1UL << 4)
#define I2C_CTR_TRANS_START             (1UL << 5)
#define I2C_CTR_CLK_EN                  (1UL << 8)
#define I2C_CTR_FSM_RST                 (1UL << 10)
#define I2C_CTR_CONF_UPGATE             (1UL << 11)
/* SR */
#define I2C_SR_BUS_BUSY                 (1UL << 4)
/* FIFO_CONF */
#define I2C_FIFO_RX_RST                 (1UL << 12)
#define I2C_FIFO_TX_RST                 (1UL << 13)
/* TO */
#define I2C_TO_VALUE_M                  0x1FUL
#define I2C_TO_EN                       (1UL << 5)
/* SCL_HIGH_PERIOD: high in [8:0], wait-high in [15:9] */
#define I2C_SCL_WAIT_HIGH_S             9U
/* FILTER_CFG: SCL threshold [3:0], SDA threshold [7:4], enables */
#define I2C_FILTER_SCL_EN               (1UL << 8)
#define I2C_FILTER_SDA_EN               (1UL << 9)
/* Interrupts */
#define I2C_INT_RXFIFO_OVF              (1UL << 2)
#define I2C_INT_END_DETECT              (1UL << 3)
#define I2C_INT_ARBITRATION_LOST        (1UL << 5)
#define I2C_INT_MST_TXFIFO_UDF          (1UL << 6)
#define I2C_INT_TRANS_COMPLETE          (1UL << 7)
#define I2C_INT_TIME_OUT                (1UL << 8)
#define I2C_INT_NACK                    (1UL << 10)
#define I2C_INT_SCL_ST_TO               (1UL << 13)
#define I2C_INT_SCL_MAIN_ST_TO          (1UL << 14)
#define I2C_INT_ALL                     0x3FFFFUL

/* Commands: byte count [7:0], ack check enable [8], ack value expected [9], ack value to send [10], opcode [13:11] */
#define I2C_OP_WRITE                    1UL
#define I2C_OP_STOP                     2UL
#define I2C_OP_READ                     3UL
#define I2C_OP_END                      4UL
#define I2C_OP_RSTART                   6UL
#define I2C_CMD(op, bytes, ack_en, ack_exp, ack_val) \
    ((uint32_t)(bytes) | ((uint32_t)(ack_en) << 8) | ((uint32_t)(ack_exp) << 9) | ((uint32_t)(ack_val) << 10) | ((op) << 11))

/* System (HP_SYS_CLKRST): the clock of the registers, the clock of the controller (source, enable, divider - 1) and its reset */
#define ESP32P4_CLKRST_BASE             0x500E6000UL
#define ESP32P4_SOC_CLK_CTRL2_REG       (ESP32P4_CLKRST_BASE + 0x1CUL)
#define ESP32P4_I2C_APB_CLK_BIT(i)      (1UL << (12U + (i)))
#define ESP32P4_PERI_CLK_CTRL10_REG     (ESP32P4_CLKRST_BASE + 0x40UL)
#define ESP32P4_PERI_CLK_CTRL11_REG     (ESP32P4_CLKRST_BASE + 0x44UL)
#define ESP32P4_I2C_CLK_SRC_BIT(i)      (1UL << ((i) == 0U ? 0U : 26U))     /* 0: the XTAL */
#define ESP32P4_I2C_CLK_EN_BIT(i)       (1UL << ((i) == 0U ? 1U : 27U))
#define ESP32P4_HP_RST_EN1_REG          (ESP32P4_CLKRST_BASE + 0xC4UL)
#define ESP32P4_I2C_RST_BIT(i)          (1UL << ((i) == 0U ? 22U : 21U))

/* GPIO matrix and IO MUX */
#define ESP32P4_GPIO_BASE               0x500E0000UL
#define ESP32P4_GPIO_COUNT              55
#define ESP32P4_GPIO_PIN_REG(pad)       (ESP32P4_GPIO_BASE + 0x74UL + 4UL * (pad))
#define ESP32P4_GPIO_PIN_PAD_DRIVER     (1UL << 2)      /* open-drain */
#define ESP32P4_GPIO_FUNC_IN_SEL_REG(s) (ESP32P4_GPIO_BASE + 0x158UL + 4UL * (s))
#define ESP32P4_GPIO_IN_SEL_ROUTED      (1UL << 7)
#define ESP32P4_GPIO_FUNC_OUT_SEL_REG(p) (ESP32P4_GPIO_BASE + 0x558UL + 4UL * (p))
#define ESP32P4_GPIO_OUT_SEL_GPIO       256UL
#define ESP32P4_IO_MUX_REG(pad)         (0x500E1004UL + 4UL * (pad))
#define ESP32P4_IO_MUX_PU               (1UL << 8)
#define ESP32P4_IO_MUX_IE               (1UL << 9)
#define ESP32P4_IO_MUX_MCU_SEL_S        12U
#define ESP32P4_IO_MUX_MCU_SEL_M        (7UL << ESP32P4_IO_MUX_MCU_SEL_S)
#define ESP32P4_IO_MUX_FUNC_GPIO        1UL
/* Signals of the GPIO matrix: the same index for the input and the output */
#define ESP32P4_I2C_SIG_SCL(i)          ((i) == 0U ? 68UL : 70UL)
#define ESP32P4_I2C_SIG_SDA(i)          ((i) == 0U ? 69UL : 71UL)

/*
 * The interrupt of a controller is a source of the interrupt matrix (I2C0 = 44, I2C1 = 45) that goes to a line of the CLIC: 9 and
 * 10, which nothing else of the firmware takes (the tick has 1, the UARTs 3..7, the GDMA 8). The handlers are DMOD_IRQ_HANDLER(line).
 */
#define ESP32P4_I2C_LINE(i)             ((i) == 0U ? 9U : 10U)
#define ESP32P4_INTMTX_I2C_MAP_REG(i)   (0x500D6000UL + 4UL * ((i) == 0U ? 44UL : 45UL))
#define ESP32P4_CLIC_EXT_OFFSET         16U             /* the line n is the id 16 + n */
#define ESP32P4_CLIC_INT_CTRL_REG(id)   (0x20801000UL + 4UL * (id))
#define ESP32P4_CLIC_INT_IE             (1UL << 8)

#endif /* ESP32P4_I2C_H */
