#ifndef RISCV_H
#define RISCV_H

#include <xv6/types.h>
#include <arch/riscv/rv2/memlayout.h>

#ifndef __ASSEMBLER__

// Supervisor Status Register, sstatus
#define SSTATUS_SPP  (1L << 8) // Previous mode, 1=Supervisor, 0=User
#define SSTATUS_SPIE (1L << 5) // Supervisor Previous Interrupt Enable
#define SSTATUS_SIE  (1L << 1) // Supervisor Interrupt Enable

static inline uint64
r_sstatus()
{
  uint64 x;
  __asm__ __volatile__ ("csrr %0, sstatus" : "=r"(x));
  return x;
}

static inline void
w_sstatus(uint64 x)
{
  __asm__ __volatile__ ("csrw sstatus, %0" : : "r"(x));
}

static inline void
s_sstatus(uint64 x)
{
  __asm__ __volatile__ ("csrs sstatus, %0" ::
                       "rK" (x) :
                       "memory");
}

static inline void
c_sstatus(uint64 x)
{
  __asm__ __volatile__ ("csrc sstatus, %0" ::
                       "rK" (x) :
                       "memory");
}

static inline uint64
rc_sstatus(uint64 x)
{
  __asm__ __volatile__ ("csrrc %0, sstatus, %1" :
                       "=r" (x) :
                       "rK" (x) :
                       "memory");
  return x;
}

// Supervisor Interrupt Pending
static inline uint64
r_sip()
{
  uint64 x;
  __asm__ __volatile__ ("csrr %0, sip" : "=r"(x));
  return x;
}

static inline void
w_sip(uint64 x)
{
  __asm__ __volatile__ ("csrw sip, %0" : : "r"(x));
}

// Supervisor Interrupt Enable
#define SIE_SEIE (1L << 9) // external
#define SIE_STIE (1L << 5) // timer

static inline uint64
r_sie()
{
  uint64 x;
  __asm__ __volatile__ ("csrr %0, sie" : "=r"(x));
  return x;
}

static inline void
w_sie(uint64 x)
{
  __asm__ __volatile__ ("csrw sie, %0" : : "r"(x));
}

static inline void irqinit() 
{
  w_sie(SIE_SEIE | SIE_STIE);
  w_sstatus(r_sstatus() | SSTATUS_SIE);
}

/**
 * supervisor exception program counter, holds the
 * instruction address to which a return from
 * exception will go.
 */
static inline void
w_sepc(uint64 x)
{
  __asm__ __volatile__ ("csrw sepc, %0" : : "r"(x));
}

static inline uint64
r_sepc()
{
  uint64 x;
  __asm__ __volatile__ ("csrr %0, sepc" : "=r"(x));
  return x;
}

// Supervisor Trap-Vector Base Address
// low two bits are mode.
static inline void
w_stvec(uint64 x)
{
  __asm__ __volatile__ ("csrw stvec, %0" : : "r"(x));
}

static inline uint64
r_stvec()
{
  uint64 x;
  __asm__ __volatile__ ("csrr %0, stvec" : "=r"(x));
  return x;
}

// Supervisor Timer Comparison Register
static inline uint64
r_stimecmp()
{
  uint64 x;
  // asm volatile("csrr %0, stimecmp" : "=r" (x) );
  __asm__ __volatile__ ("csrr %0, 0x14d" : "=r"(x));
  return x;
}

static inline void
w_stimecmp(uint64 x)
{
  // asm volatile("csrw stimecmp, %0" : : "r" (x));
  __asm__ __volatile__ ("csrw 0x14d, %0" : : "r"(x));
}

// Physical Memory Protection
static inline void
w_pmpcfg0(uint64 x)
{
  __asm__ __volatile__ ("csrw pmpcfg0, %0" : : "r"(x));
}

static inline void
w_pmpaddr0(uint64 x)
{
  __asm__ __volatile__ ("csrw pmpaddr0, %0" : : "r"(x));
}

// supervisor address translation and protection;
// holds the address of the page table.
static inline void
w_satp(uint64 x)
{
  __asm__ __volatile__ ("csrw satp, %0" : : "r"(x));
}

static inline uint64
r_satp()
{
  uint64 x;
  __asm__ __volatile__ ("csrr %0, satp" : "=r"(x));
  return x;
}

// Supervisor Trap Cause
static inline uint64
r_scause()
{
  uint64 x;
  __asm__ __volatile__ ("csrr %0, scause" : "=r"(x));
  return x;
}

// Supervisor Trap Value
static inline uint64
r_stval()
{
  uint64 x;
  __asm__ __volatile__ ("csrr %0, stval" : "=r"(x));
  return x;
}

// cycle counter
static inline uint64
r_time()
{
  uint64 x;
  __asm__ __volatile__ ("csrr %0, time" : "=r"(x));
  return x;
}

extern volatile uint64 timer;
static inline void
timerinit()
{
  timer = r_time();
  timer +=  TIMER_TICKS;
  w_stimecmp(timer);
}

// enable device interrupts
static inline void
intr_on()
{
  s_sstatus(SSTATUS_SIE);
}

// disable device interrupts
static inline void
intr_off()
{
  c_sstatus(SSTATUS_SIE);
}

// are device interrupts enabled?
static inline int
intr_get()
{
  uint64 x = r_sstatus();
  return (x & SSTATUS_SIE) != 0;
}

static inline uint64
r_sp()
{
  uint64 x;
  __asm__ __volatile__ ("mv %0, sp" : "=r"(x));
  return x;
}

// read and write tp, the thread pointer, which xv6 uses to hold
// this core's hartid (core number), the index into cpus[].
static inline uint64
r_tp()
{
  uint64 x;
  __asm__ __volatile__ ("mv %0, tp" : "=r"(x));
  return x;
}

static inline void
w_tp(uint64 x)
{
  __asm__ __volatile__ ("mv tp, %0" : : "r"(x));
}

static inline uint64
r_ra()
{
  uint64 x;
  __asm__ __volatile__ ("mv %0, ra" : "=r"(x));
  return x;
}

// flush stale entries in the TLB.
static inline void
sfence_vma()
{
  // the zero, zero means flush all TLB entries.
  __asm__ __volatile__ ("sfence.vma zero, zero");
}

#endif // __ASSEMBLER__

#endif // __RISCV_H__
