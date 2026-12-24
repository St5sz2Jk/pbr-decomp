#include "gs/render/8023B9F4.hpp"

#include "common.hpp"

extern GSvertexFormat lbl_804944D4[9];

// The attributes in the order in which the hardware reads them
static s32 sAttrOrder[] = {GX_VA_PNMTXIDX,   GX_VA_TEX0MTXIDX, GX_VA_TEX1MTXIDX, GX_VA_TEX2MTXIDX, GX_VA_TEX3MTXIDX,
                           GX_VA_TEX4MTXIDX, GX_VA_TEX5MTXIDX, GX_VA_TEX6MTXIDX, GX_VA_TEX7MTXIDX, GX_VA_POS,
                           GX_VA_NRM,        GX_VA_NBT,        GX_VA_CLR0,       GX_VA_CLR1,       GX_VA_TEX0,
                           GX_VA_TEX1,       GX_VA_TEX2,       GX_VA_TEX3,       GX_VA_TEX4,       GX_VA_TEX5,
                           GX_VA_TEX6,       GX_VA_TEX7,       GX_VA_NULL};

static u32 sNextVtxFmt;
static GSvertexFormat sSharedFormat;

// Gives out the hardware formats in turn
GXVtxFmt fn_8023B9F4() {
    u32 format = sNextVtxFmt;
    u32 next = format + 1;
    if (next >= GX_MAX_VTXFMT) {
        next = 0;
    }
    sNextVtxFmt = next;
    return (GXVtxFmt)format;
}

// Finds the entry of an attribute
GXVtxAttrFmtList *fn_8023BA10(GXVtxAttrFmtList *list, s32 attr) {
    while (list->attr != GX_VA_NULL) {
        if (list->attr == attr) {
            return list;
        }
        list++;
    }
    return NULL;
}

GXVtxDescList *fn_8023BA34(GXVtxDescList *list, s32 attr) {
    while (list->attr != GX_VA_NULL) {
        if (list->attr == attr) {
            return list;
        }
        list++;
    }
    return NULL;
}

GSvtxAttrArray *fn_8023BA58(GSvtxAttrArray *list, s32 attr) {
    while (list->mAttr != GX_VA_NULL) {
        if (list->mAttr == attr) {
            return list;
        }
        list++;
    }
    return NULL;
}

s32 fn_8023BA7C(s32 attr) {
    for (s32 i = 0; sAttrOrder[i] != GX_VA_NULL; i++) {
        if (attr == sAttrOrder[i]) {
            return i;
        }
    }
    return 0;
}

// Finds the place for a new entry: after the last one that comes before it
GXVtxAttrFmtList *fn_8023BAB8(GXVtxAttrFmtList *list, s32 attr) {
    s32 i = fn_8023BA7C(attr);
    while (i != 0) {
        i--;
        GXVtxAttrFmtList *entry = fn_8023BA10(list, sAttrOrder[i]);
        if (entry) {
            return entry + 1;
        }
    }
    return NULL;
}

GXVtxDescList *fn_8023BB3C(GXVtxDescList *list, s32 attr) {
    s32 i = fn_8023BA7C(attr);
    while (i != 0) {
        i--;
        GXVtxDescList *entry = fn_8023BA34(list, sAttrOrder[i]);
        if (entry) {
            return entry + 1;
        }
    }
    return NULL;
}

GSvtxAttrArray *fn_8023BBC0(GSvtxAttrArray *list, s32 attr) {
    s32 i = fn_8023BA7C(attr);
    while (i != 0) {
        i--;
        GSvtxAttrArray *entry = fn_8023BA58(list, sAttrOrder[i]);
        if (entry) {
            return entry + 1;
        }
    }
    return NULL;
}

