#ifndef BUF_H
#define BUF_H

#include <xv6/types.h>
#include <locks/sleeplock.h>
#include <xv6/param.h>
#include <fs/fs.h>

struct buf {
  int valid; // has data been read from disk?
  int disk;  // does disk "own" buf?
  uint dev;
  uint blockno;
  struct sleeplock lock;
  uint refcnt;
  struct buf *prev; // LRU cache list
  struct buf *next;
  uchar data[BSIZE];
};


#endif
