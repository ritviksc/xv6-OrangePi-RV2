K=kernel
U=user
A=arch
B=build
C=console
DSK=disk
D=drivers
FS=fs
I=include
INIT=init
LIB=lib
LNKR=linker
LCKS=locks
MM=mm
P=proc
S=sbi
SYS=syscall
T=trap

OBJS = \
	$(B)/arch/riscv/entry.o \
	$(B)/init/start.o \
	$(B)/init/main.o \
	$(B)/drivers/uart/sbi_uart.o \
	$(B)/drivers/uart/uart.o \
        $(B)/drivers/watchdog/pmic_wdt.o \
        $(B)/drivers/i2c/rv2_i2c.o \
        $(B)/drivers/pmic/pmic.o \
        $(B)/drivers/plic/plic.o \
        $(B)/drivers/watchdog/soc_wdt.o \
        $(B)/drivers/reset/reset.o \
        $(B)/sbi/legacy.o \
        $(B)/sbi/ext.o \
        $(B)/sbi/probe.o \
        $(B)/sbi/hsm.o \
	$(B)/trap/kernelvec.o \
        $(B)/trap/trap.o \
        $(B)/trap/trampoline.o \
	$(B)/console/console.o \
	$(B)/lib/printk.o \
        $(B)/lib/string.o \
	$(B)/locks/spinlock.o \
        $(B)/locks/sleeplock.o \
 	$(B)/cpu/cpu.o \
        $(B)/mm/kalloc.o \
        $(B)/mm/vm.o \
        $(B)/proc/proc.o \
        $(B)/proc/swtch.o \
        $(B)/proc/exec.o \
        $(B)/syscall/syscall.o \
        $(B)/syscall/sysfile.o \
        $(B)/syscall/sysproc.o \
        $(B)/fs/bio.o \
        $(B)/fs/fs.o \
        $(B)/fs/log.o \
        $(B)/fs/file.o \
        $(B)/fs/pipe.o \
        $(B)/drivers/virtio/ramdisk/ramdisk.o \
        $(B)/drivers/virtio/ramdisk/rdisk_img.o

ifndef TOOLPREFIX
TOOLPREFIX := $(shell if riscv64-unknown-elf-objdump -i 2>&1 | grep 'elf64-big' >/dev/null 2>&1; \
	then echo 'riscv64-unknown-elf-'; \
	elif riscv64-elf-objdump -i 2>&1 | grep 'elf64-big' >/dev/null 2>&1; \
	then echo 'riscv64-elf-'; \
	elif riscv64-none-elf-objdump -i 2>&1 | grep 'elf64-big' >/dev/null 2>&1; \
	then echo 'riscv64-none-elf-'; \
	elif riscv64-linux-gnu-objdump -i 2>&1 | grep 'elf64-big' >/dev/null 2>&1; \
	then echo 'riscv64-linux-gnu-'; \
	elif riscv64-unknown-linux-gnu-objdump -i 2>&1 | grep 'elf64-big' >/dev/null 2>&1; \
	then echo 'riscv64-unknown-linux-gnu-'; \
	else echo "*** Error: Couldn't find RISC-V toolchain" 1>&2; exit 1; fi)
endif

CC = $(TOOLPREFIX)gcc
LD = $(TOOLPREFIX)ld
OBJCOPY = $(TOOLPREFIX)objcopy
OBJDUMP = $(TOOLPREFIX)objdump

CFLAGS = -Wall -Werror -Wno-unknown-attributes -O
CFLAGS += -fno-omit-frame-pointer
CFLAGS += -ggdb -gdwarf-2
CFLAGS += -march=rv64gc
CFLAGS += -mabi=lp64
CFLAGS += -std=gnu99
CFLAGS += -MD
CFLAGS += -mcmodel=medany
CFLAGS += -ffreestanding
CFLAGS += -fno-common
CFLAGS += -nostdlib
CFLAGS += -nostdinc
CFLAGS += -fno-builtin-strncpy
CFLAGS += -fno-builtin-strncmp
CFLAGS += -fno-builtin-strlen
CFLAGS += -fno-builtin-memset
CFLAGS += -fno-builtin-memmove
CFLAGS += -fno-builtin-memcmp
CFLAGS += -fno-builtin-memcpy
CFLAGS += -fno-builtin-bzero
CFLAGS += -Wno-main
CFLAGS += -Os
CFLAGS += -I$(K)/$(I)
CFLAGS += $(shell $(CC) -fno-stack-protector -E -x c /dev/null >/dev/null 2>&1 && echo -fno-stack-protector)
GCC_INC := $(shell $(CC) -print-file-name=include)
CFLAGS += -I$(GCC_INC)

ifneq ($(shell $(CC) -dumpspecs 2>/dev/null | grep -e '[^f]no-pie'),)
CFLAGS += -fno-pie -no-pie
endif

ifneq ($(shell $(CC) -dumpspecs 2>/dev/null | grep -e '[^f]nopie'),)
CFLAGS += -fno-pie -nopie
endif

LDFLAGS = -z max-page-size=4096

#
# Compile C sources.
#
$(B)/%.o: $(K)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c -o $@ $<

