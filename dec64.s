; dec64.s
; 2026-12-23
; Public Domain

; No warranty expressed or implied. Use at your own risk. You have been warned.


; This file contains the source assembly code for the ARM64 implementation of
; the DEC64 library, being the elementary arithmetic operations for DEC64, a
; decimal floating point type.
;
; This file has been tested with Visual Studio 19.

; DEC64 uses 64 bits to represent a number. The low order 8 bits contain an
; exponent that ranges from -127 thru 127. The exponent is not biased. The
; exponent -128 is reserved for nan (not a number). The remaining 56 bits,
; including the sign bit, are the coefficient in the range
; -36_028_797_018_963_968 thru 36_028_797_018_963_967. The exponent and the
; coefficient are both twos complement signed numbers.
;
; The value of any non-nan DEC64 number is coefficient * (10 ** exponent).
;
; Rounding is to the nearest value. Ties are rounded away from zero. Integer
; division is floored. The result of modulo has the sign of the divisor.
; There is no negative zero.
;
; All 72_057_594_037_927_936 values with an exponent of -128 are nan values.

; When these functions return nan, they always return DEC64_NULL,
; the normal nan value.

; These operations produce a result of DEC64_NULL:
;
;   dec64_abs(nan)
;   dec64_ceiling(nan)
;   dec64_dec(nan)
;   dec64_floor(nan)
;   dec64_inc(nan)
;   dec64_neg(nan)
;   dec64_normal(nan)
;   dec64_signum(nan)
;
; These operations produce a result of zero for all values of n,
; even if n is nan:
;
;   dec64_divide(0, n)
;   dec64_integer_divide(0, n)
;   dec64_modulo(0, n)
;   dec64_multiply(0, n)
;   dec64_multiply(n, 0)
;   dec64_multiply_divide(0, n, n)
;   dec64_multiply_divide(n, 0, n)
;
; These operations produce a result of DEC64_NULL for all values of n
; except zero:
;
;   dec64_divide(n, 0)
;   dec64_divide(n, nan)
;   dec64_integer_divide(n, 0)
;   dec64_integer_divide(n, nan)
;   dec64_modulo(n, 0)
;   dec64_modulo(n, nan)
;   dec64_multiply(n, nan)
;   dec64_multiply(nan, n)
;   dec64_multiply_add(n, nan, n)
;   dec64_multiply_add(nan, n, n)
;   dec64_multiply_divide(n, n, 0)
;   dec64_multiply_divide(n, n, nan)
;   dec64_multiply_divide(n, nan, n)
;   dec64_multiply_divide(nan, n, n)
;
; These operations produce a result of normal nan for all values of n:
;
;   dec64_add(n, nan)
;   dec64_add(nan, n)
;   dec64_divide(nan, n)
;   dec64_integer_divide(nan, n)
;   dec64_modulo(nan, n)
;   dec64_multiply_add(n, n, nan)
;   dec64_round(nan, n)
;   dec64_subtract(n, nan)
;   dec64_subtract(nan, n)
;
;       You know what goes great with those defective pentium chips?
;       Defective pentium salsa! (David Letterman)

; All public symbols have a dec64_ prefix. All other symbols are private.

    global dec64_abs [func];(number: dec64)
;   returns absolution: dec64

    global dec64_add [func];(augend: dec64, addend: dec64)
;   returns sum: dec64

    global dec64_ceiling [func];(number: dec64)
;   returns integer: dec64

    global dec64_coefficient [func];(number: dec64)
;   returns coefficient: int64

    global dec64_dec [func];(decremend: dec64)
;   returns decremation: dec64

    global dec64_divide [func];(dividend: dec64, divisor: dec64)
;   returns quotient: dec64

    global dec64_exponent [func];(number: dec64)
;   returns exponent: int64

    global dec64_floor [func];(number: dec64)
;   returns integer: dec64

    global dec64_inc [func];(number: dec64)
;   returns incremation: dec64

    global dec64_integer_divide [func];(dividend: dec64, divisor: dec64)
;   returns quotient: dec64

    global dec64_is_equal [func];(comparahend: dec64, comparator: dec64)
;   returns comparison: dec64

    global dec64_is_false [func];(boolean: dec64)
;   returns comparison: dec64

    global dec64_is_integer [func];(number: dec64)
;   returns comparison: dec64

    global dec64_is_less [func];(comparahend: dec64, comparator: dec64)
;   returns comparison: dec64

    global dec64_is_nan [func];(number: dec64)
;   returns comparison: dec64

    global dec64_is_zero [func];(number: dec64)
;   returns comparison: dec64

    global dec64_modulo [func];(dividend: dec64, divisor: dec64)
;   returns modulus: dec64

    global dec64_multiply [func];(multiplicand: dec64, multiplier: dec64)
;   returns product: dec64

    global dec64_multiply_add [func];(multiplicand: dec64, multiplier: dec64,
;   addend: dec64)
;   returns sum: dec64

    global dec64_multiply_divide [func];(multiplicand: dec64, multiplier: dec64,
;   divisor: dec64)
;   returns quotient: dec64

    global dec64_neg [func];(number: dec64)
;   returns negation: dec64

    global dec64_new [func];(coefficient: int64, exponent: int64)
;   returns number: dec64

    global dec64_normal [func];(number: dec64)
;   returns normalization: dec64

    global dec64_round [func];(number: dec64, place: dec64)
;   returns quantization: dec64

    global dec64_signum [func];(number: dec64)
;   returns signature: dec64

    global dec64_subtract [func];(minuend: dec64, subtrahend: dec64)
;   returns difference: dec64


; All of the public functions in this file accept up to three arguments,
; which are passed in registers (x0, x1, x2), returning a result in x0.

; Registers x0 thru x15 may be clobbered.
; The other registers are not disturbed.
; The stack is not touched in any way.

    area dec64, align=8, code, readonly

power                               ; the powers of 10
    dcq     1                       ; 0
    dcq     10                      ; 1
    dcq     100                     ; 2
    dcq     1000                    ; 3
    dcq     10000                   ; 4
    dcq     100000                  ; 5
    dcq     1000000                 ; 6
    dcq     10000000                ; 7
    dcq     100000000               ; 8
    dcq     1000000000              ; 9
    dcq     10000000000             ; 10
    dcq     100000000000            ; 11
    dcq     1000000000000           ; 12
    dcq     10000000000000          ; 13
    dcq     100000000000000         ; 14
    dcq     1000000000000000        ; 15
    dcq     10000000000000000       ; 16
    dcq     100000000000000000      ; 17
    dcq     1000000000000000000     ; 18
    dcq     10000000000000000000    ; 19

;  -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

dec64_coefficient;(number: dec64) returns coefficient: int64

; Return the coefficient part from a dec64 number.

    asr     x0, x0, 8
    ret

;  -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

dec64_exponent;(number: dec64) returns exponent: int64

; Return the exponent part, sign extended to 64 bits, from a dec64 number.
; dec64_exponent(nan) returns -128.

    sxtb    x0, w0
    ret

;  -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

dec64_new;(coefficient: int64, exponent: int64) returns number: dec64

