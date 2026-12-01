.section .ramdisk, "aw"
.balign 4096
.incbin "fs.img"
