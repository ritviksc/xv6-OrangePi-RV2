/**
 * Physical memory allocator, for user processes,
 * kernel stacks, page tables,
 * and pipe buffers. Allocates whole PGSIZE (4096-byte) pages.
 */

#include <string.h>
#include <xv6/types.h>
#include <xv6/param.h>
#include <arch/riscv/rv2/memlayout.h>
#include <locks/spinlock.h>
#include <mm/mm.h>
#include <mm/kalloc.h>
#include <drivers/tty/printk.h>

/**
 * Global physical frame allocator (GPFA).
 * Simple memory data structure shared by all harts.
 * Lock is used to prevent corruption of list if
 * two or more harts want to access the allocator.
 */
static struct {
  struct spinlock lock;
  struct page_node *freelist; // HEAD of linked list
} kmem;

/**
 * Build free list with page aligned blocks
 * of free physical memory to hand out.
 */
void
kinit(void)
{
  initlock(&kmem.lock, "kmem");
  freerange(end, (void *)PHYSTOP);
}

/**
 * Free up PGSIZE frames that lie between pa_start
 * and pa_end. Skips any trailing partial frame if 
 * pa_end is unaligned. 
 * pa_start MUST be PGSIZE aligned, while pa_end doesn't
 * need to be.
 */
void
freerange(void *pa_start, void *pa_end)
{
  uint64 start = (uint64)pa_start;
  if (!PGALIGNED(start)) // pa_start must be algined
    start = (uint64)PGROUNDUP(start);
  
  char *s = (char*)start;
  char *e = (char*)pa_end;
  while (s <= e && (uint64)e - (uint64)s >= PGSIZE) { // prevent overflow
    kfree(s);
    s += PGSIZE;
  }
}

/**
 * Free the page of physical memory pointed at by pa,
 * which normally should have been returned by a
 * call to kalloc().
 * The exception is when initializing the allocator - see kinit() above.
 */
void
kfree(void *pa)
{
  struct page_node *r;

  if (!PGALIGNED((uint64)(pa) || (char *)pa < end || (uint64)pa >= PHYSTOP))
    panic("kfree");

  // Fill with junk to catch dangling refs.
  memset(pa, 1, PGSIZE);

  r = (struct page_node *)pa;

  acquire(&kmem.lock);
  r->next = kmem.freelist;
  kmem.freelist = r;
  release(&kmem.lock);
}

/** 
 * Allocate one 4096-byte page of physical memory.
 * Returns a pointer that the kernel can use.
 * Returns NULL if the memory cannot be allocated.
 */
void *
kalloc(void)
{
  struct page_node *r;

  acquire(&kmem.lock);
  r = kmem.freelist;
  if (r)
    kmem.freelist = r->next;
  release(&kmem.lock);

  if (r)
    memset((char *)r, 5, PGSIZE); // fill with junk
  return (void *)r;
}