; The dec64_new function combines the coefficient and exponent into a dec64.
; Numbers that are too tiny to be contained in this format become zero.
; Numbers that are too huge to be contained in this format become nan.

; Clobbers x1, x4 thru x7, x11.

; The coefficient is in x0.
; The exponent is in x1.

    mov     x11, x1                 ; x11 is the exponent
    mov     x1, xzr                 ; x1 is zero

new

    mov     x7, 10

; If the exponent is less than -127, or if abs(coefficient) >= 2**55 then we
; must shrink the coefficient.

    asr     x4, x0, 55              ; x4 is the 9 msb of exponent, sign extended
    add     x4, x4, x4, lsr 63      ; x4 is zero if the number fits
    sub     x5, x11, -127           ; x5 is negative if exponent is too negative
    orr     x4, x4, x5, asr 63
    cbnz    x4, new_shrink

new_almost_done

; If the exponent is too large, then we must grow the coefficient.

    subs    xzr, x11, 127
    b.gt    new_grow

new_done

; Pack the exponent and coefficient together to form a new dec64.

    cbz     x0, return
    and     x4, x11, 0xFF
    add     x0, x4, x0, lsl 8
    ret

new_grow

; The coefficient is good, but the exponent is too big.
; We try to grow the coefficient by multiplying by ten.

    mul     x0, x0, x7
    sub     x11, x11, 1

; Is the coefficient still in range?

    asr     x4, x0, 55              ; x4 is the 9 msb of exponent, sign extended
    add     x4, x4, x4, lsr 63      ; x4 is zero if the number fits

; If so, we are almost done.

    cbz     x4, new_almost_done

; The number is too big to represent as a DEC64. So sad.

    b       return_null

new_shrink

; Divide the coefficient by 10 (remembering its old value in x6)
; and increment the exponent.

    mov     x6, x0
    sdiv    x0, x0, x7
    add     x11, x11, 1

; Are the coefficient and exponent now in range? If not, keep shrinking.

    asr     x4, x0, 55              ; x4 is the 9 msb of exponent, sign extended
    add     x4, x4, x4, lsr 63      ; x4 is zero if the number fits
    sub     x5, x11, -127           ; x5 is negative if exponent is too negative
    orr     x4, x4, x5, asr 63
    cbnz    x4, new_shrink

; Is the absolute value of the remainder greater than or equal to 5?

    msub    x5, x0, x7, x6          ; x5 is old coefficient - coefficient * 10
    ands    xzr, x5, x5             ; is the remainder negative?
    cneg    x5, x5, mi              ; x5 is abs(remainder)
    subs    xzr, x5, 5              ; is the remainder 5 or more?
    b.ge    new_round               ; rounding is required
    subs    xzr, x11, 127           ; is the exponent still in range?
    b.le    new_done
    b       return_null

new_round

; If so, round the coefficient away from zero.

    asr     x6, x6, 63              ; x6 is the sign extension
    orr     x6, x6, 1               ; x6 is -1 or 1
    add     x0, x0, x6              ; x0 is the rounded coefficient
    b       new

; -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

dec64_round;(number: dec64, place: dec64) returns quantization: dec64

; The place argument indicates at what decimal place to round.
;    -2        nearest cent
;     0        nearest integer
;     3        nearest thousand
;     6        nearest million
;     9        nearest billion

; The place should be between -16 and 16.

    asr     x4, x0, 8               ; x4 is coefficient of number
    sxtb    x11, w0                 ; x11 is exponent of number
    asr     x6, x1, 8               ; x6 is coefficient places
    sxtb    x5, w1                  ; x5 is exponent of places
    subs    xzr, x11, -128
    b.eq    return_null
    cbz     x4, return_zero         ; is number zero?

; If places is null, use zero.

    subs    xzr, x5, -128
    csel    x5, xzr, x5, eq
    csel    x6, xzr, x6, eq
    cbnz    x5, round_normal        ; if places is not an integer, normalize

    subs    xzr, x11, x6            ; are we done?
    b.ge    return
    mov     x10, 10

round_loop

; Increment the exponent and divide the coefficient by 10 until the target
; exponent is reached.

    cbz     x4, return_zero
    mov     x5, x4                  ; x5 is old coefficient
    sdiv    x4, x4, x10             ; x4 is coefficient / 10
    add     x11, x11, 1

    subs    xzr, x11, x6
    b.lt    round_loop

; If abs(remainder) is 5 or more, bump the coefficient.

    msub    x5, x4, x10, x5         ; x5 is the remainder
    asr     x8, x5, 63              ; x8 is -1 or 0
    ands    xzr, x5, x5             ; is the remainder negative?
    cneg    x5, x5, mi              ; x5 is abs(remainder)
    orr     x8, x8, 1               ; x8 is -1 or 1
    subs    xzr, x5, 5
    csel    x8, x8, xzr, ge         ; x8 is zero if no rounding needed
    add     x0, x4, x8
    b       new

round_normal

; If places is not obviously an integer, then attempt to normalize it.

    mov     x14, x0                 ; x14 is the number
    mov     x15, x30                ; x15 is return address
    mov     x0, x1
    adr     x30, 8
    b       dec64_normal
    mov     x30, x15
    ands    xzr, x0, 0xFF
    b.ne    return_null
    mov     x1, x0
    mov     x0, x14
    b       dec64_round

; -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

dec64_dec;(decremend: dec64) returns decremation: dec64

    mov     x1, 256
    b       dec64_subtract

; -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --


dec64_inc;(number: dec64) returns incremation: dec64

    mov     x1, 256
    b       dec64_add

; -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

dec64_add;(augend: dec64, addend: dec64) returns sum: dec64

; Add two dec64 numbers together.

; If the two exponents are both zero (which is usually the case for integers)
; we can take the fastest path. Since the exponents are both zero, we can
; simply add the numbers together and check for overflow.

; Clobbers x4 thru x11.

    orr     x5, x0, x1
    ands    xzr, x5, 255
    b.ne    add_begin
    adds    x0, x0, x1
    b.vs    add_overflow
    ret

add_overflow

; The fast add overflowed. This is very uncommon. The exponent is in the bottom
; of x1. x0 contains the scaled coefficient, missing its most significant bit.

    sub     x0, x0, x1              ; undo the addition
    sxtb    x11, w1                 ; x11 is the exponent
    asr     x0, x0, 8
    add     x0, x0, x1, asr 8
    b       new

add_begin

; If the exponents are equal, then we can add fast

    sxtb    x5, w0                  ; x5 is the first exponent
    subs    xzr, x5, -128           ; Make sure the augend is not nan.
    b.eq    return_null
    sxtb    x7, w1                  ; x7 is the second exponent
    bfxil   x0, xzr, 0, 8           ; clear the x0 exponent
    subs    xzr, x5, x7             ; are the exponents equal?
    b.eq    add_fast

; The exponents must be made equal before we can add.

    mov     x10, 10                 ; x10 is 10
    asr     x4, x0, 8               ; x4 is the first coefficient
    asr     x6, x1, 8               ; x6 is the second coefficient

add_slow

