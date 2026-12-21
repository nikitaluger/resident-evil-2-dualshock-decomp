/* identical to func_80054634 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/**
 * Executes one script arithmetic/logic operator on a 16-bit variable: op selects add, subtract,
 * multiply, divide, modulo, or bitwise or/and/xor/not/shifts, and operand is the second value.
 * Unsigned ops work on the u16, the signed ops reinterpret it as s16.
 */
void execArithOp(u32 op, u16 *value, s32 operand) {
    switch (op) {
    case 0:
        *value = *value + operand;
        break;
    case 1:
        *value = *value - operand;
        break;
    case 2:
        *value = *(s16 *)value * operand;
        break;
    case 3:
        *value = *(s16 *)value / operand;
        break;
    case 4:
        *value = *(s16 *)value % operand;
        break;
    case 5:
        *value = *value | operand;
        break;
    case 6:
        *value = *value & operand;
        break;
    case 7:
        *value = *value ^ operand;
        break;
    case 8:
        *value = ~*value;
        break;
    case 9:
        *value = *value << operand;
        break;
    case 10:
        *value = (s32)*value >> operand;
        break;
    case 11:
        *value = *(s16 *)value >> operand;
        break;
    }
}
