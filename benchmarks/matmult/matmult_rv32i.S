; TritonSim Benchmark: 16×16 Integer Matrix Multiplication
; RV32I assembly
; C[i][j] = sum_k A[i][k] * B[k][j]

.data
.align 4
matA:   .space 1024    ; 16×16 × 4 bytes = 1024
matB:   .space 1024
matC:   .space 1024    ; result

.text
.globl main
main:
    ; Initialize matrices with test values
    la a0, matA
    la a1, matB
    jal init_matrices
    
    ; Multiply
    la a0, matA
    la a1, matB
    la a2, matC
    jal matmul_16
    
    ; Sum result matrix for verification
    la a0, matC
    jal sum_matrix
    
    ; Print sum
    mv a0, a2
    li a7, 1
    ecall
    
    ; Exit
    li a7, 10
    ecall

; 16×16 matrix multiply
; a0 = A, a1 = B, a2 = C
matmul_16:
    addi sp, sp, -16
    sw ra, 12(sp)
    sw s0, 8(sp)
    sw s1, 4(sp)
    sw s2, 0(sp)
    
    li s0, 0                  ; i = 0
.outer:
    li s1, 0                  ; j = 0
.middle:
    li s2, 0                  ; k = 0
    sw zero, 0(a2)            ; C[i][j] = 0
.inner:
    ; C[i][j] += A[i][k] * B[k][j]
    ; A[i][k] offset = (i*16 + k) * 4
    slli t0, s0, 4            ; i * 16
    add t0, t0, s2            ; + k
    slli t0, t0, 2            ; * 4
    add t0, a0, t0
    lw t1, 0(t0)              ; A[i][k]
    
    ; B[k][j] offset = (k*16 + j) * 4
    slli t2, s2, 4            ; k * 16
    add t2, t2, s1            ; + j
    slli t2, t2, 2            ; * 4
    add t2, a1, t2
    lw t3, 0(t2)              ; B[k][j]
    
    mul t4, t1, t3
    lw t5, 0(a2)
    add t5, t5, t4
    sw t5, 0(a2)
    
    addi s2, s2, 1
    li t0, 16
    blt s2, t0, .inner
    
    addi a2, a2, 4            ; next C element
    addi s1, s1, 1
    li t0, 16
    blt s1, t0, .middle
    
    addi s0, s0, 1
    li t0, 16
    blt s0, t0, .outer
    
    lw ra, 12(sp)
    lw s0, 8(sp)
    lw s1, 4(sp)
    lw s2, 0(sp)
    addi sp, sp, 16
    ret

; Sum all elements of a matrix
; a0 = matrix, returns a2 = sum
sum_matrix:
    li a2, 0
    li t0, 0
.loop:
    lw t1, 0(a0)
    add a2, a2, t1
    addi a0, a0, 4
    addi t0, t0, 1
    li t1, 256                ; 16×16 = 256 elements
    blt t0, t1, .loop
    ret

init_matrices:
    ; Fill A with i+j pattern, B with i-j pattern
    li t0, 0                  ; i
.outer:
    li t1, 0                  ; j
.inner:
    add t2, t0, t1            ; A[i][j] = i + j
    slli t3, t0, 4
    add t3, t3, t1
    slli t3, t3, 2
    add t3, a0, t3
    sw t2, 0(t3)
    
    sub t4, t0, t1            ; B[i][j] = i - j
    slli t3, t0, 4
    add t3, t3, t1
    slli t3, t3, 2
    add t3, a1, t3
    sw t4, 0(t3)
    
    addi t1, t1, 1
    li t2, 16
    blt t1, t2, .inner
    addi t0, t0, 1
    li t2, 16
    blt t0, t2, .outer
    ret