; Make sure that the number with the larger exponent is in (x4, x5).
; The other goes in (x6, x7).

    subs    xzr, x7, -128           ; Make sure the addend is not nan.
    b.eq    return_null
    subs    xzr, x5, x7
    b.ge    add_grow
    mov     x8, x4
    mov     x9, x5
    mov     x4, x6
    mov     x5, x7
    mov     x6, x8
    mov     x7, x9

add_grow

; If the exponents are not equal, try growing x4.
; First make sure there is some headroom.

    subs    xzr, x5, x7
    b.eq    add_ready
    asr     x11, x4, 59
    eor     x11, x11, x4, asr 63
    cbnz    x11, add_shrink
    mul     x4, x4, x10
    sub     x5, x5, 1
    b       add_grow

add_shrink

; If the exponents are not equal yet, try shrinking x6.
; Remember in x9 if any digits are lost.

    mov     x9, xzr                 ; x9 is the lost digits

add_shrink_more

    sdiv    x8, x6, x10             ; x8 is x6 / 10
    msub    x11, x8, x10, x6        ; x11 is the lost digit
    orr     x9, x9, x11             ; mix in the lost digit
    mov     x6, x8
    add     x7, x7, 1
    subs    xzr, x5, x7
    b.ne    add_shrink_more

; If digits were lost and x6 has the other sign, then x6 is too close to zero.
; Move it one unit away from zero so that new rounds the sum correctly.

    asr     x8, x4, 63              ; x8 is -1 or 0
    orr     x8, x8, 1               ; x8 is the sign of x4
    mul     x9, x9, x8              ; x9 is negative if the lost digits oppose
    asr     x9, x9, 63              ; x9 is -1 or 0
    and     x9, x9, x8              ; x9 is the adjustment
    sub     x6, x6, x9              ; adjust x6

add_ready

; The exponents are equal. We are ready to add.

    add     x0, x4, x6
    mov     x11, x5
    b       new

add_fast

    adds    x0, x0, x1
    b.vs    add_overflow
    asr     x10, x0, 8
    cbz     x10, return_zero
    ret

; -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

dec64_subtract;(minuend: dec64, subtrahend: dec64) returns difference: dec64

; Subtract two dec64 by negating the subtrahend and adding. The complication
; is that the coeffient -36028797018963968 is not like the other coefficients.

; Negate the subtrahend coefficient without changing the exponent.

    eor     x1, x1, 0xFFFFFFFFFFFFFF00
    adds    x1, x1, 256             ; 2s complement adds 1 after a 'not'
    b.vc    dec64_add               ; if it did not overflow, we can add

; Negating the subtrahend caused an overflow.
; Set things up to jump into the add slow path.

    mov     x10, 10                 ; x10 is 10
    asr     x4, x0, 8               ; x4 is the first coefficient
    sxtb    x5, w0                  ; x5 is the first exponent
    mov     x6, 0x80000000000000
    sxtb    x7, w1                  ; x7 is the second exponent
    subs    xzr, x5, -128           ; make sure the minuend is not nan
    b.ne    add_slow
    b       return_null

; -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

dec64_ceiling;(number: dec64) returns integer: dec64

; Produce the smallest integer that is greater than or equal to the number.
; In the result, the exponent will be greater than or equal to zero unless
; it is nan. Numbers with positive exponents are not modified, even if
; the numbers are outside of the safe integer range.

    mov     x7, 1                   ; x7 is the incrementor (round up)
    b       floor_begin

; -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

dec64_floor;(number: dec64) returns integer: dec64

; Produce the largest integer that is less than or equal to the number. This
; is sometimes called the entier function. In the result, the exponent will
; be greater than or equal to zero unless it is nan. Numbers with positive
; exponents are not modified, even if the numbers are outside of the safe
; integer range.

; Clobbers x4 thru x10.

    mov     x7, -1                  ; x7 is the incrementor (round down)

floor_begin

    asr     x4, x0, 8               ; x4 is the coefficient
    tbnz    x0, 7, floor_fractional
    cbz     x4, return_zero
    ret

floor_fractional

    sxtb    x5, w0                  ; x5 is the exponent
    sub     x5, xzr, x5             ; x5 is abs(exponent)
    subs    xzr, x5, 16             ; is the number super dinky?
    b.gt    floor_dinky
    adr     x10, power
    ldr     x10, [x10, x5 lsl 3]    ; get a power of 10
    sdiv    x0, x4, x10             ; x0 is coefficient / power of 10
    msub    x8, x0, x10, x4         ; x8 is the remainder

; Three things determine if x0 needs to be incremented, decremented,
; or left alone:
;       Is this 'floor' or 'ceiling' (x7)
;       Is the remainder zero (x8)
;       Is the coefficient negative (x4)

floor_inc

    eor     x9, x4, x7              ; if number & incrementor are not same sign
    bic     x7, x7, x9, asr 63      ; then incrementor is zero
    subs    xzr, x8, xzr            ; if the remainder is zero
    csel    x7, xzr, x7, eq         ; then incrementor is zero
    add     x0, x0, x7
    lsl     x0, x0, 8
    ret

floor_dinky

    subs    xzr, x5, 0x80
    b.ge    return_null
    mov     x8, x4
    mov     x0, xzr
    b       floor_inc

; -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

dec64_multiply;(multiplicand: dec64, multiplier: dec64) returns product: dec64

; Multiply two dec64 numbers together.
; If the two exponents are both zero, multiply directly and check for overflow.

; Clobbers x4 thru x11.

    orr     x5, x0, x1
    ands    xzr, x5, 255
    b.ne    multiply_begin
    asr     x6, x1, 8               ; x6 is the second coefficient
    mul     x8, x0, x6              ; x8 is the scaled product
    smulh   x9, x0, x6              ; x9 is the high part of the product
    subs    xzr, x9, x8, asr 63     ; did the product fit in 56 bits?
    b.ne    multiply_begin
    mov     x0, x8
    ret

multiply_begin

    asr     x4, x0, 8               ; x4 is the first coefficient
    sxtb    x5, w0                  ; x5 is the first exponent
    asr     x6, x1, 8               ; x6 is the second coefficient
    sxtb    x7, w1                  ; x7 is the second exponent

    subs    xzr, x5, -128
    csetm   x8, ne                  ; x8 is 0 if first exponent is null
    subs    xzr, x7, -128
    csel    x8, x8, xzr, ne         ; x8 is 0 if either exponent is null
    cbz     x8, multiply_null

    ands    xzr, x4, x4
    csetm   x8, ne                  ; x8 is 0 if first coefficient is 0
    ands    xzr, x6, x6
    csel    x8, x8, xzr, ne         ; x8 is 0 if either coefficient is 0
    cbz     x8, return_zero

    eor     x0, x4, x6              ; x0 is the sign of the result
    ands    xzr, x4, x4
    cneg    x4, x4, mi              ; x4 is abs(first coefficient)
    ands    xzr, x6, x6
    cneg    x6, x6, mi              ; x6 is abs(second coefficient)
    mul     x8, x4, x6              ; x8 is the low part of the product
    umulh   x9, x4, x6              ; x9 is the high part of the product
    add     x11, x5, x7             ; x11 is the new exponent

multiply_size

    cbnz    x9, multiply_reduce     ; is the product too big?
    tbz     x8, 63, multiply_sign   ; does the product fit?

