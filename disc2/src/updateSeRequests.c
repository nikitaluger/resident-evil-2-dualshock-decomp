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

extern REQUEST gSeRequest[24];
extern SEENTRY gSeChannel[24];
extern SndVolume g_SePanVolume;
extern UCHAR gSeVolume;
#define Entory gSeRequest
#define Se_pri gSeChannel
#define Pan_vol g_SePanVolume
#define Volume_Se gSeVolume

void updateBgmFadeControl(VOID);
void calcSe3dPanVolume(VECTOR*, INT);
INT getSpuVoiceStatus(INT);
void allocateSvmVoice(SHORT, SHORT, SHORT, SHORT, SHORT, SHORT, SHORT);
void svmKeyOnVoice(UCHAR, SHORT, SHORT, SHORT, SHORT, SHORT, SHORT, SHORT);
void getSpuVoiceVolumeRawChecked(UCHAR, SHORT*, SHORT*);
void svmSetVoiceVolumeRaw(UCHAR, SHORT, SHORT);

/**
 * Services the 24 sound-effect request slots each frame: computes 3D or stereo pan/volume, applies the
 * master SE volume, then allocates a voice or retriggers/fades the effect and clears the request.
 * Finishes by updating the sound driver.
 */
VOID updateSeRequests(VOID)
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
                calcSe3dPanVolume((VECTOR*)&pR->Pos_x, pR->flg_3D);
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
                    allocateSvmVoice(pR->Vid, pR->Pno, pR->Tno, pR->Not, pR->Fin, Pan_vol.left, Pan_vol.right);
                    pR->Be_flg = 0;
                }
                else if (pR->Vid == 2 && pR->SENo == 0)
                {
                    getSpuVoiceVolumeRawChecked(Se_pri[cnt].Vch, &Vol_l, &Vol_r);
                    Vol_l = Vol_l * 90 / 100;
                    Vol_r = Vol_r * 90 / 100;
                    svmSetVoiceVolumeRaw(Se_pri[cnt].Vch, Vol_l, Vol_r);
                    if (++pR->Be_flg == 16)
                    {
                        pR->Be_flg = 0;
                    }
                    Se_pri[cnt].Pri = 0;
                }
                else
                {
                    svmKeyOnVoice(Se_pri[cnt].Vch, pR->Vid, pR->Pno, pR->Tno, pR->Not, pR->Fin, Pan_vol.left, Pan_vol.right);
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
            Status = getSpuVoiceStatus(1 << cnt);
            if (Status == 3 || Status == 0)
            {
                Se_pri[cnt].Pri = 0;
            }
        }
    } while (cnt);
    updateBgmFadeControl();
}
