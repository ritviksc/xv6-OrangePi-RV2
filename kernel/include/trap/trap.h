#ifndef TRAP_H
#define TRAP_H

#include <xv6/types.h>

/** 
 * Asynchronous Interrupt Exception Codes
 * scause[SXLEN-1] = 1
 */
#define ASYNC_IRQ			1
#define SOFTWARE_IRQ			0x8000000000000001
#define TIMER_IRQ			0x8000000000000005
#define EXT_IRQ				0x8000000000000009
#define CNTR_OVERLOW_IRQ 		0x800000000000000D

/** 
 * Synchronous Interrupt Excpetion Codes
 * scause[SXLEN-1] = 0
 */
#define SYNC_IRQ			0
#define INSTRUCT_ADDR_MISALIGNED	0
#define INSTRUCT_ACCESS_FAULT 		0x0000000000000001
#define ILLEGAL_INSTRUCT		0x0000000000000002
#define BRK_POINT			0x0000000000000003
#define LOAD_ADDR_MISALIGNED		0x0000000000000004
#define LOAD_ACCESS_FAULT		0x0000000000000005
#define STORE_ADDR_MISALIGNED		0x0000000000000006
#define STORE_ACCESS_FAULT		0x0000000000000007
#define ECALL_USER			0x0000000000000008
// #define ECALL_KERNEL			0x0000000000000009
#define INSTRUCT_PAGE_FAULT		0x000000000000000C
#define LOAD_PAGE_FAULT			0x000000000000000D
#define STORE_PAGE_FAULT		0x000000000000000F
#define SOFTWARE_CHK			0x0000000000000012
#define HARDWARE_ERR			0x0000000000000013

// trap.c
void            trapinit(void);
void            trapinithart(void);
uint64 		usertrap();
void 		prepare_return();
void		kerneltrap();
void		clockintr();
int		devintr();

#endif