; The product coefficient contains one too many bits. Divide it by 10 and
; increment the exponent.

    mov     x10, 10
    udiv    x8, x8, x10
    add     x11, x11, 1

multiply_sign

    ands    xzr, x0, x0
    cneg    x0, x8, mi              ; x0 is signed product coefficient
    b       new

multiply_reduce

; The product coefficent is in two words (x9, x8). We need to get it down to one
; word. Count the number of leading zero bits to get an estimate of the number
; of excess digits. Then divide.

    clz     x5, x9                  ; x5 is the number of leading zeros
    mov     x4, 69                  ; x4 is 69 (64 + fudge)
    mov     x7, 77                  ; x7 is 77
    sub     x4, x4, x5              ; x4 is number of excess bits
    mul     x4, x4, x7              ; x4 is x5 * 77
    lsr     x4, x4, 8               ; x4 is number of excess digits
    adr     x10, power
    ldr     x6, [x10, x4, lsl 3]    ; x6 is a power of ten
    add     x11, x11, x4            ; pump up the exponent

; x0 is the sign of the product
; x6 is the power of ten
; x9, x8 is the oversized product
; x11 is the exponent

    b       divide_big

multiply_null

    subs    xzr, x0, 0x80
    csel    x4, x0, x4, eq
    subs    xzr, x1, 0x80
    csel    x6, x1, x6, eq
    cbz     x4, return_zero
    cbz     x6, return_zero
    b       return_null

; -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

dec64_multiply_add;(multiplicand: dec64, multiplier: dec64, addend: dec64)
; returns sum: dec64

; Multiply two dec64 numbers together, and add a third to the product. The
; product is not packed, so there is only one rounding, and the product can be
; too big or too small to be a dec64.

; If the three exponents are all zero, multiply and add directly and check for
; overflow.

; Clobbers x1 thru x15.

    orr     x5, x0, x1
    orr     x5, x5, x2
    ands    xzr, x5, 255
    b.ne    multiply_add_begin
    asr     x6, x1, 8               ; x6 is the multiplier coefficient
    mul     x8, x0, x6              ; x8 is the shifted product
    smulh   x9, x0, x6              ; x9 is the high part of the product
    subs    xzr, x9, x8, asr 63     ; did the product fit in 56 bits?
    b.ne    multiply_add_begin
    adds    x8, x8, x2              ; add the shifted coefficients together
    b.vs    multiply_add_begin
    mov     x0, x8
    ret

multiply_add_begin

    asr     x4, x0, 8               ; x4 is the multiplicand coefficient
    sxtb    x5, w0                  ; x5 is the multiplicand exponent
    asr     x6, x1, 8               ; x6 is the multiplier coefficient
    sxtb    x7, w1                  ; x7 is the multiplier exponent
    asr     x10, x2, 8              ; x10 is the addend coefficient
    sxtb    x12, w2                 ; x12 is the addend exponent
    subs    xzr, x12, -128          ; is the addend nan?
    b.eq    return_null
    subs    xzr, x5, -128           ; is the multiplicand nan?
    b.eq    multiply_add_nan
    subs    xzr, x7, -128           ; is the multiplier nan?
    b.eq    multiply_add_nan
    cbz     x4, multiply_add_zero
    cbz     x6, multiply_add_zero

; Multiply. The product is (x9, x8). Its sign is in x0 and its exponent is x11.

    eor     x0, x4, x6              ; x0 is the sign of the product
    ands    xzr, x4, x4
    cneg    x4, x4, mi              ; x4 is abs(multiplicand coefficient)
    ands    xzr, x6, x6
    cneg    x6, x6, mi              ; x6 is abs(multiplier coefficient)
    add     x11, x5, x7             ; x11 is the exponent of the product
    mul     x8, x4, x6              ; x8 is the low part of the product
    umulh   x9, x4, x6              ; x9 is the high part of the product
    cbz     x10, multiply_size      ; if the addend is zero, that is all

; The addend is (x7, x6). Its sign is in x1 and its exponent is x12.

    mov     x1, x10                 ; x1 is the sign of the addend
    ands    xzr, x10, x10
    cneg    x6, x10, mi             ; x6 is the low part of the addend
    mov     x7, xzr                 ; x7 is the high part of the addend
    mov     x15, xzr                ; x15 is the lost digits
    subs    x10, x11, x12           ; x10 is the exponent difference
    b.eq    multiply_add_ready
    b.gt    multiply_add_grow

; Swap them so that the first number has the larger exponent.

    sub     x10, xzr, x10
    mov     x13, x0
    mov     x0, x1
    mov     x1, x13
    mov     x13, x8
    mov     x8, x6
    mov     x6, x13
    mov     x7, x9
    mov     x9, xzr
    mov     x11, x12

multiply_add_grow

; The exponents must be made equal before we can add. We can decrease the first
; exponent if we multiply the first number by a power of ten. Keep it less than
; 2**124. Count the leading zero bits to get the number of digits that can be
; added.

    clz     x4, x9
    clz     x5, x8
    ands    xzr, x9, x9             ; is the high part zero?
    csel    x5, x5, xzr, eq
    add     x4, x4, x5              ; x4 is the number of leading zeros
    sub     x4, x4, 4               ; x4 is the number of bits available
    mov     x5, 77
    mul     x4, x4, x5
    lsr     x4, x4, 8               ; x4 is the number of digits available
    subs    xzr, x4, x10
    csel    x4, x4, x10, lt         ; x4 is the number of digits to scale
    sub     x11, x11, x4            ; decrease the exponent
    sub     x10, x10, x4            ; x10 is the remaining difference
    adr     x13, power              ; x13 is the address of the powers of 10

; If there are more than 19 digits, do it in two steps. The first step produces
; a product that fits in one word.

    subs    x5, x4, 19
    b.le    multiply_add_scale
    ldr     x5, [x13, x5, lsl 3]    ; x5 is the first power of ten
    mul     x8, x8, x5
    mov     x4, 19                  ; the next multiply will be by 1e19

multiply_add_scale

    ldr     x5, [x13, x4, lsl 3]    ; x5 is the power of ten
    mul     x9, x9, x5
    umulh   x4, x8, x5
    mul     x8, x8, x5              ; x8 is the low part
    add     x9, x9, x4              ; x9 is the high part
    cbz     x10, multiply_add_ready ; are the exponents equal?

; There was not enough room to make the exponents equal, so we must also scale
; down the second number, which loses digits. The first number is so much larger
; that the lost digits can only matter to the rounding. The second number
; never has more than 34 digits.

    mov     x4, 36
    subs    xzr, x10, x4
    csel    x10, x10, x4, lt        ; x10 is the number of digits to remove

multiply_add_shrink

