#ifndef VM_H
#define VM_H

#include <xv6/types.h>

extern char etext[]; // kernel.ld sets this to end of kernel code.
extern char trampoline[]; // trampoline.S

pagetable_t	kvmmake(void);
void		kvmmap(pagetable_t kpgtbl, uint64 va, uint64 pa, uint64 sz, uint64 perm);
void		kvminit(void);
void		kvminithart();
pte_t *		walk(pagetable_t pagetable, uint64 va, int alloc);
uint64		walkaddr(pagetable_t pagetable, uint64 va);
int		mappages(pagetable_t pagetable, uint64 va, uint64 size, uint64 pa, uint64 perm);
pagetable_t	uvmcreate();
void		uvmunmap(pagetable_t pagetable, uint64 va, uint64 npages, int do_free);
uint64		uvmalloc(pagetable_t pagetable, uint64 oldsz, uint64 newsz, uint64 xperm);
uint64		uvmdealloc(pagetable_t pagetable, uint64 oldsz, uint64 newsz);
void		freewalk(pagetable_t pagetable);
void		uvmfree(pagetable_t pagetable, uint64 sz);
int		uvmcopy(pagetable_t old, pagetable_t new, uint64 sz);
void		uvmclear(pagetable_t pagetable, uint64 va);
int		copyout(pagetable_t pagetable, uint64 dstva, char *src, uint64 len);
int		copyin(pagetable_t pagetable, char *dst, uint64 srcva, uint64 len);
int 		copyinstr(pagetable_t pagetable, char *dst, uint64 srcva, uint64 max);
uint64		vmfault(pagetable_t pagetable, uint64 va, int read);
int		ismapped(pagetable_t pagetable, uint64 va);


#endif
