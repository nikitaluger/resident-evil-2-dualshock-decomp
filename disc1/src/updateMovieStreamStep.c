void func_800333C4(u32 arg0);
void func_8007CE70(s32 arg0, s32 arg1, s32 arg2);
void func_800906C8(void *arg0, s32 arg1);
void DrawSync(s32 arg0);
u32 startMovieStream(u32 arg0);
void func_80032984(void);
void func_8002C324(s32 arg0);
void bgSetMode(u32 arg0, u32 arg1);

extern u8 D_80010AE0;
extern u8 D_80010AE8;
extern s32 gRodemBufPtr[];
extern u8 gMovieId;
extern u16 gVmDispAttribute;
extern u16 gVmDispIsRgb24;
extern u16 D_800D767E;
extern u8 gVmWork[];
extern u8 D_800D7680;
extern u8 D_800D7685;
extern u8 D_800D7686;
extern u16 D_800D7688;

typedef struct {
    s16 v[4];
} S32450Pkt;

/**
 * Advances movie stream playback state. Prepares stream buffers/rectangles, starts the movie stream,
 * and updates movie work flags and step counters based on playback status.
 */
void updateMovieStreamStep(void) {
    S32450Pkt rectA;
    S32450Pkt rectB;
    u8 *movieWork;
    s32 temp_v0;
    s32 var_v0;
    u8 var_v0_2;

    movieWork = gVmWork;
    rectA = *(S32450Pkt *)&D_80010AE0;
    rectB = *(S32450Pkt *)&D_80010AE8;
    if (gVmDispAttribute & 8) {
        func_800333C4(D_800D767E);
        func_8007CE70(0, 0, 1);
        if (gVmDispIsRgb24 == 1) {
            if (gVmDispAttribute & 4) {
                *(s32 *)&rectA.v[2] = 0xF000A0;
                func_800906C8(&rectA, (gRodemBufPtr[0] + 0xF) & ~0xF);
                gRodemBufPtr[0] += 0x12C10;
                func_800906C8(&rectB, (gRodemBufPtr[0] + 0xF) & ~0xF);
                gRodemBufPtr[0] += 0x3C10;
            } else {
                func_800906C8(&rectA, (gRodemBufPtr[0] + 0xF) & ~0xF);
                gRodemBufPtr[0] += 0x25810;
            }
            DrawSync(0);
        }
        if (startMovieStream(gMovieId) != 0) {
            func_80032984();
            movieWork[0x15] = 1;
            movieWork[0x10] = movieWork[0x10] + 2;
            return;
        }
        movieWork[0x15] = 0;
        *(s16 *)(movieWork + 0x18) = 0;
        movieWork[0x10] = movieWork[0x10] + 1;
        return;
    }
    if (D_800D7686 != 0) {
        func_80032984();
        D_800D7680 += 2;
    } else {
        func_800333C4(D_800D767E);
        func_8007CE70(0, 0, 1);
        if (startMovieStream(gMovieId) != 0) {
            func_80032984();
            D_800D7685 = 1;
            D_800D7680 += 2;
        } else {
            D_800D7685 = 0;
            if (gVmDispAttribute & 1) {
                func_8002C324(0);
                bgSetMode(1, 0);
            }
            D_800D7688 = 0;
            D_800D7680 += 1;
        }
    }
}
