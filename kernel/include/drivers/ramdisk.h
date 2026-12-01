#ifndef RAMDISK_H
#define RAMDISK_H

#include <fs/buf.h>

extern char rdisk_start[];
extern char rdisk_end[];

void ramdiskinit(void);
void ramdiskrw(struct buf *b, int write);

#endif
