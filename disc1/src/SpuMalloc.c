typedef struct { u32 addr; u32 size; } SPU_MALLOC;
extern s32 gSpuAddrShift;
extern s32 gSpuMemAlignMask;
extern s32 gSpuReverbState;
extern s32 revWorkAreaStart;
extern s32 gSpuMemCount;
extern s32 gSpuAllocLastNum;
extern SPU_MALLOC *gSpuMemList;
s32 spuGcMemoryList();
#define _spu_rev_reserve_wa gSpuReverbState
#define _spu_rev_offsetaddr revWorkAreaStart
#define _spu_mem_mode_plus gSpuAddrShift
#define _spu_mem_mode_unitM gSpuMemAlignMask
#define _spu_memList gSpuMemList
#define _spu_AllocBlockNum gSpuMemCount
#define _spu_AllocLastNum gSpuAllocLastNum
#define _spu_gcSPU spuGcMemoryList
/**
 * Allocates a block from the SPU memory list, accounting for reserved reverb work area and splitting
 * or reusing free list entries, then returns the SPU address or -1.
 */
s32 SpuMalloc(s32 size) {
    int blockIndex;
    int reservedBytes;
    int i;

    i = 0;
    blockIndex = -1;
    if (_spu_rev_reserve_wa == 0) {
        reservedBytes = 0;
    } else {
        reservedBytes = (0x10000 - _spu_rev_offsetaddr) << _spu_mem_mode_plus;
    }
    size += (size & ~_spu_mem_mode_unitM) ? _spu_mem_mode_unitM : 0;
    size >>= _spu_mem_mode_plus;
    size <<= _spu_mem_mode_plus;
    if (_spu_memList[0].addr & 0x40000000) {
        blockIndex = 0;
    } else {
        _spu_gcSPU();
        for (; i < _spu_AllocBlockNum; i++) {
            if (_spu_memList[i].addr & 0x40000000 ||
                (_spu_memList[i].addr & 0x80000000 &&
                 _spu_memList[i].size >= size)) {
                blockIndex = i;
                break;
            }
        }
    }
    if (blockIndex == -1) {
        return -1;
    }
    if (_spu_memList[blockIndex].addr & 0x40000000) {
        if (blockIndex < _spu_AllocBlockNum &&
            _spu_memList[blockIndex].size - reservedBytes >= size) {
            int next = blockIndex + 1;

            _spu_memList[next].addr =
                (*(volatile int*)&_spu_memList[blockIndex].addr & 0x0FFFFFFF) +
                    size |
                0x40000000;
            _spu_memList[next].size = _spu_memList[blockIndex].size - size;
            _spu_memList[blockIndex].addr &= 0x0FFFFFFF;
            _spu_memList[blockIndex].size = size;
            _spu_AllocLastNum = next;
            _spu_gcSPU();
            return _spu_memList[blockIndex].addr;
        }
    } else {
        if (size < _spu_memList[blockIndex].size &&
            _spu_AllocLastNum < _spu_AllocBlockNum) {
            unsigned _addr = _spu_memList[blockIndex].addr + size;
            unsigned _size = _spu_memList[blockIndex].size - size;
            unsigned swapAddr = _spu_memList[_spu_AllocLastNum].addr;
            unsigned swapSize = _spu_memList[_spu_AllocLastNum].size;

            _spu_memList[_spu_AllocLastNum].addr = _addr | 0x80000000;
            _spu_memList[_spu_AllocLastNum].size = _size;
            _spu_memList[_spu_AllocLastNum + 1].addr = swapAddr;
            _spu_memList[_spu_AllocLastNum + 1].size = swapSize;
            _spu_AllocLastNum++;
        }
        _spu_memList[blockIndex].size = size;
        _spu_memList[blockIndex].addr &= 0x0FFFFFFF;
        _spu_gcSPU();
        return _spu_memList[blockIndex].addr;
    }
    return -1;
}
