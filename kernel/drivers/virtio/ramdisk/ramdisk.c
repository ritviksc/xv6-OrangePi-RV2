/**
 * Ramdisk Driver for xv6
 * Useful for testing xv6 on physical devices
 * if secondary storage system(s) are not present or
 * not yet working for the device.
 */

#include <string.h>
#include <xv6/types.h>
#include <arch/riscv/riscv.h>
#include <xv6/param.h>
#include <arch/riscv/rv2/memlayout.h>
#include <drivers/tty/printk.h>
#include <drivers/ramdisk.h>
#include <locks/spinlock.h>
#include <locks/sleeplock.h>
#include <fs/fs.h>
#include <fs/buf.h>
#include <xv6/defs.h>

/* symbols defined in kernel.ld */
extern char rdisk_start[]; // (inclusive) start of ramdisk
extern char rdisk_end[];   // (exclusive) end of ramdisk

void
ramdiskinit()
{
  // Nothing to initialize as fs.img already lies in RAM.
}

void
ramdiskrw(struct buf *b, int write)
{
  if(!holdingsleep(&b->lock))
    panic("buf not locked");
  if(b->valid && !write)
    panic("operation undefined");

  uint64 disksize = (uint64)rdisk_end - (uint64)rdisk_start;
  uint64 offset = (uint64)b->blockno * BSIZE;

  if(offset >= disksize || offset + BSIZE > disksize)
    panic("blockno out of range");

  char *addr = rdisk_start + offset;

  if(write){
    memmove(addr, b->data, BSIZE);
  } else {
    memmove(b->data, addr, BSIZE);
    b->valid = 1;
  }
}
