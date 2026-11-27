#ifndef MM_H
#define MM_H

#define SBRK_EAGER 1
#define SBRK_LAZY  2

#define PCREAT		1
#define PCREAT_FALSE	0

#define FREE_PG		1
#define FREE_PG_FALSE	0
/**
 * disable address translations - use physical addressing
 * Per the RISC-V spec:
 * To select MODE = Bare, software must write zero to the remaining fields of satp (bits 30–0 when SXLEN=32,
 * or bits 59–0 when SXLEN=64). Attempting to select MODE=Bare with a nonzero pattern in the remaining
 * fields has an UNSPECIFIED effect on the value that the remaining fields assume and an UNSPECIFIED
 * effect on address translation and protection behavior.
 *
 * TLDR: just write 0 to entire satp reg to be safe.
 */
#define SATP_BARE	0

/* SXLEN = 32 -> 34 bit PA space (RV32) */
#define SATP_SV32 (1UL << 60)

/* SXLEN = 64 -> 56 bit PA space */
#define SATP_SV39 (8UL << 60)	// xv6 DEFAULT SCHEME
/*
#define SATP_SV48 (9UL << 60)
#define SATP_SV57 (10UL << 60)
#define SATP_SV64 (11UL << 60) // RESERVED: this is for page-based 64-bit virtual addressing.
*/

#define MAKE_SATP_SCHEME(scheme, pagetable) \
	(((uint64)(scheme)) | (((uint64)(pagetable)) >> PGSHIFT))

#define MAKE_SATP_1(pagetable) MAKE_SATP_SCHEME(SATP_SV39, (pagetable))
#define MAKE_SATP_2(scheme, pagetable) MAKE_SATP_SCHEME((scheme), (pagetable))
#define _GET_MAKE_SATP_MACRO(_1, _2, NAME, ...) NAME
#define MAKE_SATP(...) _GET_MAKE_SATP_MACRO(__VA_ARGS__, MAKE_SATP_2, MAKE_SATP_1)(__VA_ARGS__)

/* Per the RISC-V specification, cannot be changed */
#define PGSIZE  4096
#define PGSHIFT 12   

#define ALIGNED_BY_PWR2(a, factor) \
	((((uint64)(a)) & (((uint64)(factor)) - 1)) == 0) // trick to quickly check if a is aligned by a factor (MUST BE POWER OF 2)
#define PGALIGNED(a) 		     ALIGNED_BY_PWR2((a), PGSIZE)
#define PGROUNDUP(sz)  		     (((uint64)(sz) + PGSIZE - 1) & ~((uint64)PGSIZE - 1))
#define PGROUNDDOWN(a) 		     (((uint64)(a)) & ~((uint64)PGSIZE - 1))

/* Protection Bits */
#define PTE_V (1UL << 0) // valid page
#define PTE_R (1UL << 1) // page can be read
#define PTE_W (1UL << 2) // page can be written to
#define PTE_X (1UL << 3) // page can be executed
#define PTE_U (1UL << 4) // user can access this page
#define PTE_G (1UL << 5) // global mapping
#define PTE_A (1UL << 6) // set if the page has been read, written, or fetched.
#define PTE_D (1UL << 7) // set if was page was written to

/* 
 * Svpbmt: Page-Based Memory Types (bits 62:61 of leaf PTE in Sv39)
 * 00: PMA - Default Physical Memory Attributes
 * 01: NC  - Non-cacheable, idempotent
 * 10: IO  - Non-cacheable, non-idempotent (MMIO)
 */
#define PTE_PBMT_PMA     (0ULL << 61)
#define PTE_PBMT_NC      (1ULL << 61)
#define PTE_PBMT_IO      (2ULL << 61)
#define PTE_PBMT_MASK    (3ULL << 61)

/* Macros to get/set/toggle PBMT on PTE */
#define SET_PBMT(pte, pbmt) ((((uint64)(pte)) & ~PTE_PBMT_MASK) | (((uint64)(pbmt)) & PTE_PBMT_MASK))
#define GET_PBMT(pte)       (((uint64)(pte)) & PTE_PBMT_MASK)

/* Toggle IO PBMT for MMIO mappings: default 0 (PMA), set to 1 to enable PTE_PBMT_IO */
#ifndef ENABLE_SVPBMT_IO
#define ENABLE_SVPBMT_IO 0
#endif

#if ENABLE_SVPBMT_IO
#define PTE_MMIO_PBMT PTE_PBMT_IO
#else
#define PTE_MMIO_PBMT 0ULL
#endif

// shift a physical address to the right place for a PTE.
#define PA2PTE(pa) ((((uint64)(pa)) >> 12) << 10)

// PPN occupies bits 53:10 (44 bits). Mask off upper bits (including PBMT) to get clean PA.
#define PTE2PA(pte) (((((uint64)(pte)) >> 10) & 0xFFFFFFFFFFFUL) << 12)

#define PTE_FLAGS(pte) (((uint64)(pte)) & (0x3FFULL | PTE_PBMT_MASK))

// sv39: extract the three 9-bit page table indices from a virtual address.
// NOTE: define macros for other schemes if required.
#define PXMASK         0x1FF // 9 bits
#define PXSHIFT(level) (PGSHIFT + (9 * (level)))
#define PX(level, va)  ((((uint64)(va)) >> PXSHIFT(level)) & PXMASK)

/** 
 * One beyond the highest possible virtual address.
 * MAXVA is actually one bit less than the max allowed by
 * Sv39,the default page scheme for xv6, to avoid having to sign-extend virtual addresses
 * that have the high bit set.
 * 2^38 -> 256GiB Virtual Address Space for each process.
 */
#define MAXVA (1UL << (9 + 9 + 9 + 12 - 1))

#endif
