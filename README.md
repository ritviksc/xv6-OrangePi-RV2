# xv6 for the OrangePi RV2 

xv6 for the OrangePi RV2 (core kernel is fully ported)
All of the required specifications are located in rv2specs
and derived from the linux-orangepi repo - branch orange-pi-6.6-ky.

Next release target features to make xv6 self-hosting:
* Provide small C compiler (TinyCC)
* Mini editor to write text/code 
* Physical secondary storage to enable swapping and measure effects of different swapping algorithms

**NOTE**  
This project focuses on porting xv6-riscv to the Orange Pi RV2 and extending the 
kernel with virtual memory features (my extension to the port).
Additional hardware support, such as networking, graphical output, USB, and other peripherals,
is outside the scope of this project. 
These features could be implemented by future contributors who wish to extend the platform.  
 
## Background
xv6 is a re-implementation of Dennis Ritchie's and Ken Thompson's Unix
Version 6 (v6).  xv6 loosely follows the structure and style of v6,
but is implemented for a modern RISC-V multiprocessor using ANSI C.

### ACKNOWLEDGMENTS

xv6 is inspired by John Lions's Commentary on UNIX 6th Edition (Peer
to Peer Communications; ISBN: 1-57398-013-7; 1st edition (June 14,
2000)).  See also https://pdos.csail.mit.edu/6.1810/, which provides
pointers to on-line resources for v6.

The following people have made contributions: Russ Cox (context switching,
locking), Cliff Frey (MP), Xiao Yu (MP), Nickolai Zeldovich, and Austin
Clements.

We are also grateful for the bug reports and patches contributed by
Abhinavpatel00, Takahiro Aoyagi, Marcelo Arroyo, Hirbod Behnam, Silas
Boyd-Wickizer, Anton Burtsev, carlclone, Ian Chen, clivezeng, Dan
Cross, Cody Cutler, Mike CAT, Tej Chajed, Asami Doi,Wenyang Duan,
echtwerner, eyalz800, Nelson Elhage, Saar Ettinger, Alice Ferrazzi,
Nathaniel Filardo, flespark, Peter Froehlich, Yakir Goaron, Shivam
Handa, Matt Harvey, Bryan Henry, jaichenhengjie, Jim Huang, Matúš
Jókay, John Jolly, Alexander Kapshuk, Anders Kaseorg, kehao95,
Wolfgang Keller, Jungwoo Kim, Jonathan Kimmitt, Eddie Kohler, Vadim
Kolontsov, Austin Liew, Bruce Lowekamp, l0stman, Pavan Maddamsetti,
Imbar Marinescu, Yandong Mao, Matan Shabtay, Hitoshi Mitake, Carmi
Merimovich, mes900903, Mark Morrissey, mtasm, Joel Nider, Hayato Ohhashi,
OptimisticSide, papparapa, phosphagos, Harry Porter, Greg Price, Zheng
qhuo, Quancheng, RayAndrew, Jude Rich, segfault, Ayan Shafqat, Eldar
Sehayek, Yongming Shen, Fumiya Shigemitsu, snoire, Taojie, Cam Tenny,
tyfkda, Warren Toomey, Stephen Tu, Alissa Tung, Rafael Ubal, unicornx,
Amane Uehara, Pablo Ventura, Luc Videau, Xi Wang, WaheedHafez, Keiichi
Watanabe, Lucas Wolf, Nicolas Wolovick, wxdao, Grant Wu, x653, Andy
Zhang, Jindong Zhang, Icenowy Zheng, ZhUyU1997, and Zou Chang Wei.

### ERROR REPORTS

**For core kernel related issues:**  
Please send errors and suggestions to Frans Kaashoek and Robert Morris
(kaashoek,rtm@mit.edu).  The main purpose of xv6 is as a teaching
operating system for MIT's 6.1810, so we are more interested in
simplifications and clarifications than new features.  

For **issues regarding the port itself**, please let me know, as every report helps :)  

### BUILDING AND RUNNING XV6
The kernel assumes OpenSBI runs in the background to possibly perform M-mode instructions since itself runs in S-mode.
A bootloader (Uboot) is required to load the kernel at the specified address.
The Makefile emits a flat binary and uboot binary which can be used to load in the kernel using Uboot.  

You can compile the source code on Ubuntu, and store it in /boot. To run xv6 instead of Ubuntu, simply enter interactive Uboot shell
and load the kernel in one of two ways: 

#### Flat binary (build/kernel.bin)  
```
ext4load mmc 0:1 LOAD_ADDDR /boot/kernel.bin
go LOAD_ADDR
```
#### Uboot Image (build/uImage-xv6)  
```
# Move the uImage to /boot first
fatload mmc 0:1 LOAD_ADDR uImage-xv6
bootm LOAD_ADDR
```
