typedef struct {
    u16 x;
    u16 y;
    u16 z;
    u16 pad;
} PartVertex;

typedef struct {
    PartVertex *arr0;
    void *pad04;
    PartVertex *arr1;
} PartSource;

typedef struct {
    u8 pad00[8];
    PartSource *source;
} PartModel;

typedef struct {
    u16 idx;
    u16 pad;
} PartVertexIndex;

typedef struct {
    u8 pad00[2];
    u16 count;
    PartVertex *f04;
    PartVertex *f08;
    PartVertex *f0C;
    PartVertex *f10;
    u16 offsetA[3];
    u16 pad1A;
    PartVertex *f1C;
    PartVertex *f20;
    PartVertex *f24;
    u8 pad28[4];
    u16 offsetB[3];
    u16 pad32;
    PartVertexIndex *index;
} PartVertexLayout;

/**
 * Packs per-part vertex arrays into the work buffer at `buffer`: reserves
 * seven arrays of `count` vertices and fills three of them from the part's
 * source vertices (two copies shifted by the layout's per-array offsets, one
 * plain copy).  Returns the first free byte after the arrays so the caller can
 * pack the next set.
 */
s32 buildVertexArrays(s32 actor, PartModel *model, PartVertexLayout *layout, s32 buffer) {
    PartVertexIndex *index;
    PartSource *source;
    s32 count;
    u16 *offset;
    PartVertex *cursor;
    s32 remaining;
    PartVertex *dst;
    PartVertex *src;

    index = layout->index;
    source = model->source;
    count = layout->count;
    offset = layout->offsetA;
    cursor = (PartVertex *)buffer;
    layout->f04 = cursor;
    cursor += count;
    layout->f08 = cursor;
    cursor += count;
    layout->f1C = cursor;
    cursor += count;
    layout->f20 = cursor;
    cursor += count;
    remaining = count;
    dst = cursor;
    layout->f0C = cursor;
    cursor += count;
    src = source->arr0;
    do {
        dst->x = src[index->idx].x + offset[0];
        dst->y = src[index->idx].y + offset[1];
        dst->z = src[index->idx].z + offset[2];
        dst++;
        index++;
    } while (--remaining != 0);

    remaining = count;
    dst = cursor;
    offset = layout->offsetB;
    layout->f24 = cursor;
    cursor += count;
    src = source->arr0;
    index = layout->index;
    do {
        dst->x = src[index->idx].x + offset[0];
        dst->y = src[index->idx].y + offset[1];
        dst->z = src[index->idx].z + offset[2];
        dst++;
        index++;
    } while (--remaining != 0);

    remaining = count;
    dst = cursor;
    layout->f10 = cursor;
    cursor += count;
    src = source->arr1;
    index = layout->index;
    do {
        dst->x = src[index->idx].x;
        dst->y = src[index->idx].y;
        dst->z = src[index->idx].z;
        dst++;
        index++;
    } while (--remaining != 0);

    return (s32)cursor;
}
