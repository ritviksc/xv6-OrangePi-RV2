# Platform Level Interrupt Controller (PLIC)

External devices require attention when they complete a specfic task, and this is
where the PLIC comes into play. The PLIC routes external device interrupts to harts 
that can handle it. The hart will execute the trap handler to service the external device
that required attention.

```
I/O DEVICE(S) -> PLIC -> HARTS
```
The PLIC consists of an enable matrix - which tells us what type of interrupts
a specfic core can handle.

The PLIC is memory mapped so harts can interact with the PLIC. Registers in the PLIC
are 32 bits wide, so use of writel() and readl() is required.

When a external device triggers an interrupt, a SOURCE INTERRUPT PENDING BIT
is set for that device, and all enabled cores are notified, and a trap occurs
if interrupts are enabled.

The trap handler will run for all harts, and one hart will claim the interrupt
and the PLIC will clear the SOURCE INTERRUPT PENDING BIT for that device.

**NOTE**: This would be a possible race condition, but claiming works on arbitration so
only one hart at the end will handle the external interrupt.

In order for a hart to claim the external interrupt, it has to read a memory mapped register
within the plic, which contains the irq id of the device. So only one hart will get the id of the device,
and other harts will read a zero.

Once the hart is finished with the trap handler, it will write the device irq id back to its CLAIM register, and is 
free to handle other external interrupts.

### Sources
According to the RISC-V specfication, the PLIC can handle upto 1024 sources, which map to the irq id.
(0 is reserved - so technically 1023).

In linux irq ids are not a one-to-one mapping becuase linux maps each device in its irq number space.
For xv6, and simplicity, the hwirq (hardware interrupt id) will be the acutal irq id.

For the RV2, according to the DTS, it states:
```
riscv,ndev = <159>;
```
So 159 external devices can/are connected to the PLIC.

### Targets

