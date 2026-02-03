#include <stddef.h>

#if !defined(GD32F30X_HD) && !defined(GD32F30X_XD) && !defined(GD32F30X_CL)
#error "Please select the target GD32F30x device in gd32f30x.h file"
#endif /* undefine GD32F30x tip */

__attribute__((__noreturn__)) void Default_Handler(void) {
  while (1)
    ;
}

#define __weak_default(NAME)                                                   \
  void NAME##_Handler(void) __attribute__((weak, alias("Default_Handler")))

__weak_default(NMI);
__weak_default(HardFault);
__weak_default(MemManage);
__weak_default(BusFault);
__weak_default(UsageFault);
__weak_default(SecureFault);
__weak_default(SVC);
__weak_default(DebugMon);
__weak_default(PendSV);
__weak_default(SysTick);

__weak_default(WWDGT);
__weak_default(LVD);
__weak_default(TAMPER);
__weak_default(RTC);
__weak_default(FMC);
__weak_default(RCU_CTC);
__weak_default(EXTI0);
__weak_default(EXTI1);
__weak_default(EXTI2);
__weak_default(EXTI3);
__weak_default(EXTI4);
__weak_default(DMA0_Channel0);
__weak_default(DMA0_Channel1);
__weak_default(DMA0_Channel2);
__weak_default(DMA0_Channel3);
__weak_default(DMA0_Channel4);
__weak_default(DMA0_Channel5);
__weak_default(DMA0_Channel6);
__weak_default(ADC0_1);

#if defined(GD32F30X_HD) || defined(GD32F30X_XD)
__weak_default(USBD_HP_CAN0_TX);
__weak_default(USBD_LP_CAN0_RX0);
__weak_default(CAN0_RX1);
__weak_default(CAN0_EWMC);
__weak_default(EXTI5_9);
__weak_default(TIMER0_BRK);
__weak_default(TIMER0_UP);
__weak_default(TIMER0_TRG_CMT);
__weak_default(TIMER0_Channel);
__weak_default(TIMER1);
__weak_default(TIMER2);
__weak_default(TIMER3);
__weak_default(I2C0_EV);
__weak_default(I2C0_ER);
__weak_default(I2C1_EV);
__weak_default(I2C1_ER);
__weak_default(SPI0);
__weak_default(SPI1);
__weak_default(USART0);
__weak_default(USART1);
__weak_default(USART2);
__weak_default(EXTI10_15);
__weak_default(RTC_Alarm);
__weak_default(USBD_WKUP);
__weak_default(TIMER7_BRK);
__weak_default(TIMER7_UP);
__weak_default(TIMER7_TRG_CMT);
__weak_default(TIMER7_Channel);
__weak_default(ADC2);
__weak_default(EXMC);
__weak_default(SDIO);
__weak_default(TIMER4);
__weak_default(SPI2);
__weak_default(UART3);
__weak_default(UART4);
__weak_default(TIMER5);
__weak_default(TIMER6);
__weak_default(DMA1_Channel0);
__weak_default(DMA1_Channel1);
__weak_default(DMA1_Channel2);
__weak_default(DMA1_Channel3_Channel4);
#else // defined(GD32F30x_CL)
__weak_default(CAN0_TX);
__weak_default(CAN0_RX0);
__weak_default(CAN0_RX1);
__weak_default(CAN0_EWMC);
__weak_default(EXTI5_9);
__weak_default(TIMER0_BRK_TIMER8);
__weak_default(TIMER0_UP_TIMER9);
__weak_default(TIMER0_TRG_CMT_TIMER10);
__weak_default(TIMER0_Channel);
__weak_default(TIMER1);
__weak_default(TIMER2);
__weak_default(TIMER3);
__weak_default(I2C0_EV);
__weak_default(I2C0_ER);
__weak_default(I2C1_EV);
__weak_default(I2C1_ER);
__weak_default(SPI0);
__weak_default(SPI1);
__weak_default(USART0);
__weak_default(USART1);
__weak_default(USART2);
__weak_default(EXTI10_15);
__weak_default(RTC_Alarm);
__weak_default(USBFS_WKUP);
__weak_default(TIMER7_BRK_TIMER11);
__weak_default(TIMER7_UP_TIMER12);
__weak_default(TIMER7_TRG_CMT_TIMER13);
__weak_default(TIMER7_Channel);
__weak_default(EXMC);
__weak_default(TIMER4);
__weak_default(SPI2);
__weak_default(UART3);
__weak_default(UART4);
__weak_default(TIMER5);
__weak_default(TIMER6);
__weak_default(DMA1_Channel0);
__weak_default(DMA1_Channel1);
__weak_default(DMA1_Channel2);
__weak_default(DMA1_Channel3);
__weak_default(DMA1_Channel4);
__weak_default(ENET);
__weak_default(ENET_WKUP);
__weak_default(CAN1_TX);
__weak_default(CAN1_RX0);
__weak_default(CAN1_RX1);
__weak_default(CAN1_EWMC);
__weak_default(USBFS);
#endif

#ifndef SECTION
#define SECTION .text.init.enter
#endif
#ifndef STACK_TOP
#define STACK_TOP __stack
#endif
#ifndef ENTRY
#define ENTRY _start
#endif

typedef void (*InterruptHandler)(void);
extern char STACK_TOP[];
extern void ENTRY(void);

#define STR(v) STR_IMPL(v)
#define STR_IMPL(v) #v

