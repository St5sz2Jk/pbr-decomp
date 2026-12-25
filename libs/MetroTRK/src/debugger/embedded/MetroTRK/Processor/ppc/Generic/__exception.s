# The exception vectors of the debugger. dolphin_trk.c copies them from here to the start of the memory.

.include "macros.inc"

.macro VECTOR address
    .org gTRKInterruptVectorTable + \address
.endm

# Saves r2 to r4 in the SPRGs and continues in TRKInterruptHandler with the address translation switched on.
# r2 = SRR0, r3 = number of the exception, r4 = SRR1
.macro CALL_HANDLER exception
    mtsprg 1, r2
    mtsprg 2, r3
    mtsprg 3, r4
    mfsrr0 r2
    mfsrr1 r4
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    lis r3, TRKInterruptHandler@h
    ori r3, r3, TRKInterruptHandler@l
    mtsrr0 r3
    li r3, \exception
    rfi
.endm

# Switches back to the normal r0 to r3, which the processor replaces during a TLB miss (MSR[TGPR]).
.macro LEAVE_TLB_REGISTERS
    mtsprg 1, r2
    mfcr r2
    mtsprg 2, r2
    mfmsr r2
    andis. r2, r2, 2
    beq 1f
    mfmsr r2
    xoris r2, r2, 2
    sync
    mtmsr r2
    sync
    mtsprg 1, r2
1:
    mfsprg r2, 2
    mtcrf 0xFF, r2
    mfsprg r2, 1
.endm

.section .init, "ax"

.global gTRKInterruptVectorTable
.type gTRKInterruptVectorTable, @function
gTRKInterruptVectorTable:
    .asciz "Metrowerks Target Resident Kernel for PowerPC"
    .balign 4

    VECTOR 0x100 # system reset
    b __TRK_reset

    VECTOR 0x200 # machine check
    mtsprg 1, r2
    mfsrr0 r2
    icbi 0, r2
    mfdar r2
    dcbi 0, r2
    mfsprg r2, 1
    CALL_HANDLER 0x200

    VECTOR 0x300 # data storage
    CALL_HANDLER 0x300

    VECTOR 0x400 # instruction storage
    CALL_HANDLER 0x400

    VECTOR 0x500 # external interrupt
    CALL_HANDLER 0x500

    VECTOR 0x600 # alignment
    CALL_HANDLER 0x600

    VECTOR 0x700 # program
    CALL_HANDLER 0x700

    VECTOR 0x800 # floating point unavailable
    CALL_HANDLER 0x800

    VECTOR 0x900 # decrementer
    CALL_HANDLER 0x900

    VECTOR 0xC00 # system call
    CALL_HANDLER 0xC00

    VECTOR 0xD00 # trace
    CALL_HANDLER 0xD00

    VECTOR 0xE00 # floating point assist
    CALL_HANDLER 0xE00

    VECTOR 0xF00 # performance monitor
    b performance_monitor

    VECTOR 0xF20
    CALL_HANDLER 0xF20
performance_monitor:
    CALL_HANDLER 0xF00

    VECTOR 0x1000 # instruction TLB miss
    LEAVE_TLB_REGISTERS
    CALL_HANDLER 0x1000

    VECTOR 0x1100 # data TLB miss on load
    LEAVE_TLB_REGISTERS
    CALL_HANDLER 0x1100

    VECTOR 0x1200 # data TLB miss on store
    LEAVE_TLB_REGISTERS
    CALL_HANDLER 0x1200

    VECTOR 0x1300 # instruction address breakpoint
    CALL_HANDLER 0x1300

    VECTOR 0x1400 # system management interrupt
    CALL_HANDLER 0x1400

    VECTOR 0x1600
    CALL_HANDLER 0x1600

    VECTOR 0x1700 # thermal management
    CALL_HANDLER 0x1700

    VECTOR 0x1C00
    CALL_HANDLER 0x1C00

    VECTOR 0x1D00
    CALL_HANDLER 0x1D00

    VECTOR 0x1E00
    CALL_HANDLER 0x1E00

    VECTOR 0x1F00
    CALL_HANDLER 0x1F00

.global gTRKInterruptVectorTableEnd
gTRKInterruptVectorTableEnd:
.size gTRKInterruptVectorTable, . - gTRKInterruptVectorTable
