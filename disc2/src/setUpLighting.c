/* identical to func_80076F88 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 isqrt(s32);
void setGteLight(s32, s32 *, s8 *);
s32 setGteBackColor(u8, u8, u8);

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Pt3;

typedef struct {
    u8 pad0[0x2C];
    void *pLight;
} Room;

typedef struct {
    u8 pad0;
    u8 Mode[3];
    u8 Col[3][3];
    u8 Ambient[3];
    s16 Pos[3][3];
    u16 Range[3];
} LightCut;

extern Room *gRoomWork;
extern s16 gViewIndex;

/**
 * Sets up the GTE lighting for the current room view from the room's light cuts: for each of the three
 * lights, attenuates the colour by the distance from the given point (point lights) or passes the
 * light through unchanged (directional lights), then applies the ambient colour.
 */
void setUpLighting(Pt3 *pos) {
    s32 vec[3];
    s8 rgb[3];
    LightCut *pLight;
    s32 lightIdx;
    s32 atten;

    pLight = (LightCut *) ((s8 *) gRoomWork->pLight + gViewIndex * 0x28);
    lightIdx = 0;
    do {
        if (pLight->Mode[lightIdx] == 0) {
            vec[0] = (pos->x - pLight->Pos[lightIdx][0]) >> 4;
            vec[1] = (pos->y - pLight->Pos[lightIdx][1]) >> 4;
            vec[2] = (pos->z - pLight->Pos[lightIdx][2]) >> 4;
            atten = (pLight->Range[lightIdx] >> 4) - isqrt(vec[0] * vec[0] + vec[2] * vec[2]);
            if (atten < 0) {
                atten = 0;
            }
            if (pLight->Range[lightIdx] != 0) {
                rgb[0] = pLight->Col[lightIdx][0] * atten / (pLight->Range[lightIdx] >> 4);
                rgb[1] = pLight->Col[lightIdx][1] * atten / (pLight->Range[lightIdx] >> 4);
                rgb[2] = pLight->Col[lightIdx][2] * atten / (pLight->Range[lightIdx] >> 4);
            } else {
                ((s32 *) rgb)[0] = 0;
            }
            setGteLight(lightIdx, vec, rgb);
        } else {
            vec[0] = pLight->Pos[lightIdx][0];
            vec[1] = pLight->Pos[lightIdx][1];
            vec[2] = pLight->Pos[lightIdx][2];
            setGteLight(lightIdx, vec, (s8 *) pLight->Col[lightIdx]);
        }
        lightIdx += 1;
    } while (lightIdx < 3);
    setGteBackColor(pLight->Ambient[0], pLight->Ambient[1], pLight->Ambient[2]);
}
