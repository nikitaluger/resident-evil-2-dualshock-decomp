/* identical to func_80019628 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u16 x;
    u16 y;
    u16 z;
    u16 pad;
} S19628Vert;

typedef struct {
    S19628Vert *arr0;
    void *pad04;
    S19628Vert *arr1;
} S19628Inner;

typedef struct {
    u8 pad00[8];
    S19628Inner *inner;
} S19628Arg1;

typedef struct {
    u16 idx;
    u16 pad;
} S19628Idx;

typedef struct {
    u8 pad00[2];
    u16 count;
    S19628Vert *f04;
    S19628Vert *f08;
    S19628Vert *f0C;
    S19628Vert *f10;
    u16 off14[3];
    u16 pad1A;
    S19628Vert *f1C;
    S19628Vert *f20;
    S19628Vert *f24;
    u8 pad28[4];
    u16 off2C[3];
    u16 pad32;
    S19628Idx *idx;
} S19628Arg2;

s32 func_80019628(s32 arg0, S19628Arg1 *arg1, S19628Arg2 *arg2, s32 arg3) {
    S19628Idx *idx;
    S19628Inner *inner;
    s32 count;
    u16 *off;
    S19628Vert *cursor;
    s32 n;
    S19628Vert *dst;
    S19628Vert *src;

    idx = arg2->idx;
    inner = arg1->inner;
    count = arg2->count;
    off = arg2->off14;
    cursor = (S19628Vert *)arg3;
    arg2->f04 = cursor;
    cursor += count;
    arg2->f08 = cursor;
    cursor += count;
    arg2->f1C = cursor;
    cursor += count;
    arg2->f20 = cursor;
    cursor += count;
    n = count;
    dst = cursor;
    arg2->f0C = cursor;
    cursor += count;
    src = inner->arr0;
    do {
        dst->x = src[idx->idx].x + off[0];
        dst->y = src[idx->idx].y + off[1];
        dst->z = src[idx->idx].z + off[2];
        dst++;
        idx++;
    } while (--n != 0);

    n = count;
    dst = cursor;
    off = arg2->off2C;
    arg2->f24 = cursor;
    cursor += count;
    src = inner->arr0;
    idx = arg2->idx;
    do {
        dst->x = src[idx->idx].x + off[0];
        dst->y = src[idx->idx].y + off[1];
        dst->z = src[idx->idx].z + off[2];
        dst++;
        idx++;
    } while (--n != 0);

    n = count;
    dst = cursor;
    arg2->f10 = cursor;
    cursor += count;
    src = inner->arr1;
    idx = arg2->idx;
    do {
        dst->x = src[idx->idx].x;
        dst->y = src[idx->idx].y;
        dst->z = src[idx->idx].z;
        dst++;
        idx++;
    } while (--n != 0);

    return (s32)cursor;
}