; Remove up to 9 digits at a time. The power of ten fits in 32 bits, so this can
; be a long division with 32 bit digits.

    mov     x4, 9
    subs    xzr, x10, x4
    csel    x4, x10, x4, lt         ; x4 is the number of digits to remove now
    sub     x10, x10, x4
    ldr     x5, [x13, x4, lsl 3]    ; x5 is the power of ten
    udiv    x3, x7, x5
    msub    x2, x3, x5, x7          ; x2 is the remainder
    mov     x7, x3                  ; x7 is the high part of the quotient
    lsr     x3, x6, 32
    orr     x3, x3, x2, lsl 32
    udiv    x4, x3, x5              ; x4 is the middle digit of the quotient
    msub    x2, x4, x5, x3
    mov     w3, w6
    orr     x3, x3, x2, lsl 32
    udiv    x6, x3, x5              ; x6 is the low digit of the quotient
    msub    x2, x6, x5, x3
    orr     x6, x6, x4, lsl 32      ; x6 is the low part of the quotient
    orr     x15, x15, x2            ; mix in the lost digits
    cbnz    x10, multiply_add_shrink

multiply_add_ready

; The exponents are equal. If the signs are the same, then add.

    eor     x4, x0, x1
    tbnz    x4, 63, multiply_add_subtract
    adds    x8, x8, x6
    adc     x9, x9, x7
    b       multiply_size

multiply_add_subtract

; The signs are different, so subtract. If digits were lost, then the second
; number is too small. Subtract one more so that new rounds the sum correctly.

    ands    xzr, x15, x15
    cset    x15, ne                 ; x15 is 1 if any digits were lost
    subs    x8, x8, x6
    sbc     x9, x9, x7
    subs    x8, x8, x15
    sbc     x9, x9, xzr
    tbz     x9, 63, multiply_size

; The second number was larger. Negate the difference and use the other sign.

    subs    x8, xzr, x8
    sbc     x9, xzr, x9
    mov     x0, x1
    b       multiply_size

multiply_add_nan

; The multiplicand or the multiplier is nan. The result is nan unless the other
; one is zero.

    subs    xzr, x5, -128           ; is the multiplicand nan?
    csel    x4, x6, x4, eq          ; x4 is the other coefficient
    csel    x5, x7, x5, eq          ; x5 is the other exponent
    subs    xzr, x5, -128           ; are they both nan?
    b.eq    return_null
    cbnz    x4, return_null

multiply_add_zero

; The product is zero, so the sum is the addend.

    cbz     x10, return_zero
    mov     x0, x2
    ret

; -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

dec64_divide;(dividend: dec64, divisor: dec64) returns quotient: dec64

; Divide a dec64 number by another.

; Clobbers x4 thru x11, x13.

    asr     x4, x0, 8               ; x4 is the dividend coefficient
    cbz     x4, divide_zero         ; is the dividend 0?
    sxtb    x5, w0                  ; x5 is the dividend exponent
    asr     x6, x1, 8               ; x6 is the divisor coefficient
    sxtb    x7, w1                  ; x7 is the divisor exponent

; If the divisor is zero, or if either number is nan, the result is null.

    subs    xzr, x5, -128
    csetm   x9, ne                  ; x9 is 0 if dividend exponent is nan
    subs    xzr, x7, -128
    csel    x9, x9, xzr, ne         ; x9 is 0 if divisor exponent is nan
    ands    xzr, x6, x6
    csel    x9, x9, xzr, ne         ; x9 is 0 if divisor coefficient is 0
    cbz     x9, return_null

; There are a couple of interesting special cases.

    subs    xzr, x1, 0x200          ; is the divisor 2?
    b.eq    divide_two
    subs    xzr, x1, 0x100          ; is the divisor 1?
    b.eq    return

; The exponent of the quotient is the difference of the input exponents.

    sub     x11, x5, x7             ; x11 is the quotient exponent

; Save the sign of the quotient. We are mostly using unsigned arithmetic.

    eor     x0, x4, x6              ; x0 is the sign of the quotient

; Make the arguments positive.

    ands    xzr, x4, x4
    cneg    x4, x4, mi              ; x4 is abs(dividend coefficient)
    ands    xzr, x6, x6
    cneg    x6, x6, mi              ; x6 is abs(divisor coefficient)

; This is a floating point divide, so we want to preserve as much information
; in the quotient as possible. To do this, we scale up the dividend by a
; suitable power of ten, reducing the exponent by a corresponding amount. The
; quotient must need more than 55 bits, so that pack rounds it. If it fit, the
; remainder would be lost.

    clz     x5, x4                  ; x5 is leading zeros of dividend
    mov     x9, 64                  ; x9 is 64
    clz     x7, x6                  ; x7 is leading zeros of divisor
    sub     x5, x9, x5              ; x5 is sigbits in dividend
    sub     x7, x9, x7              ; x7 is sigbits in divisor
    add     x8, x7, 60              ; x8 is sigbits needed in dividend
    sub     x8, x8, x5              ; x8 is additional sigbits required

; To convert bits to digits, we multiply by log10/log2 (0.30103), which is almost
; equal to 77/256 (0.30078).

    mov     x10, 77
    mul     x8, x8, x10
    lsr     x8, x8, 8               ; x8 is the number of digits to inflate
    sub     x11, x11, x8            ; subtract the new digits from the exponent

; The number of new digits could be as great as 34, but the ARM64 multiplier can
; only take multipliers as great as 19 digits. So it might be necessary to split
; the multiplication into two parts.

; The optional first part produces a product that fits in one word.

    adr     x9, power               ; x9 is the address of the power of 10 table
    subs    x10, x8, 19             ; is the number of digits more than 19?
    b.le    divide_inflate          ; if not, then a single multiply is needed
    ldr     x10, [x9, x10, lsl 3]   ; x10 is the first power of ten
    mul     x4, x4, x10             ; multiply the dividend by the first part
    mov     x8, 19                  ; the next multiply will be by 1e19

divide_inflate

; Put the inflated dividend in (x9, x8).

    ldr     x10, [x9, x8, lsl 3]    ; load the power of ten
    mul     x8, x4, x10             ; x8 is the low half of the dividend
    umulh   x9, x4, x10             ; x9 is the high half of the dividend

divide_big

; The dividend is in (x9, x8) and the divisor is in x6. The quotient is less
; than 2**64. If the dividend has only one word, then one divide is enough.

    cbnz    x9, divide_wide
    udiv    x7, x8, x6              ; x7 is the quotient

divide_sign

; Correct the sign and get out.

    ands    xzr, x0, x0             ; should it negative?
    cneg    x0, x7, mi              ; correct the sign
    b       new

divide_wide

; The dividend has two words. Divide it by the divisor in two steps, each of
; which produces 32 bits of the quotient. Each step estimates a quotient digit
; with the high half of the divisor, and then corrects the estimate, which can
; be too large by 2. This is Knuth's algorithm D, as in Hacker's Delight divlu.
; First shift the divisor left until its high bit is 1, and the dividend by
; the same amount. The quotient does not change.

    clz     x5, x6                  ; x5 is the shift
    eor     x10, x5, 63             ; x10 is 63 - shift
    lsl     x6, x6, x5              ; x6 is the shifted divisor
    lsl     x9, x9, x5
    lsr     x4, x8, 1
    lsr     x4, x4, x10             ; x4 is the bits that cross the words
    orr     x9, x9, x4              ; x9 is the high dividend, shifted
    lsl     x8, x8, x5              ; x8 is the low dividend, shifted
    lsr     x10, x8, 32             ; x10 is the high digit of the low dividend
    mov     w8, w8                  ; x8 is the low digit of the low dividend
    lsr     x4, x6, 32              ; x4 is the high digit of the divisor
    mov     w5, w6                  ; x5 is the low digit of the divisor

