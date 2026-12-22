/* identical to func_800857A4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct { u32 addr; u32 size; } SPU_MALLOC;
extern s32 gSpuAddrShift;
extern s32 gSpuMemModeUnitMask;
extern s32 gSpuReverbReserveWa;
extern s32 gSpuReverbOffsetAddr;
extern s32 g_spuMemListBlocks;
extern s32 g_spuAllocLastNum;
extern SPU_MALLOC *sSpuMemList;
s32 spuGcMemList();
#define _spu_rev_reserve_wa gSpuReverbReserveWa
#define _spu_rev_offsetaddr gSpuReverbOffsetAddr
#define _spu_mem_mode_plus gSpuAddrShift
#define _spu_mem_mode_unitM gSpuMemModeUnitMask
#define _spu_memList sSpuMemList
#define _spu_AllocBlockNum g_spuMemListBlocks
#define _spu_AllocLastNum g_spuAllocLastNum
#define _spu_gcSPU spuGcMemList
/**
 * Allocates a block from the SPU memory list, reusing a free/split block when possible. Returns the
 * SPU address on success or -1 when no suitable block exists.
 */
s32 spuMalloc(s32 size) {
    int blockIndex;
    int reserveSize;
    int i;

    i = 0;
    blockIndex = -1;
    if (_spu_rev_reserve_wa == 0) {
        reserveSize = 0;
    } else {
        reserveSize = (0x10000 - _spu_rev_offsetaddr) << _spu_mem_mode_plus;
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
            _spu_memList[blockIndex].size - reserveSize >= size) {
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
