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

/* SXLEN = 32 -> 34 bit PA space */
#define SATP_SV32 (1L << 60)

/* SXLEN = 64 -> 56 bit PA space */
#define SATP_SV39 (8L << 60)	// xv6 DEFAULT SCHEME
/*
#define SATP_SV48 (9L << 60)
#define SATP_SV57 (10L << 60)
#define SATP_SV64 (11L << 60) // RESERVED: this is for page-based 64-bit virtual addressing.
*/

#define MAKE_SATP(scheme, pagetable) \
	(scheme | ((uint64)pagetable >> PGSHIFT))

/* Per the RISC-V specification, cannot be changed */
#define PGSIZE  4096
#define PGSHIFT 12   

#define ALIGNED_BY_PWR2(a, factor) \
	((a) & (factor -1)) // trick to quickly check if a is aligned by a factor (MUST BE POWER OF 2)
#define PGALIGNED(a) 		     ALIGNED_BY_PWR2(a, PGSIZE)
#define PGROUNDUP(sz)  		     (((sz) + PGSIZE - 1) & ~(PGSIZE - 1))
#define PGROUNDDOWN(a) 		     (((a)) & ~(PGSIZE - 1))

/* Protection Bits */
#define PTE_V (1L << 0) // valid page
#define PTE_R (1L << 1) // page can be read
#define PTE_W (1L << 2) // page can be written to
#define PTE_X (1L << 3) // page can be executed
#define PTE_U (1L << 4) // user can access this page
#define PTE_G (1L << 5) // global mapping
#define PTE_A (1L << 6) // set if the page has been read, written, or fetched.
#define PTE_D (1L << 7) // set if was page was written to

// shift a physical address to the right place for a PTE.
#define PA2PTE(pa) ((((uint64)pa) >> 12) << 10)

#define PTE2PA(pte) (((pte) >> 10) << 12)

#define PTE_FLAGS(pte) ((pte) & 0x3FF)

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
 * 2^38 -> 25GiB Virtual Address Space for each process.
 */
#define MAXVA (1L << (9 + 9 + 9 + 12 - 1))

#endif
