/* identical to func_8001FECC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char Routine0;
    unsigned char Routine1;
    unsigned char pad2[0x19];
    signed char Padd0;
    unsigned char pad1C[2];
    unsigned char Type;
    unsigned char pad1F[0x42 - 0x1F];
    short Padd1;
} ESP_WORK;

extern ESP_WORK *D_800DCB88;

int func_80015FE8(void);
void func_8001DD2C(void);

void func_8001FECC(void) {
    func_8001DD2C();
    if (D_800DCB88->Type == 4) {
        D_800DCB88->Padd0 = 2;
        D_800DCB88->Padd1 = (short) (func_80015FE8() % 8 + 2);
    } else {
        D_800DCB88->Padd0 = 3;
        D_800DCB88->Padd1 = (short) ((func_80015FE8() % 6) * 50 + 700);
    }
}