; First digit. x9 is less than the divisor.

    udiv    x2, x9, x4              ; x2 is the estimated quotient digit
    msub    x3, x2, x4, x9          ; x3 is the estimated remainder
    mul     x7, x2, x5
    orr     x13, x10, x3, lsl 32
    subs    xzr, x7, x13
    cset    x7, hi                  ; x7 is 1 if the estimate is too large
    lsr     x13, x2, 32
    orr     x7, x7, x13             ; or if the estimate is 2**32
    sub     x2, x2, x7              ; correct the estimate
    madd    x3, x7, x4, x3          ; and the remainder
    mul     x7, x2, x5
    orr     x13, x10, x3, lsl 32
    subs    xzr, x7, x13
    cset    x7, hi
    lsr     x13, x2, 32
    orr     x7, x7, x13
    lsr     x13, x3, 32             ; if the remainder is 2**32 or more
    ands    xzr, x13, x13           ; then the estimate is good
    csel    x7, xzr, x7, ne
    sub     x2, x2, x7              ; x2 is the high digit of the quotient
    lsl     x9, x9, 32
    orr     x9, x9, x10
    msub    x9, x2, x6, x9          ; x9 is the remainder
    mov     x13, x2                 ; x13 is the high digit of the quotient

; Second digit.

    udiv    x2, x9, x4
    msub    x3, x2, x4, x9
    mul     x7, x2, x5
    orr     x10, x8, x3, lsl 32
    subs    xzr, x7, x10
    cset    x7, hi
    lsr     x10, x2, 32
    orr     x7, x7, x10
    sub     x2, x2, x7
    madd    x3, x7, x4, x3
    mul     x7, x2, x5
    orr     x10, x8, x3, lsl 32
    subs    xzr, x7, x10
    cset    x7, hi
    lsr     x10, x2, 32
    orr     x7, x7, x10
    lsr     x10, x3, 32
    ands    xzr, x10, x10
    csel    x7, xzr, x7, ne
    sub     x2, x2, x7              ; x2 is the low digit of the quotient
    add     x7, x2, x13, lsl 32     ; x7 is the quotient
    b       divide_sign

divide_zero

; If x0 is not 0x80, return zero.

    subs    xzr, x0, 0x80
    b.ne    return_zero
    b       return_null

divide_two

; Divide a dec64 number by two. If it is even, we can do a shift. If it is odd,
; then we decrement the exponent and multiply the coefficient by 5.

    tbnz    x4, 0, divide_two_odd   ; the coefficient is odd
    cbz     x4, return_zero
    lsl     x0, x4, 7
    bfi     x0, x5, 0, 8
    ret

divide_two_odd

; Multiply by 5 and divide by 10.

    sub     x11, x5, 1              ; decrease the exponent
    add     x0, x4, x4, lsl 2       ; x0 is coefficient * 5
    b       new

; -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

dec64_multiply_divide;(multiplicand: dec64, multiplier: dec64, divisor: dec64)
; returns quotient: dec64

; Multiply two dec64 numbers together, and divide the product by a third. The
; product is not packed, so there is only one rounding, and the product can be
; too big or too small to be a dec64.

; Clobbers x2 thru x13.

    asr     x4, x0, 8               ; x4 is the multiplicand coefficient
    sxtb    x5, w0                  ; x5 is the multiplicand exponent
    asr     x6, x1, 8               ; x6 is the multiplier coefficient
    sxtb    x7, w1                  ; x7 is the multiplier exponent
    asr     x10, x2, 8              ; x10 is the divisor coefficient
    sxtb    x12, w2                 ; x12 is the divisor exponent

; If the multiplicand or the multiplier is nan, then the result is the same as
; the result of multiply.

    subs    xzr, x5, -128
    b.eq    multiply_null
    subs    xzr, x7, -128
    b.eq    multiply_null
    cbz     x4, return_zero
    cbz     x6, return_zero
    subs    xzr, x12, -128          ; is the divisor nan?
    b.eq    return_null
    cbz     x10, return_null        ; is the divisor zero?

; The exponent of the result is the sum of the exponents of the multiplicand
; and the multiplier, less the exponent of the divisor.

    add     x11, x5, x7
    sub     x11, x11, x12           ; x11 is the exponent
    eor     x0, x4, x6
    eor     x0, x0, x10             ; x0 is the sign of the result

; Make the coefficients positive and multiply.

    ands    xzr, x4, x4
    cneg    x4, x4, mi              ; x4 is abs(multiplicand coefficient)
    ands    xzr, x6, x6
    cneg    x6, x6, mi              ; x6 is abs(multiplier coefficient)
    mul     x8, x4, x6              ; x8 is the low part of the product
    umulh   x9, x4, x6              ; x9 is the high part of the product
    ands    xzr, x10, x10
    cneg    x6, x10, mi             ; x6 is abs(divisor coefficient)

; We want the quotient to be between 2**56 and 2**63, so that it always needs
; rounding and never overflows. Count the leading zero bits to estimate the
; number of digits to add. The number is negative if there are already too many.

    clz     x4, x9
    clz     x5, x8
    ands    xzr, x9, x9             ; is the high part zero?
    csel    x5, x5, xzr, eq
    add     x4, x4, x5              ; x4 is leading zeros of product
    clz     x5, x6                  ; x5 is leading zeros of divisor
    sub     x4, x4, x5
    sub     x4, x4, 3               ; x4 is the number of bits to add
    mov     x10, 77
    mul     x4, x4, x10
    asr     x4, x4, 8               ; x4 is the number of digits to add
    sub     x11, x11, x4            ; reduce the exponent
    adr     x10, power              ; x10 is the address of the powers of 10
    tbnz    x4, 63, multiply_divide_reduce

; If the number of digits is more than 19, then it is necessary to scale the
; product in two steps. The first step produces a product that fits in one word.

    subs    x5, x4, 19              ; is the number of digits more than 19?
    b.le    multiply_divide_inflate
    ldr     x5, [x10, x5, lsl 3]    ; x5 is the first power of ten
    mul     x8, x8, x5
    mov     x4, 19                  ; the next multiply will be by 1e19

multiply_divide_inflate

; Scale up the product. It fits in two words.

    ldr     x5, [x10, x4, lsl 3]    ; x5 is the power of ten
    mul     x9, x9, x5
    umulh   x4, x8, x5
    mul     x8, x8, x5              ; x8 is the low half of the dividend
    add     x9, x9, x4              ; x9 is the high half of the dividend
    b       divide_big

multiply_divide_reduce

; The quotient would be too big. Scale up the divisor instead. It fits in one
; word because the product is never more than 111 bits.

    sub     x4, xzr, x4             ; x4 is the number of digits to remove
    ldr     x5, [x10, x4, lsl 3]    ; x5 is the power of ten
    mul     x6, x6, x5              ; x6 is the scaled divisor
    b       divide_big

; -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

dec64_integer_divide;(dividend: dec64, divisor: dec64) returns quotient: dec64

; Divide, with a floored integer result. It produces the same result as
;    dec64_floor(dec64_divide(dividend, divisor))

