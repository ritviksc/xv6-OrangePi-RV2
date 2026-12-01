# Traps 

There are three possible events that can take place which will make CPU stop executing normal instructions and force atransfer of control to special code that handles the 'event'. This may be kernel trap handler code in S-mode or code in M-mode. One event could be a system call - when a user program requests the kernel to do something it needs to use in the program. 

The other two events, exception and interrupts are of focus in this document, but all of them fall under the trap definition.

Exceptions: an instruction that does something illegal (not defined per se), such as divide by zero, load from invalidaddress, etc.
Interrupts: A device signals that it needs some handling to be done, like when a key is pressed on the keyboard.

The code that was interrupted has to be in the illusion nothing happened while it was being executed, we must save registers and other state to execution can be resumed smoothly after handling the trap.

Traps can force a mode switch, in which cpu may need to operate in a more powerful mode. These type of traps are called vertical traps (juming up). But this doesn't need to be the case every time a trap is invoked, it maybe that we are already in the required mode to handle the trap so this is called a horizontal trap (side to side).


### RISC-V traps

stvec CSR(also called trap vector register)  holds address of trap handler code, when a trap occurs PC is set to stvecto start execution of trap handler. 

sepc CSR saves program counter here (since the PC is then overwritten with the value in stvec. sret instruction copiessepc to the pc. kernel can write to sepc to control where sret goes.

scause CSR holds a number that describes a reason for the trap.

Bits 1,5 and 8 in the sstatus CSR are of importance for handling traps.

Bit 8 corresponds to the SPP bit - which indicates the privilege level at which a hart was executing. When a trap is taken, SPP is set to 0 if the trap originated ffrom user mode, or 1 otherwise.

Bit 1 corresponds to the SIE bit - which enables or disables all interrupts in supervisor mode. When the hart is running in user mode, the value in SIE is ignored, and superivisor level interrupts are enabled. If the supervisor wants, it can disable/enable individual interrupt sources using sie CSR.

Bit 5 corresponds to the SPIE bit - which indicates wherther supervisor interrupts were enabled prior to trapping into supervisor mode. When a trap is invoked, SPIE is set to SIE, and SIE is set to 0 (disabled), and after sret, SIE is setto SPIE, then SPIE is set to 1

Each CPU on a multi-core chip has its own set of these registers, and more than one CPU may be handling a trap at any given time.

### Xv6 Trap Handling
Xv6 handles all traps in the kernel, and has seperate code for handling traps in user space and kernel space. Code forhandling user traps is uservec code, and code for handling kernel traps is called kernelvec.

It is to be noted that interrupts must be disabled when the kernel is in a critical section or unable to process a trap.

When a program is about to get a time slice - xv6 will set stvec to uservec
When kernel is about to resume execution - xv6 will set stvec to kernelvec