// Makes room for a new entry
GXVtxAttrFmtList *fn_8023BC44(GXVtxAttrFmtList *list, s32 attr) {
    GXVtxAttrFmtList *place = fn_8023BAB8(list, attr);
    if (!place) {
        place = list;
    }
    GXVtxAttrFmtList *entry = place;
    while (entry->attr != GX_VA_NULL) {
        entry++;
    }
    for (; entry >= place; entry--) {
        entry[1] = entry[0];
    }
    return place;
}

GXVtxDescList *fn_8023BD70(GXVtxDescList *list, s32 attr) {
    GXVtxDescList *place = fn_8023BB3C(list, attr);
    if (!place) {
        place = list;
    }
    GXVtxDescList *entry = place;
    while (entry->attr != GX_VA_NULL) {
        entry++;
    }
    for (; entry >= place; entry--) {
        entry[1] = entry[0];
    }
    return place;
}

GSvtxAttrArray *fn_8023BE8C(GSvtxAttrArray *list, s32 attr) {
    GSvtxAttrArray *place = fn_8023BBC0(list, attr);
    if (!place) {
        place = list;
    }
    GSvtxAttrArray *entry = place;
    while (entry->mAttr != GX_VA_NULL) {
        entry++;
    }
    for (; entry >= place; entry--) {
        entry[1] = entry[0];
    }
    return place;
}

// Removes an entry
void fn_8023BFE4(GXVtxAttrFmtList *entry) {
    GXVtxAttrFmtList *next = entry + 1;
    while (entry->attr != GX_VA_NULL) {
        *entry++ = *next++;
    }
}

void fn_8023C024(GXVtxDescList *entry) {
    GXVtxDescList *next = entry + 1;
    while (entry->attr != GX_VA_NULL) {
        *entry++ = *next++;
    }
}

void fn_8023C054(GSvtxAttrArray *entry) {
    GSvtxAttrArray *next = entry + 1;
    while (entry->mAttr != GX_VA_NULL) {
        *entry++ = *next++;
    }
}

_UnkClass8023C09C::_UnkClass8023C09C(GSvertexFormat *format) {
    mFormat = format;
    GSvtxAttrArray *dst = mArrays;
    GSvtxAttrArray *src = format->mAttrArrayList;
    for (u32 i = 0; i < GX_VA_MAX_ATTR + 1; i++) {
        *dst = *src;
        src++;
        dst++;
    }
    format->mFlags |= (1 << 4) | (1 << 5);
    format->_1++;
}

void _UnkClass8023C09C::fn_8023C290(GXAttr attr, void *data) {
    GSvtxAttrArray *array = fn_8023BA58(mArrays, attr);
    if (array) {
        array->mBasePtr = data;
        array->mDirty = ((u32)data & 0xC0000000) != 0xC0000000;
    }
}

void _UnkClass8023C09C::fn_8023C2E8() {
    GSvtxAttrArray *dst = mFormat->mAttrArrayList;
    GSvtxAttrArray *src = mArrays;
    while (dst->mAttr != GX_VA_NULL) {
        dst->mBasePtr = src->mBasePtr;
        dst->mSize = src->mSize;
        dst->mStride = src->mStride;
        dst->mDirty = src->mDirty;
        src++;
        dst++;
    }
    mFormat->mFlags |= (1 << 2);
}

_UnkClass8023C09C::~_UnkClass8023C09C() {
    mFormat->_1--;
    if (mFormat->_1 == 0) {
        mFormat->mFlags &= ~(1 << 5);
        mFormat->mFlags &= ~(1 << 4);
    }
}

// Finds out if some attribute is read from an array
void GSvertexFormat::fn_8023C3C0() {
    for (u8 i = 0; i < GX_VA_MAX_ATTR + 1; i++) {
        GXVtxDescList *desc = &mVtxDescList[i];
        if (desc->attr == GX_VA_NULL) {
            return;
        }
        if (desc->type == GX_INDEX8 || desc->type == GX_INDEX16) {
            mFlags |= (1 << 3);
            return;
        }
    }
}