; Clobbers x4, x12. It can also clobber more via dec64_divide and dec64_floor.

; If the exponents are the same, then the coefficients can be divided directly.
; If they are not, or if either number is nan, or if the divisor is -1, which
; could overflow the quotient of the most negative coefficient, then do it the
; hard way.

    eor     x12, x0, x1
    ands    xzr, x12, 255           ; are the exponents the same?
    b.ne    integer_divide_hard
    and     x4, x0, 255
    subs    xzr, x4, 128            ; are the numbers nan?
    b.eq    integer_divide_hard
    asr     x12, x1, 8              ; x12 is the divisor coefficient
    adds    xzr, x12, 1             ; is the divisor coefficient -1?
    b.eq    integer_divide_hard
    asr     x4, x0, 8               ; x4 is the dividend coefficient
    cbz     x4, return_zero
    cbz     x12, return_null        ; divide by zero

    sdiv    x0, x4, x12             ; x0 is the quotient
    msub    x4, x0, x12, x4         ; x4 is the remainder
    cbz     x4, integer_divide_done ; is the quotient exact?
    eor     x12, x4, x12
    add     x0, x0, x12, asr 63     ; floor the quotient if the signs differ

integer_divide_done

    lsl     x0, x0, 8
    ret

integer_divide_hard

    mov     x12, x30                ; save the return address in x12
    bl      dec64_divide
    mov     x30, x12                ; restore the return address
    b       dec64_floor             ; tail call

; -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

dec64_modulo;(dividend: dec64, divisor: dec64) returns modulus: dec64

; Modulo. It produces the same result as
;    dec64_subtract(
;        dividend,
;        dec64_multiply(
;            dec64_floor(
;                dec64_divide(
;                    dividend,
;                    divisor
;                )
;            ),
;            divisor
;        )
;    )

; If the exponents are the same, then the coefficients can be divided directly,
; and the remainder has the same exponent. The product in the formula could be
; too big to be exact. If they are not the same, or if either number is nan,
; then do it the hard way.

    eor     x12, x0, x1
    ands    xzr, x12, 255           ; are the exponents the same?
    b.ne    modulo_hard
    and     x12, x0, 255            ; x12 is the exponent
    subs    xzr, x12, 128           ; are the numbers nan?
    b.eq    modulo_hard
    asr     x4, x0, 8               ; x4 is the dividend coefficient
    cbz     x4, return_zero
    asr     x6, x1, 8               ; x6 is the divisor coefficient
    cbz     x6, return_null
    sdiv    x5, x4, x6
    msub    x4, x5, x6, x4          ; x4 is the remainder
    cbz     x4, return_zero

; If the signs of the divisor and remainder are different, add the divisor to
; the remainder.

    eor     x5, x4, x6
    and     x5, x6, x5, asr 63
    add     x4, x4, x5
    orr     x0, x12, x4, lsl 8
    ret

modulo_hard

    asr     x4, x0, 8               ; x4 is dividend coefficient
    cbz     x4, modulo_zero
    asr     x6, x1, 8               ; x6 is divisor coefficient
    cbz     x6, return_null
    mov     x14, x0                 ; x14 is dividend
    mov     x15, x30                ; x15 is return address
    adr     x30, 8
    b       dec64_integer_divide
    adr     x30, 8
    b       dec64_multiply
    mov     x1, x0
    mov     x0, x14
    mov     x30, x15
    b       dec64_subtract

modulo_zero

    subs    xzr, x0, 0x80
    b.ne    return_zero
    b       return_null

; -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

dec64_signum;(number: dec64) returns signature: dec64

; If the number is nan, the result is nan.
; If the number is less than zero, the result is -1.
; If the number is zero, the result is 0.
; If the number is greater than zero, the result is 1.

    and     x5, x0, 0xFF            ; x5 is the exponent
    subs    xzr, x5, 0x80           ; is it nan?
    b.eq    return_null
    adds    xzr, xzr, x0, asr 8     ; is the coefficient zero?
    cset    x4, ne                  ; x4 is either 1 or 0
    asr     x0, x0, 63              ; x0 is either -1 or 0
    orr     x0, x0, x4              ; x0 is either -1, 0, or 1
    lsl     x0, x0, 8
    ret

; -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

dec64_abs;(number: dec64) returns absolution: dec64

; Find the absolute value of a number. If the number is negative, hand it off
; to dec64_neg. Otherwise, return the number unless it is nan or zero.

    tbnz    x0, 63, dec64_neg
    and     x5, x0, 0xFF            ; x5 is the exponent
    subs    xzr, x5, 0x80           ; is it nan?
    b.eq    return_null
    adds    x4, xzr, x0, asr 8      ; is the coefficient zero?
    csel    x0, x0, x4, ne          ; x0 is either the number or zero
    ret

; -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

dec64_neg;(number: dec64) returns negation: dec64

; Negate a number.

    sxtb    x11, w0                 ; x11 is the exponent
    subs    xzr, x11, -128
    b.eq    return_null
    sub     x0, xzr, x0, asr 8
    b       new

; -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

dec64_normal;(number: dec64) returns normalization: dec64

; Make the exponent as close to zero as possible without losing any signficance.
; Usually normalization is not needed since it does not materially change the
; value of a number.

; Clobbers x4 thru x7.

    sxtb    x5, w0                  ; x5 is the exponent
    tbnz    x0, 7, normal_micro     ; is the exponent negative?
    cbz     x5, return              ; is the number an integer?
    asr     x0, x0, 8               ; x0 is the coefficient
    cbz     x0, return_zero         ; is the coefficient zero?
    mov     x7, 10

normal_grow

; The exponent is greater than zero. If we subtract 1 from the exponent, we must
; multiply the coefficient by 10.

    mul     x4, x0, x7
    asr     x6, x4, 55
    adds    xzr, x6, x6, lsr 63
    b.ne    normal_done
    mov     x0, x4
    subs    x5, x5, 1
    b.gt    normal_grow
    lsl     x0, x0, 8
    ret

normal_micro

; The exponent is negative. Is it nan?

    subs    xzr, x5, -128
    b.eq    return_null
    mov     x7, 10
    asr     x0, x0, 8               ; x0 is the coefficient

normal_shrink

; If we add 1 to the exponent, we must divide the coefficient by 10.

    cbz     x0, return_zero         ; is the coefficient zero?
    sdiv    x4, x0, x7
    mul     x6, x4, x7
    subs    xzr, x6, x0
    b.ne    normal_done
    mov     x0, x4
    adds    x5, x5, 1
    b.mi    normal_shrink

normal_done

    and     x5, x5, 0xFF
    add     x0, x5, x0, lsl 8
    ret

; -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

return

; Return whatever is in x0.

    ret

; -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

return_null

    mov     x0, 0x80
    ret

; -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

return_one

    mov     x0, 256                ; one
    ret

; -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

return_zero

    mov     x0, xzr                 ; zero
    ret

; -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

dec64_is_equal;(comparahend: dec64, comparator: dec64) returns comparison: dec64

; Compare two dec64 numbers.

    subs    xzr, x0, x1             ; this is the trivial case
    b.eq    return_true

