header:
.oemname: db "Hyper   " ; OEMName
.bytes: dw 512 ; Bytes per sector
.sector: db 1 ; Sectors per cluster
.reserved: dw 5 ; reserved sectors
.fats: db 2 ; amount of File Allocation Tables
.rootdir: dw 224 ; root directory entries
.size: dw 2880 ; sectors on drive
.media: db 0xF0 ; media type (0xF0 = 1.44 MB floppy)
.fatsize: dw 9; sectors per File Allocation Table
.tracksize: dw 18 ; sectors per track
.sides: dw 2; sides????????
dq 0 ; useless for us.
db 0 ; drive number, also not very useful. just use BIOS int 13h
db 0 ; reserved
.signature: db 41 ; signature for floppy disk
dd 0 ; volume id, useless.
.name: db "UntitledOS!"
.fstype: db "FAT12   " ; "The spec says never to trust the contents of this string for any use. " - OSDev wiki