// Counts the colors and the texture coordinates
void GSvertexFormat::fn_8023C47C() {
    _3 = _2 = 0;
    mFlags &= ~(1 << 3);
    for (u8 i = 0; i < 2; i++) {
        if (!fn_8023BA10(mVtxAttrFmtList, GX_VA_CLR0 + i)) {
            break;
        }
        _2++;
    }
    for (u8 i = 0; i < 8; i++) {
        if (!fn_8023BA10(mVtxAttrFmtList, GX_VA_TEX0 + i)) {
            break;
        }
        _3++;
    }
    fn_8023C3C0();
}

void GSvertexFormat::fn_8023C534(GXCompCnt posCount,
                                 GXCompType posType,
                                 bool hasNormal,
                                 GXCompCnt normalCount,
                                 s32 colorCount,
                                 GXCompType colorType,
                                 s32 texCoordCount,
                                 GXCompCnt texCoordCompCount,
                                 GXCompType texCoordType) {
    GXVtxAttrFmtList *format = mVtxAttrFmtList;
    GXVtxDescList *desc = mVtxDescList;

    format->attr = GX_VA_POS;
    format->cnt = posCount;
    format->type = posType;
    format->frac = 0;
    format++;
    desc->attr = GX_VA_POS;
    desc->type = GX_DIRECT;
    desc++;

    if (hasNormal == true) {
        switch (normalCount) {
            case GX_NRM_XYZ:
                format->attr = GX_VA_NRM;
                format->cnt = GX_NRM_XYZ;
                desc->attr = GX_VA_NRM;
                break;
            case GX_NRM_NBT:
                format->attr = GX_VA_NBT;
                format->cnt = GX_NRM_NBT;
                desc->attr = GX_VA_NBT;
                break;
        }
        format->type = GX_F32;
        format->frac = 0;
        format++;
        desc->type = GX_DIRECT;
        desc++;
    }

    s32 i;
    for (i = 0; i < colorCount; i++) {
        switch (colorType) {
            case GX_RGB565:
            case GX_RGB8:   format->cnt = GX_CLR_RGB; break;
            case GX_RGBX8:
            case GX_RGBA4:
            case GX_RGBA6:
            case GX_RGBA8:  format->cnt = GX_CLR_RGBA; break;
        }
        format->attr = (GXAttr)(GX_VA_CLR0 + i);
        format->type = colorType;
        format->frac = 0;
        format++;
        desc->attr = (GXAttr)(GX_VA_CLR0 + i);
        desc->type = GX_DIRECT;
        desc++;
    }

    for (i = 0; i < texCoordCount; i++) {
        format->attr = (GXAttr)(GX_VA_TEX0 + i);
        format->cnt = texCoordCompCount;
        format->type = texCoordType;
        format->frac = 0;
        format++;
        desc->attr = (GXAttr)(GX_VA_TEX0 + i);
        desc->type = GX_DIRECT;
        desc++;
    }

    format->attr = GX_VA_NULL;
    desc->attr = GX_VA_NULL;
    mAttrArrayList[0].mAttr = GX_VA_NULL;
    _2 = colorCount;
    _3 = texCoordCount;
    mFlags |= (1 << 1) | (1 << 2);
}

GSvertexFormat::GSvertexFormat(GXCompCnt posCount,
                               GXCompType posType,
                               bool hasNormal,
                               GXCompCnt normalCount,
                               s32 colorCount,
                               GXCompType colorType,
                               s32 texCoordCount,
                               GXCompCnt texCoordCompCount,
                               GXCompType texCoordType)
    : mFlags(),
      _1(),
      _2(),
      _3(),
      mVtxFmt() {
    fn_8023C8B4();
    fn_8023C534(posCount,
                posType,
                hasNormal,
                normalCount,
                colorCount,
                colorType,
                texCoordCount,
                texCoordCompCount,
                texCoordType);
}

