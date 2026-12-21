/**
 * Applies one script parameter to an enemy's work block: paramId selects the
 * field (0x00-0x2B) and value is stored there. The ids reach the AI state
 * bytes, position/facing, animation and collision data, the SCE flags and
 * free words. Called by the SCE command handlers sceWorkSetParamCmd/sceWorkSetVar.
 */
void sceWorkSetParam(SceWorkView *work, u32 paramId, s32 value) {
    if (paramId < 0x2C) {
        switch (paramId) {
        case 0x00: work->beFlgLow = value; break;
        case 0x01: work->beFlgHigh = value; break;
        case 0x02: work->routine0 = value; break;
        case 0x03: work->routine1 = value; break;
        case 0x04: work->routine2 = value; break;
        case 0x05: work->routine3 = value; break;
        case 0x06: work->id = value; break;
        case 0x07: work->type = value; break;
        case 0x08: work->atObjNo = value; break;
        case 0x09: work->atSceNo = value; break;
        case 0x0A: work->attribute = value; break;
        case 0x0B: work->posX = value; break;
        case 0x0C: work->posY = value; break;
        case 0x0D: work->posZ = value; break;
        case 0x0E: work->cdirX = value; break;
        case 0x0F: work->cdirY = value; break;
        case 0x10: work->cdirZ = value; break;
        case 0x11: work->nFloor = value; break;
        case 0x12: work->statusFlg = value; break;
        case 0x13: work->ground = value; break;
        case 0x14: work->destX = value; break;
        case 0x15: work->destZ = value; break;
        case 0x16: work->sceFlg = value; break;
        case 0x17: work->sceFree0 = value; break;
        case 0x18: work->sceFree1 = value; break;
        case 0x19: work->sceFree2 = value; break;
        case 0x1A: work->sceFree3 = value; break;
        case 0x1B: work->spdX.byte = value; break;
        case 0x1C: work->spdX.half = value; break;
        case 0x1D: work->spdY = value; break;
        case 0x1E: work->spdZ = value; break;
        case 0x1F: work->hokanFlg = value; break;
        case 0x20: work->atd0OfsX = value; break;
        case 0x21: work->atd0OfsY = value; break;
        case 0x22: work->atd0OfsZ = value; break;
        case 0x23: work->atd0AtW = value; break;
        case 0x24: work->atd0AtH = value; break;
        case 0x25: work->atd0AtD = value; break;
        case 0x26: work->parts0PosY = value; break;
        case 0x27: work->scaOldX = value; break;
        case 0x28: work->scaOldZ = value; break;
        case 0x29: work->free218 = value; break;
        case 0x2A: work->free21A = value; break;
        case 0x2B: work->unk1D3 = value; break;
        }
    }
}
