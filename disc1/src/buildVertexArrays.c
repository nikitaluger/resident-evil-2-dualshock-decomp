typedef struct {
    u16 x;
    u16 y;
    u16 z;
    u16 pad;
} Vertex;

typedef struct {
    Vertex *arr0;
    void *pad04;
    Vertex *arr1;
} VertexSource;

typedef struct {
    u8 pad00[8];
    VertexSource *inner;
} VertexArg;

typedef struct {
    u16 idx;
    u16 pad;
} VertIndex;

typedef struct {
    u8 pad00[2];
    u16 count;
    Vertex *f04;
    Vertex *f08;
    Vertex *f0C;
    Vertex *f10;
    u16 off14[3];
    u16 pad1A;
    Vertex *f1C;
    Vertex *f20;
    Vertex *f24;
    u8 pad28[4];
    u16 off2C[3];
    u16 pad32;
    VertIndex *idx;
} VertexBuffers;

/**
 * Builds the vertex arrays used to draw a set of `count` entries.
 *
 * Seven output arrays are carved out of the caller-supplied buffer (arg3) and
 * stored in arg2: two are filled from the first source array plus a per-set
 * offset, one from the second source array, and the rest are just reserved.
 * Returns the end of the carved buffer.
 */
s32 buildVertexArrays(s32 arg0, VertexArg *arg1, VertexBuffers *arg2, s32 arg3) {
    VertIndex *idx;
    VertexSource *source;
    s32 count;
    u16 *offset;
    Vertex *out;
    s32 n;
    Vertex *dst;
    Vertex *src;

    idx = arg2->idx;
    source = arg1->inner;
    count = arg2->count;
    offset = arg2->off14;
    out = (Vertex *)arg3;
    arg2->f04 = out;
    out += count;
    arg2->f08 = out;
    out += count;
    arg2->f1C = out;
    out += count;
    arg2->f20 = out;
    out += count;
    n = count;
    dst = out;
    arg2->f0C = out;
    out += count;
    src = source->arr0;
    do {
        dst->x = src[idx->idx].x + offset[0];
        dst->y = src[idx->idx].y + offset[1];
        dst->z = src[idx->idx].z + offset[2];
        dst++;
        idx++;
    } while (--n != 0);

    n = count;
    dst = out;
    offset = arg2->off2C;
    arg2->f24 = out;
    out += count;
    src = source->arr0;
    idx = arg2->idx;
    do {
        dst->x = src[idx->idx].x + offset[0];
        dst->y = src[idx->idx].y + offset[1];
        dst->z = src[idx->idx].z + offset[2];
        dst++;
        idx++;
    } while (--n != 0);

    n = count;
    dst = out;
    arg2->f10 = out;
    out += count;
    src = source->arr1;
    idx = arg2->idx;
    do {
        dst->x = src[idx->idx].x;
        dst->y = src[idx->idx].y;
        dst->z = src[idx->idx].z;
        dst++;
        idx++;
    } while (--n != 0);

    return (s32)out;
}