__attribute__((section(STR(SECTION)), aligned(128)))
const InterruptHandler __interrupt_vector[] = {
    [0] = (InterruptHandler)STACK_TOP,
    [1] = ENTRY,
    [2] = NMI_Handler,
    [3] = HardFault_Handler,
    [4] = MemManage_Handler,
    [5] = BusFault_Handler,
    [6] = UsageFault_Handler,
    [7 ... 10] = 0,
    [11] = SVC_Handler,
    [12] = DebugMon_Handler,
    [14] = PendSV_Handler,
    [13] = 0,
    [15] = SysTick_Handler,
    // ============================================================
    [16] = WWDGT_Handler,
    [17] = LVD_Handler,
    [18] = TAMPER_Handler,
    [19] = RTC_Handler,
    [20] = FMC_Handler,
    [21] = RCU_CTC_Handler,
    [22] = EXTI0_Handler,
    [23] = EXTI1_Handler,
    [24] = EXTI2_Handler,
    [25] = EXTI3_Handler,
    [26] = EXTI4_Handler,
    [27] = DMA0_Channel0_Handler,
    [28] = DMA0_Channel1_Handler,
    [29] = DMA0_Channel2_Handler,
    [30] = DMA0_Channel3_Handler,
    [31] = DMA0_Channel4_Handler,
    [32] = DMA0_Channel5_Handler,
    [33] = DMA0_Channel6_Handler,
    [34] = ADC0_1_Handler,
#if defined(GD32F30X_HD) || defined(GD32F30X_XD)
    [35] = USBD_HP_CAN0_TX_Handler,
    [36] = USBD_LP_CAN0_RX0_Handler,
    [37] = CAN0_RX1_Handler,
    [38] = CAN0_EWMC_Handler,
    [39] = EXTI5_9_Handler,
    [40] = TIMER0_BRK_Handler,
    [41] = TIMER0_UP_Handler,
    [42] = TIMER0_TRG_CMT_Handler,
    [43] = TIMER0_Channel_Handler,
    [44] = TIMER1_Handler,
    [45] = TIMER2_Handler,
    [46] = TIMER3_Handler,
    [47] = I2C0_EV_Handler,
    [48] = I2C0_ER_Handler,
    [49] = I2C1_EV_Handler,
    [50] = I2C1_ER_Handler,
    [51] = SPI0_Handler,
    [52] = SPI1_Handler,
    [53] = USART0_Handler,
    [54] = USART1_Handler,
    [55] = USART2_Handler,
    [56] = EXTI10_15_Handler,
    [57] = RTC_Alarm_Handler,
    [58] = USBD_WKUP_Handler,
    [59] = TIMER7_BRK_Handler,
    [60] = TIMER7_UP_Handler,
    [61] = TIMER7_TRG_CMT_Handler,
    [62] = TIMER7_Channel_Handler,
    [63] = ADC2_Handler,
    [64] = EXMC_Handler,
    [65] = SDIO_Handler,
    [66] = TIMER4_Handler,
    [67] = SPI2_Handler,
    [68] = UART3_Handler,
    [69] = UART4_Handler,
    [70] = TIMER5_Handler,
    [71] = TIMER6_Handler,
    [72] = DMA1_Channel0_Handler,
    [73] = DMA1_Channel1_Handler,
    [74] = DMA1_Channel2_Handler,
    [75] = DMA1_Channel3_Channel4_Handler,
    [76 ... 83] = 0,
#else // defined(GD32F30x_CL)
    [35] = CAN0_TX_Handler,
    [36] = CAN0_RX0_Handler,
    [37] = CAN0_RX1_Handler,
    [38] = CAN0_EWMC_Handler,
    [39] = EXTI5_9_Handler,
    [40] = TIMER0_BRK_TIMER8_Handler,
    [41] = TIMER0_UP_TIMER9_Handler,
    [42] = TIMER0_TRG_CMT_TIMER10_Handler,
    [43] = TIMER0_Channel_Handler,
    [44] = TIMER1_Handler,
    [45] = TIMER2_Handler,
    [46] = TIMER3_Handler,
    [47] = I2C0_EV_Handler,
    [48] = I2C0_ER_Handler,
    [49] = I2C1_EV_Handler,
    [50] = I2C1_ER_Handler,
    [51] = SPI0_Handler,
    [52] = SPI1_Handler,
    [53] = USART0_Handler,
    [54] = USART1_Handler,
    [55] = USART2_Handler,
    [56] = EXTI10_15_Handler,
    [57] = RTC_Alarm_Handler,
    [58] = USBFS_WKUP_Handler,
    [59] = TIMER7_BRK_TIMER11_Handler,
    [60] = TIMER7_UP_TIMER12_Handler,
    [61] = TIMER7_TRG_CMT_TIMER13_Handler,
    [62] = TIMER7_Channel_Handler,
    [63] = 0,
    [64] = EXMC_Handler,
    [65] = 0,
    [66] = TIMER4_Handler,
    [67] = SPI2_Handler,
    [68] = UART3_Handler,
    [69] = UART4_Handler,
    [70] = TIMER5_Handler,
    [71] = TIMER6_Handler,
    [72] = DMA1_Channel0_Handler,
    [73] = DMA1_Channel1_Handler,
    [74] = DMA1_Channel2_Handler,
    [75] = DMA1_Channel3_Handler,
    [76] = DMA1_Channel4_Handler,
    [77] = ENET_Handler,
    [78] = ENET_WKUP_Handler,
    [79] = CAN1_TX_Handler,
    [80] = CAN1_RX0_Handler,
    [81] = CAN1_RX1_Handler,
    [82] = CAN1_EWMC_Handler,
    [83] = USBFS_Handler,
#endif
};