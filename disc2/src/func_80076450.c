/* identical to func_80076498 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned char UCHAR;
typedef unsigned short USHORT;
typedef signed short SHORT;
typedef unsigned int ULONG;
typedef signed int LONG;
typedef void VOID;

typedef struct MODEL_WORK {
    UCHAR pad[0x74];
} MODEL_WORK;

typedef struct STATUS {
    UCHAR pad0[0x11];
    signed char F_sel_book;
    signed char F_sel_file;
    UCHAR pad1[0x2E - 0x13];
    SHORT Goffset_add;
    UCHAR pad2[0x4E - 0x30];
    SHORT Frame_pos_y;
    UCHAR pad3[0x68 - 0x50];
    MODEL_WORK Fmodel[30];
} STATUS;

extern STATUS D_800D5BA8;
extern LONG D_800AB198[3];
extern LONG D_800AB1A4[3];
extern UCHAR D_800D4B20[];
extern void func_8008DDBC(ULONG x, LONG y);
extern void func_80076C68(LONG* vp, LONG* vr);
extern void func_800765F8(MODEL_WORK* pOm, ULONG type, ULONG no);
extern void func_80017054(MODEL_WORK* pOm, ULONG a, ULONG b, ULONG c);

#define FILE_BOOK_NUM 3
#define FILE_BOOK_FILES 8
#define FILE_BOOK_CENTER_X 114
#define FILE_BOOK_CENTER_Y 70
#define FILE_TAG_NONE 0xFF

VOID func_80076450(VOID)
{
    register ULONG no_00;
    register ULONG no;

    no_00 = FILE_BOOK_NUM;
    func_8008DDBC(FILE_BOOK_CENTER_X, D_800D5BA8.Frame_pos_y + FILE_BOOK_CENTER_Y);
    func_80076C68(D_800AB198, D_800AB1A4);
    D_800AB198[1] = 550 - D_800D5BA8.Goffset_add;
    do
    {
        no_00--;
        func_800765F8(&D_800D5BA8.Fmodel[no_00 * 10], 0, no_00);
        no = FILE_BOOK_FILES;
        do
        {
            no--;
            if (no_00 == D_800D5BA8.F_sel_book && no == D_800D5BA8.F_sel_file)
            {
                func_80017054(&D_800D5BA8.Fmodel[no_00 * 10 + no + 1], 0x17, 0, 489);
            }
            else
            {
                func_80017054(&D_800D5BA8.Fmodel[no_00 * 10 + no + 1], 0x17, 0, 490);
            }
            if (D_800D4B20[no_00 * FILE_BOOK_FILES + no] != FILE_TAG_NONE)
            {
                func_800765F8(&D_800D5BA8.Fmodel[no_00 * 10 + no + 1], 1, no);
            }
        } while (no != 0);
    } while (no_00 != 0);
}
