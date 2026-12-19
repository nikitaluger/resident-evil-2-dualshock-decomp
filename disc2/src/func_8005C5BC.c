/* identical to func_8005C5E4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef int INT;
typedef char CHAR;
#define VOID void
#define SE_3D_NO_LOS 2

typedef struct { LONG vx, vy, vz, pad; } VECTOR;
typedef struct { USHORT left; USHORT right; } SndVolume;
typedef struct REQUEST
{
    CHAR Be_flg;
    CHAR SENo;
    UCHAR Unk_02[2];
    SHORT Vid;
    SHORT Pno;
    SHORT Tno;
    SHORT Not;
    SHORT Fin;
    SHORT Vol;
    SHORT Vor;
    SHORT flg_3D;
    LONG Pos_x;
    LONG Pos_y;
    LONG Pos_z;
} REQUEST;
typedef struct SEENTRY
{
    UCHAR Pri;
    UCHAR Vch;
} SEENTRY;
typedef struct { ULONG dummy[0x10]; } SpuVoiceAttr;

extern REQUEST D_800D4ED0[24];
extern SEENTRY D_800D4C58[24];
extern SndVolume D_800D7550;
extern UCHAR D_800E8720;
#define Entory D_800D4ED0
#define Se_pri D_800D4C58
#define Pan_vol D_800D7550
#define Volume_Se D_800E8720

void func_8005B388(VOID);
void func_8005C948(VECTOR*, INT);
INT func_8007964C(INT);
void func_8007FD80(SHORT, SHORT, SHORT, SHORT, SHORT, SHORT, SHORT);
void func_80080270(UCHAR, SHORT, SHORT, SHORT, SHORT, SHORT, SHORT, SHORT);
void func_800814E8(UCHAR, SHORT*, SHORT*);
void func_80081524(UCHAR, SHORT, SHORT);

VOID func_8005C5BC(VOID)
{
    register ULONG cnt;
    register REQUEST* pR;
    register LONG Status;
    SpuVoiceAttr Attr;
    SHORT Vol_l;
    SHORT Vol_r;

    cnt = 24;
    pR = &Entory[cnt];
    do
    {
        pR--;
        cnt--;
        if (pR->Be_flg)
        {
            if (pR->flg_3D)
            {
                func_8005C948((VECTOR*)&pR->Pos_x, pR->flg_3D);
                if (*(LONG*)&pR->Vid == 1)
                {
                    Pan_vol.left += 10;
                    if (Pan_vol.left > 0x7F)
                    {
                        Pan_vol.left = 0x7F;
                    }
                    Pan_vol.right += 10;
                    if (Pan_vol.right > 0x7F)
                    {
                        Pan_vol.right = 0x7F;
                    }
                }
            }
            else
            {
                Pan_vol.left = pR->Vol;
                Pan_vol.right = pR->Vor;
            }
            if (Volume_Se)
            {
                Pan_vol.left = Pan_vol.left * Volume_Se / 100;
                Pan_vol.right = Pan_vol.right * Volume_Se / 100;
                if (Se_pri[cnt].Vch < 0x10)
                {
                    func_8007FD80(pR->Vid, pR->Pno, pR->Tno, pR->Not, pR->Fin, Pan_vol.left, Pan_vol.right);
                    pR->Be_flg = 0;
                }
                else if (pR->Vid == 2 && pR->SENo == 0)
                {
                    func_800814E8(Se_pri[cnt].Vch, &Vol_l, &Vol_r);
                    Vol_l = Vol_l * 90 / 100;
                    Vol_r = Vol_r * 90 / 100;
                    func_80081524(Se_pri[cnt].Vch, Vol_l, Vol_r);
                    if (++pR->Be_flg == 16)
                    {
                        pR->Be_flg = 0;
                    }
                    Se_pri[cnt].Pri = 0;
                }
                else
                {
                    func_80080270(Se_pri[cnt].Vch, pR->Vid, pR->Pno, pR->Tno, pR->Not, pR->Fin, Pan_vol.left, Pan_vol.right);
                    pR->Be_flg = 0;
                }
            }
            else
            {
                pR->Be_flg = 0;
            }
        }
        if (cnt < 0x16)
        {
            Se_pri[cnt].Pri = 0;
        }
        else
        {
            Status = func_8007964C(1 << cnt);
            if (Status == 3 || Status == 0)
            {
                Se_pri[cnt].Pri = 0;
            }
        }
    } while (cnt);
    func_8005B388();
}
