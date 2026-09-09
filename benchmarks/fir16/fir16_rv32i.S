; TritonSim Benchmark: 16-tap FIR Filter
; RV32I assembly
; y[n] = sum_{k=0}^{15} h[k] * x[n-k]

.data
.align 4
coeffs: .word 1, -2, 3, -4, 5, -6, 7, -8       ; h[0..7]
        .word 8, -7, 6, -5, 4, -3, 2, -1       ; h[8..15]
input:  .space 4096                              ; 1024 input samples
output: .space 4096                              ; 1024 output samples

.text
.globl main
main:
    ; Initialize input with test signal (sine wave approximation)
    la a0, input
    li a1, 1024
    jal init_signal
    
    ; Apply FIR filter
    la a0, coeffs
    la a1, input
    la a2, output
    li a3, 1024
    li a4, 16
    jal fir_filter
    
    ; Sum output for verification
    la a0, output
    li a1, 1024
    jal sum_array
    
    ; Print result
    mv a0, a2
    li a7, 1
    ecall
    
    ; Exit
    li a7, 10
    ecall

; FIR filter
; a0 = coefficients, a1 = input, a2 = output
; a3 = length, a4 = num_taps
fir_filter:
    addi sp, sp, -20
    sw ra, 16(sp)
    sw s0, 12(sp)
    sw s1, 8(sp)
    sw s2, 4(sp)
    sw s3, 0(sp)
    
    mv s0, x0                 ; n = 0
.outer:
    mv s2, x0                 ; sum = 0
    mv s1, x0                 ; k = 0
.inner:
    sub t0, s0, s1            ; n - k
    bltz t0, .skip            ; if negative, input is 0
    slli t0, t0, 2
    add t0, a1, t0
    lw t1, 0(t0)              ; x[n-k]
    
    slli t2, s1, 2
    add t2, a0, t2
    lw t3, 0(t2)              ; h[k]
    
    mul t4, t1, t3
    add s2, s2, t4
.skip:
    addi s1, s1, 1
    blt s1, a4, .inner
    
    slli t0, s0, 2
    add t0, a2, t0
    sw s2, 0(t0)              ; y[n] = sum
    
    addi s0, s0, 1
    blt s0, a3, .outer
    
    lw ra, 16(sp)
    lw s0, 12(sp)
    lw s1, 8(sp)
    lw s2, 4(sp)
    lw s3, 0(sp)
    addi sp, sp, 20
    ret

; Initialize signal with approximate sine
init_signal:
    li t0, 0
.loop:
    mv t1, t0
    slli t1, t1, 2             ; phase increment
    li t2, 128
    div t1, t1, t2             ; scaled phase
    li t2, 100
    mul t1, t1, t2             ; amplitude = 100
    sw t1, 0(a0)
    addi a0, a0, 4
    addi t0, t0, 1
    blt t0, a1, .loop
    ret

; Sum array
sum_array:
    li a2, 0
    li t0, 0
.loop:
    lw t1, 0(a0)
    add a2, a2, t1
    addi a0, a0, 4
    addi t0, t0, 1
    blt t0, a1, .loop
    ret
