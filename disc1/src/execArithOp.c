/**
 * Applies one arithmetic or bitwise operation selected by op to the 16-bit value pointed to by pValue,
 * with operand as the second operand: add, subtract, multiply, divide, modulo, or/and/xor, complement,
 * and left/arithmetic-right shifts.
 */
void execArithOp(u32 op, u16 *pValue, s32 operand) {
    switch (op) {
    case 0:
        *pValue = *pValue + operand;
        break;
    case 1:
        *pValue = *pValue - operand;
        break;
    case 2:
        *pValue = *(s16 *)pValue * operand;
        break;
    case 3:
        *pValue = *(s16 *)pValue / operand;
        break;
    case 4:
        *pValue = *(s16 *)pValue % operand;
        break;
    case 5:
        *pValue = *pValue | operand;
        break;
    case 6:
        *pValue = *pValue & operand;
        break;
    case 7:
        *pValue = *pValue ^ operand;
        break;
    case 8:
        *pValue = ~*pValue;
        break;
    case 9:
        *pValue = *pValue << operand;
        break;
    case 10:
        *pValue = (s32)*pValue >> operand;
        break;
    case 11:
        *pValue = *(s16 *)pValue >> operand;
        break;
    }
}