; If the comparator is nan, then we pass the problem to dec64_is_nan.

    sxtb    x7, w1                  ; x7 is the second exponent
    subs    xzr, x7, -128
    b.eq    dec64_is_nan

; If the exponents are equal, then the numbers are not.
; If the signs are not equal, or if the comparahend is nan, then the numbers are not.

    sxtb    x5, w0                  ; x5 is the first exponent
    subs    x9, x5, x7              ; x9 is the exponent difference
    b.eq    return_false
    eor     x4, x0, x1
    tbnz    x4, 63, return_false
    subs    xzr, x5, -128
    b.eq    return_false

; Extract the coefficients. If both are zero, then the numbers are equal.

    asr     x4, x0, 8               ; x4 is the first coefficient
    asr     x6, x1, 8               ; x6 is the second coefficient
    orr     x8, x4, x6
    cbz     x8, return_true

; Make both coefficients positive and put the one with the larger exponent in x4.

    ands    xzr, x4, x4
    cneg    x4, x4, mi
    cneg    x6, x6, mi
    ands    xzr, x9, x9
    b.pl    is_equal_scale
    mov     x8, x4
    mov     x4, x6
    mov     x6, x8
    sub     x9, xzr, x9

is_equal_scale

; The maximum coefficient magnitude is 2**55, which is less than 10**17.
; If the exponent difference is 17 or more, then the numbers cannot be equal.

    subs    xzr, x9, 17
    b.ge    return_false
    adr     x10, power
    ldr     x10, [x10, x9, lsl 3]   ; x10 is a power of ten
    umulh   x8, x4, x10             ; x8 is the high extension of the product
    cbnz    x8, return_false
    mul     x4, x4, x10             ; x4 is the scaled coefficient
    subs    xzr, x4, x6
    b.eq    return_true
    b       return_false

; -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

dec64_is_false;(boolean: dec64) returns notation: dec64

; If the boolean is false, the result is true. Otherwise the result is false.

    mov     x4, 0x280               ; x4 is false
    add     x5, x4, 0x100           ; x5 is true
    subs    xzr, x0, x4
    csel    x0, x4, x5, ne
    ret

; -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

dec64_is_integer;(number: dec64) returns comparison: dec64

; If the number contains a non-zero fractional part or if it is nan, return
; false. Otherwise, return true.

    tbz     x0, 7, return_true
    sxtb    x5, w0                  ; x5 is the exponent
    sub     x5, xzr, x5
    subs    xzr, x5, 17
    b.gt    is_integer_tiny
    adr     x7, power
    ldr     x7, [x7, x5, lsl 3]
    asr     x0, x0, 8
    sdiv    x4, x0, x7
    mul     x4, x4, x7
    subs    xzr, x0, x4
    b.eq    return_true
    b       return_false

is_integer_tiny

; The exponent is less than -17. Only zero is an integer, and nan is not.

    subs    xzr, x5, 128            ; is it nan?
    b.eq    return_false
    ands    xzr, x0, 0xFFFFFFFFFFFFFF00     ; is the coefficient zero?
    b.eq    return_true
    b       return_false

; -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

dec64_is_less;(comparahend: dec64, comparator: dec64) returns comparison: dec64

; Compare two dec64 numbers. If the first is less than the second, return true,
; otherwise return false.

; Clobbers x4 thru x11.

; The other 3 comparison functions are easily implemented with dec64_is_less:

;    dec64_is_greater(a, b)          => dec64_is_less(b, a)
;    dec64_is_greater_or_equal(a, b) => dec64_is_false(dec64_is_less(a, b))
;    dec64_is_less_or_equal(a, b)    => dec64_is_false(dec64_is_less(b, a))

; If the exponents are the same, then do a simple compare. nan is not less than
; any number. If the exponents are both nan, then the result must be false
; because nan is not less than nan.

    sxtb    x5, w0                  ; x5 is the first exponent
    sxtb    x7, w1                  ; x7 is the second exponent
    eor     x4, x0, x1              ; x4 is negative if the signs mismatch
    tbnz    x4, 63, less_sign
    subs    x9, x5, x7              ; x9 is the exponent difference
    b.ne    less_hard

    subs    xzr, x0, x1             ; compare the numbers
    b.ge    return_false

    subs    xzr, x5, -128           ; is the first argument nan?
    b.ne    return_true
    b       return_false            ; nan is never less than nan

less_sign

    subs    xzr, x5, -128           ; is the first argument nan?
    b.eq    return_false
    subs    xzr, x7, -128           ; is the second argument nan?
    b.eq    return_true
    tbnz    x0, 63, return_true
    b       return_false

less_hard

    subs    xzr, x5, -128           ; is the first argument nan?
    b.eq    return_false
    subs    xzr, x7, -128           ; is the second argument nan?
    b.eq    return_true
    asr     x6, x1, 8               ; x6 is the second coefficient
    cbz     x6, return_false
    adds    x4, xzr, x0, asr 8      ; x4 is the first coefficient
    b.eq    return_true
    cneg    x4, x4, mi              ; x4 is abs(first coefficient)
    cneg    x6, x6, mi              ; x6 is abs(second coefficient)
    mov     x0, 0x280               ; x0 is false
    lsr     x8, x1, 63              ; x8 is 1 if numbers are negative
    eor     x0, x0, x8, lsl 8       ; flip x0 if the inputs are negative

; Swap and flip if the difference of the exponents is negative.

    ands    xzr, x9, x9
    b.pl    less_hard_scale
    mov     x11, x4
    mov     x4, x6
    mov     x6, x11
    sub     x9, xzr, x9
    eor     x0, x0, 0x100           ; flip x0

less_hard_scale

; The maximum possible coefficient is 36028797018963967. 10**18 is more than
; that. If the exponential difference is large, then the coefficients do not
; matter.

    subs    xzr, x9, 18
    b.ge    return

; Amplify the first coefficient. This makes their exponents the same,
; allowing a simple comparison.

    adr     x10, power
    ldr     x10, [x10, x9 lsl 3]    ; x10 is a power of ten
    umulh   x8, x4, x10             ; x8 is the high extension of the product
    cbnz    x8, return              ; if it overflowed, it can not be less
    mul     x4, x4, x10             ; x4 is the scaled coefficient
    subs    xzr, x4, x6             ; now we can compare
    b.eq    return_false
    b.hi    return
    eor     x0, x0, 0x100           ; flip one more time
    ret

; -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

dec64_is_nan;(number: dec64) returns comparison: dec64

    and     x5, x0, 0xFF
    subs    xzr, x5, 0x80
    cset    x5, eq
    mov     x0, 0x280               ; x0 is false
    add     x0, x0, x5, lsl 8
    ret

; -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

dec64_is_zero;(number: dec64) returns comparison: dec64

    ands    x4, x0, 0xFFFFFFFFFFFFFF00
    cset    x4, eq
    and     x5, x0, 0xFF
    subs    xzr, x5, 0x80
    csel    x4, xzr, x4, eq
    mov     x0, 0x280               ; x0 is false
    add     x0, x0, x4, lsl 8
    ret

; -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

return_false

    mov     x0, 0x280               ; x0 is false
    ret

; -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

return_true

    mov     x0, 0x380               ; x0 is true
    ret

    end