void GSvertexFormat::fn_8023C8B4() {
    if ((mFlags & (1 << 0))) {
        fn_8023CA6C();
    }
    mVtxFmt = fn_8023B9F4();
    mFlags |= (1 << 0);
    fn_8023C908();
}

// Empties the lists
void GSvertexFormat::fn_8023C908() {
    for (u32 i = 0; i < ARRAY_LENGTH(mVtxAttrFmtList); i++) {
        mVtxAttrFmtList[i].attr = GX_VA_NULL;
    }
    for (u32 i = 0; i < ARRAY_LENGTH(mVtxDescList); i++) {
        mVtxDescList[i].attr = GX_VA_NULL;
    }
    for (u32 i = 0; i < ARRAY_LENGTH(mAttrArrayList); i++) {
        mAttrArrayList[i].mAttr = GX_VA_NULL;
    }
    mFlags |= (1 << 1) | (1 << 2);
}

void GSvertexFormat::fn_8023CA6C() {
    if (this == &sSharedFormat) {
        return;
    }
    if ((mFlags & (1 << 0))) {
        mFlags = 0;
        if (GSrender::sInstance) {
            GSrender::sInstance->fn_80239D84(this);
        }
    }
}

bool fn_8023CAA8(GSvertexFormat *vtxFmt, GXAttr attr) {
    return fn_8023BA34(vtxFmt->mVtxDescList, attr) != NULL;
}

// Adds an attribute, or replaces it
void GSvertexFormat::fn_8023CAD8(s32 attr, u8 compCount, u8 compType, u8 frac) {
    fn_8023CB74(attr);

    GXVtxDescList *desc = fn_8023BD70(mVtxDescList, attr);
    desc->attr = (GXAttr)attr;
    desc->type = GX_DIRECT;

    switch (attr) {
        case GX_VA_PNMTXIDX:
        case GX_VA_TEX0MTXIDX:
        case GX_VA_TEX1MTXIDX:
        case GX_VA_TEX2MTXIDX:
        case GX_VA_TEX3MTXIDX:
        case GX_VA_TEX4MTXIDX:
        case GX_VA_TEX5MTXIDX:
        case GX_VA_TEX6MTXIDX:
        case GX_VA_TEX7MTXIDX: break;
        default:               {
            GXVtxAttrFmtList *format = fn_8023BC44(mVtxAttrFmtList, attr);
            format->attr = (GXAttr)attr;
            format->cnt = (GXCompCnt)compCount;
            format->type = (GXCompType)compType;
            format->frac = frac;
            break;
        }
    }

    fn_8023C47C();
    mFlags |= (1 << 1) | (1 << 2);
}

// Removes an attribute
void GSvertexFormat::fn_8023CB74(s32 attr) {
    bool changed = false;

    GXVtxDescList *desc = fn_8023BA34(mVtxDescList, attr);
    if (desc) {
        fn_8023C024(desc);
        changed = true;
    }

    switch (attr) {
        case GX_VA_PNMTXIDX:
        case GX_VA_TEX0MTXIDX:
        case GX_VA_TEX1MTXIDX:
        case GX_VA_TEX2MTXIDX:
        case GX_VA_TEX3MTXIDX:
        case GX_VA_TEX4MTXIDX:
        case GX_VA_TEX5MTXIDX:
        case GX_VA_TEX6MTXIDX:
        case GX_VA_TEX7MTXIDX: break;
        default:               {
            GXVtxAttrFmtList *format = fn_8023BA10(mVtxAttrFmtList, attr);
            if (format) {
                fn_8023BFE4(format);
                changed = true;
            }
            GSvtxAttrArray *array = fn_8023BA58(mAttrArrayList, attr);
            if (array) {
                fn_8023C054(array);
                changed = true;
            }
            break;
        }
    }

    if (changed == true) {
        fn_8023C47C();
        mFlags |= (1 << 1) | (1 << 2);
    }
}