#
# Compile assembly sources.
#
$(B)/drivers/virtio/ramdisk/rdisk_img.o: $(K)/drivers/virtio/ramdisk/rdisk_img.S fs.img
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c -o $@ $<

$(B)/%.o: $(K)/%.S
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c -o $@ $<

#
# Link kernel.
#
$(B)/kernel: $(OBJS) $(K)/$(LNKR)/riscv/kernel.ld
	@mkdir -p $(dir $@)
	$(LD) $(LDFLAGS) -T $(K)/$(LNKR)/riscv/kernel.ld -o $@ $(OBJS)
	$(OBJDUMP) -S $@ > $(B)/kernel.asm
	$(OBJDUMP) -t $@ | sed '1,/SYMBOL TABLE/d; s/ .* / /; /^$$/d' > $(B)/kernel.sym

RV2_LOAD_ADDR = 0x11000000

#
# Create flat binary.
#
$(B)/kernel.bin: $(B)/kernel
	$(OBJCOPY) -O binary $< $@

#
# Create U-Boot image.
#
$(B)/uImage-xv6: $(B)/kernel.bin
	mkimage -A riscv -O linux -T kernel -C none \
		-a $(RV2_LOAD_ADDR) \
		-e $(RV2_LOAD_ADDR) \
		-n "xv6-minimal" \
		-d $< $@

.PHONY: rv2
rv2: $(B)/uImage-xv6

#
# User programs & libraries (init, sh, echo)
#
ULIB = $(U)/ulib.o $(U)/usys.o $(U)/printf.o $(U)/umalloc.o

UCFLAGS = -Wall -Werror -Wno-unknown-attributes -O -fno-omit-frame-pointer -ggdb -gdwarf-2
UCFLAGS += -march=rv64gc -mabi=lp64 -std=gnu99 -MD -mcmodel=medany
UCFLAGS += -ffreestanding -fno-common -nostdlib -nostdinc
UCFLAGS += -fno-builtin-strncpy -fno-builtin-strncmp -fno-builtin-strlen -fno-builtin-memset
UCFLAGS += -fno-builtin-memmove -fno-builtin-memcmp -fno-builtin-memcpy -fno-builtin-bzero
UCFLAGS += -Wno-main -Wno-unused-but-set-variable -Os -I. -I$(U)/compat -I$(K)/$(I)
UCFLAGS += $(shell $(CC) -fno-stack-protector -E -x c /dev/null >/dev/null 2>&1 && echo -fno-stack-protector)
UCFLAGS += -I$(GCC_INC)
ifneq ($(shell $(CC) -dumpspecs 2>/dev/null | grep -e '[^f]no-pie'),)
UCFLAGS += -fno-pie -no-pie
endif
ifneq ($(shell $(CC) -dumpspecs 2>/dev/null | grep -e '[^f]nopie'),)
UCFLAGS += -fno-pie -nopie
endif

ULDFLAGS = -z max-page-size=4096

$(U)/usys.S: $(U)/usys.pl
	perl $(U)/usys.pl > $(U)/usys.S

$(U)/usys.o: $(U)/usys.S
	$(CC) $(UCFLAGS) -c -o $@ $<

$(U)/%.o: $(U)/%.c
	$(CC) $(UCFLAGS) -c -o $@ $<

UPROGS = \
	$(U)/_cat \
	$(U)/_echo \
	$(U)/_forktest \
	$(U)/_grep \
	$(U)/_init \
	$(U)/_kill \
	$(U)/_ln \
	$(U)/_ls \
	$(U)/_mkdir \
	$(U)/_rm \
	$(U)/_sh \
	$(U)/_stressfs \
	$(U)/_usertests \
	$(U)/_grind \
	$(U)/_wc \
	$(U)/_zombie \
	$(U)/_logstress \
	$(U)/_forphan \
	$(U)/_dorphan \
	$(U)/_sync

$(U)/_%: $(U)/%.o $(ULIB) $(U)/user.ld
	$(LD) $(ULDFLAGS) -T $(U)/user.ld -o $@ $< $(ULIB)
	$(OBJDUMP) -S $@ > $(U)/$*.asm
	$(OBJDUMP) -t $@ | sed '1,/SYMBOL TABLE/d; s/ .* / /; /^$$/d' > $(U)/$*.sym

.PHONY: user-progs
user-progs: $(UPROGS)

#
# mkfs and fs.img
#
mkfs/mkfs: mkfs/mkfs.c $(K)/$(I)/fs/fs.h $(K)/$(I)/xv6/param.h
	gcc -Wno-unknown-attributes -idirafter $(K)/$(I) -o mkfs/mkfs mkfs/mkfs.c

fs.img: mkfs/mkfs README $(UPROGS)
	mkfs/mkfs fs.img README $(UPROGS)

.PHONY: fs
fs: fs.img

#
# Dependency files generated by -MD.
#
-include $(shell find $(B) $(U) -name '*.d' 2>/dev/null)

.PHONY: clean
clean:
	rm -rf $(B) $(U)/*.o $(U)/_* $(U)/*.asm $(U)/*.sym $(U)/usys.S $(U)/*.d mkfs/mkfs fs.img
