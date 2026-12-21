s32 SquareRoot0(s32);
void setLightMatrices(s32, s32 *, s8 *);
s32 Set_back_color(u8, u8, u8);

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} POSITION;

typedef struct {
    u8 pad0[0x2C];
    void *pLight;
} ROOM_HEADER;

typedef struct {
    u8 Mag;
    u8 Mode[3];
    u8 Col[3][3];
    u8 Ambient[3];
    s16 Pos[3][3];
    u16 Range[3];
} LIGHT_CUT_DATA;

extern ROOM_HEADER *gCurrentRoom;
extern s16 gCutNo;

/**
 * Sets GTE lighting matrices for a world position using the current room cut's light data.
 * Computes point-light attenuation from XZ distance for mode 0 lights, uses fixed direction/color
 * for other modes, then applies ambient back color.
 */
void Gte_light(POSITION *pos) {
    s32 dir[3];
    s8 col[3];
    LIGHT_CUT_DATA *pLight;
    s32 i;
    s32 atten;

    pLight = (LIGHT_CUT_DATA *) ((s8 *) gCurrentRoom->pLight + gCutNo * 0x28);
    i = 0;
    do {
        if (pLight->Mode[i] == 0) {
            dir[0] = (pos->x - pLight->Pos[i][0]) >> 4;
            dir[1] = (pos->y - pLight->Pos[i][1]) >> 4;
            dir[2] = (pos->z - pLight->Pos[i][2]) >> 4;
            atten = (pLight->Range[i] >> 4) - SquareRoot0(dir[0] * dir[0] + dir[2] * dir[2]);
            if (atten < 0) {
                atten = 0;
            }
            if (pLight->Range[i] != 0) {
                col[0] = pLight->Col[i][0] * atten / (pLight->Range[i] >> 4);
                col[1] = pLight->Col[i][1] * atten / (pLight->Range[i] >> 4);
                col[2] = pLight->Col[i][2] * atten / (pLight->Range[i] >> 4);
            } else {
                ((s32 *) col)[0] = 0;
            }
            setLightMatrices(i, dir, col);
        } else {
            dir[0] = pLight->Pos[i][0];
            dir[1] = pLight->Pos[i][1];
            dir[2] = pLight->Pos[i][2];
            setLightMatrices(i, dir, (s8 *) pLight->Col[i]);
        }
        i += 1;
    } while (i < 3);
    Set_back_color(pLight->Ambient[0], pLight->Ambient[1], pLight->Ambient[2]);
}