// Sets the array of an attribute
void GSvertexFormat::fn_8023CC30(s32 attr, u8 type, void *data, u8 stride, u32 size) {
    fn_8023BA34(mVtxDescList, attr)->type = (GXAttrType)type;

    GSvtxAttrArray *array = fn_8023BA58(mAttrArrayList, attr);
    if (!array) {
        array = fn_8023BE8C(mAttrArrayList, attr);
    }
    array->mAttr = attr;
    if (data == (void *)-1) {
        data = NULL;
    }
    array->mBasePtr = data;
    array->mStride = stride;
    array->mSize = size;
    if (data) {
        array->mDirty = ((u32)data & 0xC0000000) != 0xC0000000;
    } else {
        array->mDirty = false;
    }
    mFlags |= (1 << 2) | (1 << 3);
}

// Returns the size of a vertex in a display list
u16 GSvertexFormat::fn_8023CCFC() {
    u16 size = 0;
    u16 count;
    GXVtxAttrFmtList *format = mVtxAttrFmtList;
    GXVtxDescList *desc = mVtxDescList;
    while (desc->attr != GX_VA_NULL) {
        switch (desc->type) {
            case GX_DIRECT:
                switch (format->attr) {
                    case GX_VA_PNMTXIDX: size++; break;
                    case GX_VA_POS:
                        if (format->cnt == GX_POS_XY) {
                            count = 2;
                        } else if (format->cnt == GX_POS_XYZ) {
                            count = 3;
                        }
                        switch (format->type) {
                            case GX_U8:
                            case GX_S8:  size += count; break;
                            case GX_U16:
                            case GX_S16: size += count * 2; break;
                            case GX_F32: size += count * 4; break;
                        }
                        break;
                    case GX_VA_NRM:
                        if (format->cnt == GX_NRM_XYZ) {
                            count = 3;
                        }
                        switch (format->type) {
                            case GX_S8:  size += count; break;
                            case GX_S16: size += count * 2; break;
                            case GX_F32: size += count * 4; break;
                        }
                        break;
                    case GX_VA_CLR0:
                    case GX_VA_CLR1:
                        switch (format->type) {
                            case GX_RGB565:
                            case GX_RGBA4:  size += 2; break;
                            case GX_RGB8:
                            case GX_RGBA6:  size += 3; break;
                            case GX_RGBX8:
                            case GX_RGBA8:  size += 4; break;
                        }
                        break;
                    case GX_VA_TEX0:
                    case GX_VA_TEX1:
                    case GX_VA_TEX2:
                    case GX_VA_TEX3:
                    case GX_VA_TEX4:
                    case GX_VA_TEX5:
                    case GX_VA_TEX6:
                    case GX_VA_TEX7:
                        if (format->cnt == GX_TEX_S) {
                            count = 1;
                        } else if (format->cnt == GX_TEX_ST) {
                            count = 2;
                        }
                        switch (format->type) {
                            case GX_U8:
                            case GX_S8:  size += count; break;
                            case GX_U16:
                            case GX_S16: size += count * 2; break;
                            case GX_F32: size += count * 4; break;
                        }
                        break;
                    case GX_VA_NBT: break;
                }
                break;
            case GX_INDEX8:  size++; break;
            case GX_INDEX16: size += 2; break;
        }
        format++;
        desc++;
    }
    return size;
}

GSvertexFormat *fn_8023CF1C(u32 index) {
    return &lbl_804944D4[index];
}

GSvertexFormat *fn_8023CF30(GXCompCnt posCount,
                            GXCompType posType,
                            bool hasNormal,
                            GXCompCnt normalCount,
                            s32 colorCount,
                            GXCompType colorType,
                            s32 texCoordCount,
                            GXCompCnt texCoordCompCount,
                            GXCompType texCoordType) {
    sSharedFormat.fn_8023C534(posCount,
                              posType,
                              hasNormal,
                              normalCount,
                              colorCount,
                              colorType,
                              texCoordCount,
                              texCoordCompCount,
                              texCoordType);
    return &sSharedFormat;
}
