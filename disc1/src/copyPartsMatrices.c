/**
 * Copies the 0x20-byte matrix M of seven parts onto their paired parts in the
 * 0xAC-byte parts array reached through pWork+0x198: 8->17, 12->18, 13->15,
 * 14->19, 9->20, 10->21 and 11->22 (the pairs listed by gEnemyPartPairIdx/A9). The
 * array base is re-read before each pair, and the very last word is stored
 * through a volatile pointer.
 */
void copyPartsMatrices(void *pWork) {
    u8 *pBase = (u8 *)pWork;
    s32 *pParts;
    s32 w0, w1, w2, w3;

    pParts = *(s32 **)(pBase + 0x198);
    w0 = pParts[0x578/4]; w1 = pParts[0x57C/4]; w2 = pParts[0x580/4]; w3 = pParts[0x584/4];
    pParts[0xB84/4] = w0; pParts[0xB88/4] = w1; pParts[0xB8C/4] = w2; pParts[0xB90/4] = w3;
    { s32 *__f; do { __f = pParts; } while (0); pParts = __f; }
    w0 = pParts[0x588/4]; w1 = pParts[0x58C/4]; w2 = pParts[0x590/4]; w3 = pParts[0x594/4];
    pParts[0xB94/4] = w0; pParts[0xB98/4] = w1; pParts[0xB9C/4] = w2; pParts[0xBA0/4] = w3;

    pParts = *(s32 **)(pBase + 0x198);
    w0 = pParts[0x828/4]; w1 = pParts[0x82C/4]; w2 = pParts[0x830/4]; w3 = pParts[0x834/4];
    pParts[0xC30/4] = w0; pParts[0xC34/4] = w1; pParts[0xC38/4] = w2; pParts[0xC3C/4] = w3;
    { s32 *__f; do { __f = pParts; } while (0); pParts = __f; }
    w0 = pParts[0x838/4]; w1 = pParts[0x83C/4]; w2 = pParts[0x840/4]; w3 = pParts[0x844/4];
    pParts[0xC40/4] = w0; pParts[0xC44/4] = w1; pParts[0xC48/4] = w2; pParts[0xC4C/4] = w3;

    pParts = *(s32 **)(pBase + 0x198);
    w0 = pParts[0x8D4/4]; w1 = pParts[0x8D8/4]; w2 = pParts[0x8DC/4]; w3 = pParts[0x8E0/4];
    pParts[0xA2C/4] = w0; pParts[0xA30/4] = w1; pParts[0xA34/4] = w2; pParts[0xA38/4] = w3;
    { s32 *__f; do { __f = pParts; } while (0); pParts = __f; }
    w0 = pParts[0x8E4/4]; w1 = pParts[0x8E8/4]; w2 = pParts[0x8EC/4]; w3 = pParts[0x8F0/4];
    pParts[0xA3C/4] = w0; pParts[0xA40/4] = w1; pParts[0xA44/4] = w2; pParts[0xA48/4] = w3;

    pParts = *(s32 **)(pBase + 0x198);
    w0 = pParts[0x980/4]; w1 = pParts[0x984/4]; w2 = pParts[0x988/4]; w3 = pParts[0x98C/4];
    pParts[0xCDC/4] = w0; pParts[0xCE0/4] = w1; pParts[0xCE4/4] = w2; pParts[0xCE8/4] = w3;
    { s32 *__f; do { __f = pParts; } while (0); pParts = __f; }
    w0 = pParts[0x990/4]; w1 = pParts[0x994/4]; w2 = pParts[0x998/4]; w3 = pParts[0x99C/4];
    pParts[0xCEC/4] = w0; pParts[0xCF0/4] = w1; pParts[0xCF4/4] = w2; pParts[0xCF8/4] = w3;

    pParts = *(s32 **)(pBase + 0x198);
    w0 = pParts[0x624/4]; w1 = pParts[0x628/4]; w2 = pParts[0x62C/4]; w3 = pParts[0x630/4];
    pParts[0xD88/4] = w0; pParts[0xD8C/4] = w1; pParts[0xD90/4] = w2; pParts[0xD94/4] = w3;
    { s32 *__f; do { __f = pParts; } while (0); pParts = __f; }
    w0 = pParts[0x634/4]; w1 = pParts[0x638/4]; w2 = pParts[0x63C/4]; w3 = pParts[0x640/4];
    pParts[0xD98/4] = w0; pParts[0xD9C/4] = w1; pParts[0xDA0/4] = w2; pParts[0xDA4/4] = w3;

    pParts = *(s32 **)(pBase + 0x198);
    w0 = pParts[0x6D0/4]; w1 = pParts[0x6D4/4]; w2 = pParts[0x6D8/4]; w3 = pParts[0x6DC/4];
    pParts[0xE34/4] = w0; pParts[0xE38/4] = w1; pParts[0xE3C/4] = w2; pParts[0xE40/4] = w3;
    { s32 *__f; do { __f = pParts; } while (0); pParts = __f; }
    w0 = pParts[0x6E0/4]; w1 = pParts[0x6E4/4]; w2 = pParts[0x6E8/4]; w3 = pParts[0x6EC/4];
    pParts[0xE44/4] = w0; pParts[0xE48/4] = w1; pParts[0xE4C/4] = w2; pParts[0xE50/4] = w3;

    { s32 x0, x1, x2, x3;
    pParts = *(s32 **)(pBase + 0x198);
    x0 = pParts[0x77C/4]; x1 = pParts[0x780/4]; x2 = pParts[0x784/4]; x3 = pParts[0x788/4];
    pParts[0xEE0/4] = x0; pParts[0xEE4/4] = x1; pParts[0xEE8/4] = x2; pParts[0xEEC/4] = x3;
    { s32 *__f; do { __f = pParts; } while (0); pParts = __f; }
    x0 = pParts[0x78C/4]; x1 = pParts[0x790/4]; x2 = pParts[0x794/4]; x3 = pParts[0x798/4];
    pParts[0xEF0/4] = x0; pParts[0xEF4/4] = x1; pParts[0xEF8/4] = x2; ((volatile s32 *)pParts)[0xEFC/4] = x3;
    }
}
