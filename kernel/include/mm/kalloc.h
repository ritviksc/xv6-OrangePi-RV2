#ifndef KALLOC_H
#define KALLOC_H

extern char end[]; // first address after kernel.
                   // defined by kernel.ld.

// NOTE: I changed the name of the struct from run to page_node for clarity.
struct page_node {
  struct page_node *next;
};

void	kinit();
void 	freerange(void *pa_start, void *pa_end);
void	kfree(void *pa);
void *  kalloc(void);



#endif
