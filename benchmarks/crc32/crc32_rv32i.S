; TritonSim Benchmark: CRC-32
; RV32I assembly version
; Computes CRC-32 checksum over a 1KB data buffer

.data
buffer:     .space 1024        ; 1KB data buffer
crc_table:  .space 1024        ; CRC lookup table (256 × 4 bytes)
poly:       .word 0xEDB88320   ; CRC-32 polynomial

.text
.globl main
main:
    ; Initialize CRC table
    la a0, crc_table
    jal init_crc32
    
    ; Fill buffer with test data
    la a0, buffer
    li a1, 1024
    jal fill_buffer
    
    ; Compute CRC
    la a0, buffer
    li a1, 1024
    la a2, crc_table
    jal compute_crc
    
    ; Store result
    la a0, result
    sw a2, 0(a0)
    
    ; Print result (ECALL)
    li a7, 1
    ecall
    
    ; Exit
    li a7, 10
    ecall

; Initialize CRC-32 table
; a0 = table address
init_crc32:
    li t0, 0                   ; i = 0
.loop:
    mv t1, t0
    li t2, 8                   ; 8 bits
.bits:
    andi t3, t1, 1
    beqz t3, .no_xor
    srli t1, t1, 1
    la t4, poly
    lw t4, 0(t4)
    xor t1, t1, t4
    j .next_bit
.no_xor:
    srli t1, t1, 1
.next_bit:
    addi t2, t2, -1
    bnez t2, .bits
    slli t3, t0, 2             ; i * 4
    add t3, a0, t3
    sw t1, 0(t3)
    addi t0, t0, 1
    li t4, 256
    blt t0, t4, .loop
    ret

; Fill buffer with test pattern
; a0 = buffer, a1 = length
fill_buffer:
    li t0, 0
.loop:
    addi t1, t0, 1
    sb t1, 0(a0)
    addi a0, a0, 1
    addi t0, t0, 1
    blt t0, a1, .loop
    ret

; Compute CRC-32
; a0 = data, a1 = length, a2 = table
; returns: a2 = CRC
compute_crc:
    not a2, x0                  ; crc = 0xFFFFFFFF
.loop:
    lbu t0, 0(a0)             ; byte
    xor t0, t0, a2
    andi t0, t0, 0xFF          ; index = (byte ^ crc) & 0xFF
    slli t0, t0, 2             ; index * 4
    add t0, a2, t0
    lw t1, 0(t0)              ; table[index]
    srli a2, a2, 8             ; crc >> 8
    xor a2, a2, t1             ; crc = table[index] ^ (crc >> 8)
    addi a0, a0, 1
    addi a1, a1, -1
    bnez a1, .loop
    ret

.data
result: .word 0
