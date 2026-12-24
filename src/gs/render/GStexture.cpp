#include "gs/render/GStexture.hpp"

#include "gs/GSmem.hpp"
#include "gs/GSrender.hpp"
#include "gs/GSvideo.hpp"

#include <cstring>

#include "common.hpp"

static u32 sTexturePoolCount;
static GStexture *sTexturePool;

// Four rows of the widest screen
static u16 sTileRows[4 * 640];

template <typename T>
static inline void relocate(T **pointer, u32 baseAddr) {
    if (baseAddr && *pointer && (u32)*pointer < 0x80000000) {
        *pointer = (T *)((u32)*pointer + baseAddr);
    }
}

// TODO Names of the functions below that are called fn_ or getXxx
static BOOL fn_8023D008(u16 value) {
    if (value < 2) {
        return FALSE;
    }
    u32 bit;
    for (s32 i = 15; i > 1; i--) {
        bit = 1 << i;
        if (value & bit) {
            return (u16)(value & ~bit) == 0;
        }
    }
    return FALSE;
}

static GStexture *fn_8023D058() {
    GStexture *texture = sTexturePool;
    for (u32 i = 0; i < sTexturePoolCount; i++, texture++) {
        if (!texture->_6) {
            return texture;
        }
    }
    return NULL;
}

static s32 getGXTextureFormat(u32 format, bool isDirect) {
    switch (format) {
        case GS_TF_C4:     return GX_TF_C4;
        case GS_TF_C8:     return GX_TF_C8;
        case GS_TF_C14X2:  return GX_TF_C14X2;
        case GS_TF_I4:     return GX_TF_I4;
        case GS_TF_IA4:    return GX_TF_IA4;
        case GS_TF_I8:     return GX_TF_I8;
        case GS_TF_IA8:    return GX_TF_IA8;
        case GS_TF_RGB565: return GX_TF_RGB565;
        case GS_TF_RGBA8:  return GX_TF_RGBA8;
        case GS_TF_RG5A3:  return GX_TF_RGB5A3;
        case GS_TF_CMPR:   return GX_TF_CMPR;
        case GS_CTF_R4:    return isDirect ? GX_TF_I4 : GX_CTF_R4;
        case GS_CTF_A8:    return isDirect ? GX_TF_I8 : GX_CTF_A8;
        case GS_CTF_R8:    return isDirect ? GX_TF_I8 : GX_CTF_R8;
        case GS_CTF_G8:    return isDirect ? GX_TF_I8 : GX_CTF_G8;
        case GS_CTF_B8:    return isDirect ? GX_TF_I8 : GX_CTF_B8;
        case GS_CTF_Z8:    return isDirect ? GX_TF_I8 : GX_TF_Z8;
        case GS_CTF_Z8M:   return isDirect ? GX_TF_I8 : GX_CTF_Z8M;
        case GS_CTF_Z16:   return isDirect ? GX_TF_IA8 : GX_TF_Z16;
        case GS_CTF_Z24X8: return isDirect ? GX_TF_RGBA8 : GX_TF_Z24X8;
        default:           return -1;
    }
}

// The number of palette entries of a format, or 0
static inline s32 getPaletteSize(u32 format) {
    s32 size = 0;
    switch (format) {
        case GS_TF_C4:    size = 16; break;
        case GS_TF_C8:    size = 256; break;
        case GS_TF_C14X2: size = 1024; break;
    }
    return size;
}

static s32 fn_8023D258(u32 format, bool isDirect) {
    switch (format) {
        case GS_TF_C4:    return GX_TF_C4;
        case GS_TF_C8:    return GX_TF_C8;
        case GS_TF_C14X2: return GX_TF_C14X2;
        default:          return -1;
    }
}

static void fn_8023D29C(GStexture *texture) {
    s32 format;
    GXTlutFmt paletteFormat;
    s32 paletteSize = 0;
    BOOL mipmap = texture->mMipmapCount > 1;
    if (mipmap) {
        if (!fn_8023D008(texture->mWidth)) {
            texture->mMipmapCount = 1;
            mipmap = FALSE;
        }
        if (!fn_8023D008(texture->mHeight)) {
            texture->mMipmapCount = 1;
            mipmap = FALSE;
        }
    }

    if (texture->mTlutData) {
        format = fn_8023D258(texture->mTextureFormat, true);
        switch (texture->mTextureFormat) {
            case GS_TF_C4:    paletteSize = 16; break;
            case GS_TF_C8:    paletteSize = 256; break;
            case GS_TF_C14X2: paletteSize = 1024; break;
        }

        switch (texture->mPaletteFormat) {
            case 1: paletteFormat = GX_TL_IA8; break;
            case 2: paletteFormat = GX_TL_RGB565; break;
            case 3: paletteFormat = GX_TL_RGB5A3; break;
        }

        GXInitTlutObj(&texture->mTlutObj, texture->mTlutData, paletteFormat, paletteSize);
        GXInitTexObjCI(&texture->mTexObj,
                       texture->mMipmaps[0],
                       texture->mWidth,
                       texture->mHeight,
                       (GXCITexFmt)format,
                       GX_CLAMP,
                       GX_CLAMP,
                       mipmap,
                       0);
    } else {
        GXInitTexObj(&texture->mTexObj,
                     texture->mMipmaps[0],
                     texture->mWidth,
                     texture->mHeight,
                     (GXTexFmt)getGXTextureFormat(texture->mTextureFormat, true),
                     GX_CLAMP,
                     GX_CLAMP,
                     mipmap);
    }
}

static void fn_8023D420(GStexture *texture) {
    GXTexWrapMode wrapS;
    switch (texture->mWrapS) {
        case GX_CLAMP: wrapS = GX_CLAMP; break;
        case GX_REPEAT:
            wrapS = GX_REPEAT;
            if (!fn_8023D008(texture->mWidth)) {
                wrapS = GX_CLAMP;
            }
            break;
        case GX_MIRROR:
            wrapS = GX_MIRROR;
            if (!fn_8023D008(texture->mWidth)) {
                wrapS = GX_CLAMP;
            }
            break;
    }

    GXTexWrapMode wrapT;
    switch (texture->mWrapT) {
        case GX_CLAMP: wrapT = GX_CLAMP; break;
        case GX_REPEAT:
            wrapT = GX_REPEAT;
            if (!fn_8023D008(texture->mHeight)) {
                wrapT = GX_CLAMP;
            }
            break;
        case GX_MIRROR:
            wrapT = GX_MIRROR;
            if (!fn_8023D008(texture->mHeight)) {
                wrapT = GX_CLAMP;
            }
            break;
    }

    GXInitTexObjWrapMode(&texture->mTexObj, wrapS, wrapT);
}

static void fn_8023D530(GStexture *texture) {
    GXBool edgeLod = GX_FALSE;
    GXAnisotropy anisotropy = GX_ANISO_1;
    u32 flags = texture->mFilterFlags;
    if (flags & 0x300) {
        if (flags & 0x100) {
            edgeLod = GX_TRUE;
            anisotropy = GX_ANISO_2;
        } else if (flags & 0x200) {
            edgeLod = GX_TRUE;
            anisotropy = GX_ANISO_4;
        }
    }

    GXTexFilter minFilter;
    if (texture->mMipmapCount > 1) {
        switch (flags & ~0x300) {
            case 1:
                if (texture->mMinFilter == 2) {
                    minFilter = GX_LIN_MIP_NEAR;
                } else {
                    minFilter = GX_NEAR_MIP_NEAR;
                }
                break;
            case 2:
                if (texture->mMinFilter == 2) {
                    minFilter = GX_LIN_MIP_LIN;
                } else {
                    minFilter = GX_NEAR_MIP_LIN;
                }
                break;
            case 0:
            default:
                if (texture->mMinFilter == 2) {
                    minFilter = GX_LINEAR;
                } else {
                    minFilter = GX_NEAR;
                }
                break;
        }
    } else {
        minFilter = texture->mMinFilter == 2 ? GX_LINEAR : GX_NEAR;
    }

    if (minFilter != GX_LIN_MIP_LIN) {
        edgeLod = GX_FALSE;
        anisotropy = GX_ANISO_1;
    }

    GXInitTexObjLOD(&texture->mTexObj,
                    minFilter,
                    texture->mMagFilter == 2 ? GX_LINEAR : GX_NEAR,
                    0.f,
                    texture->mMipmapCount - 1,
                    0.f,
                    GX_FALSE,
                    edgeLod,
                    anisotropy);
}

void GStexture::initTexturePool(u32 count) {
    sTexturePoolCount = count;
    sTexturePool = (GStexture *)GSmem::alloc(count * sizeof(*sTexturePool));

    if (sTexturePool) {
        for (u32 i = 0; i < sTexturePoolCount; i++) {
            sTexturePool[i]._6 = false;
        }
    }
}

// Fixes up a texture that was loaded from a file
GStexture *fn_8023D6CC(void *arg0) {
    GStexture *texture = (GStexture *)arg0;
    s32 i;
    for (i = 0; i < texture->mMipmapCount; i++) {
        relocate(&texture->mMipmaps[i], (u32)texture);
    }
    for (i = texture->mMipmapCount; i < GS_TEX_MAX_MIPMAPS; i++) {
        texture->mMipmaps[i] = NULL;
    }
    if (texture->mTlutData) {
        relocate(&texture->mTlutData, (u32)texture);
    }

    fn_8023D29C(texture);
    fn_8023D420(texture);
    fn_8023D530(texture);

    texture->mFlags = (1 << 0);
    texture->_50 = 0;
    texture->_24 = NULL;

    if (texture->mDataSize == 0) {
        u32 size = (u32)(texture->mBitsPerPixel * (texture->mWidth * texture->mHeight)) >> 3;
        for (s32 i = 0; i < texture->mMipmapCount; i++) {
            texture->mDataSize += OSRoundUp32B(size);
            size >>= 2;
        }

        s32 paletteSize = getPaletteSize(texture->mTextureFormat);
        if (paletteSize) {
            switch (texture->mPaletteFormat) {
                case 0: break;
                case 1:
                case 2:
                case 3: texture->mDataSize += (paletteSize * 16) >> 3; break;
            }
        }
    }

    DCStoreRange(texture->mMipmaps[0], texture->mDataSize);
    return texture;
}

GStexture *fn_8023D974(u16 width, u16 height, GStextureFormat format, s32 paletteFormat, u8 levels, bool arg5) {
    if (!width && !height) {
        GSvideo::getInstance()->getRenderDimensions(&width, &height);
    }

    if (width > 1024 || height > 1024 || width < 4 || height < 4) {
        return NULL;
    }

    s32 tileWidth;
    s32 tileHeight;
    switch (format) {
        case GS_TF_C4:
        case GS_TF_I4:
        case GS_CTF_R4:
        case GS_CTF_R8:
        case GS_CTF_G8:
        case GS_CTF_B8:
        case GS_TF_CMPR:
            tileWidth = 8;
            tileHeight = 8;
            break;
        case GS_TF_C8:
        case GS_TF_IA4:
        case GS_TF_I8:
        case GS_CTF_A8:
        case GS_CTF_Z8:
        case GS_CTF_Z8M:
            tileWidth = 4;
            tileHeight = 8;
            break;
        case GS_TF_C14X2:
        case GS_TF_IA8:
        case GS_TF_RGB565:
        case GS_TF_RGBA8:
        case GS_TF_RG5A3:
        case GS_CTF_Z16:
        case GS_CTF_Z24X8:
            tileWidth = 4;
            tileHeight = 4;
            break;
        default: return NULL;
    }
    width = (tileWidth + width - 1) & ~(tileWidth - 1);
    height = (tileHeight + height - 1) & ~(tileHeight - 1);

    u16 mipWidth = width;
    u16 mipHeight = height;
    u8 maxLevels = 0;
    while (mipWidth > 4 && mipHeight > 4 && maxLevels < 7) {
        mipWidth >>= 1;
        mipHeight >>= 1;
        maxLevels++;
    }
    if (levels > maxLevels) {
        levels = maxLevels;
    }
    levels++;

    GStexture *texture = fn_8023D058();
    if (!texture) {
        return NULL;
    }

    s32 paletteSize = 0;
    switch (format) {
        case GS_TF_C4:     paletteSize = 16;
        case GS_TF_I4:
        case GS_CTF_R4:
        case GS_TF_CMPR:   texture->mBitsPerPixel = 4; break;
        case GS_TF_C8:     paletteSize = 256;
        case GS_TF_IA4:
        case GS_TF_I8:
        case GS_CTF_A8:
        case GS_CTF_R8:
        case GS_CTF_G8:
        case GS_CTF_B8:
        case GS_CTF_Z8:
        case GS_CTF_Z8M:   texture->mBitsPerPixel = 8; break;
        case GS_TF_C14X2:  paletteSize = 1024;
        case GS_TF_IA8:
        case GS_TF_RGB565:
        case GS_TF_RG5A3:
        case GS_CTF_Z16:   texture->mBitsPerPixel = 16; break;
        case GS_TF_RGBA8:
        case GS_CTF_Z24X8: texture->mBitsPerPixel = 32; break;
        default:           return NULL;
    }

    u32 size = (u32)(texture->mBitsPerPixel * (width * height)) >> 3;
    texture->mDataSize = 0;
    for (s32 i = 0; i < levels; i++) {
        texture->mDataSize += OSRoundUp32B(size);
        size >>= 2;
    }
    if (paletteSize) {
        switch (paletteFormat) {
            case 1:
            case 2:
            case 3:  texture->mDataSize += (paletteSize * 16) >> 3; break;
            case 0:
            default: return NULL;
        }
    }

    if (arg5) {
        texture->_24 = GSmem::allocFromHeapAligned(gUnkHeap2, texture->mDataSize, 32);
    } else {
        texture->_24 = GSmem::allocFromHeapAligned(gUnkHeap1, texture->mDataSize, 32);
    }
    if (!texture->_24) {
        return NULL;
    }

    texture->mMipmaps[0] = texture->_24;
    DCStoreRange(texture->mMipmaps[0], texture->mDataSize);
    texture->_6 = true;
    texture->mWidth = width;
    texture->mHeight = height;
    texture->mMipmapCount = levels;
    texture->mTextureFormat = format;
    texture->mPaletteFormat = (GStextureFormat)paletteFormat;
    texture->mWrapS = GX_CLAMP;
    texture->mWrapT = GX_CLAMP;
    texture->mMinFilter = GX_NEAR_MIP_NEAR;
    texture->mMagFilter = GX_NEAR_MIP_NEAR;
    texture->mFilterFlags = (levels > 1) ? GX_NEAR_MIP_NEAR : GX_NEAR;
    texture->_50 = 0;
    u32 offset = (u32)(texture->mBitsPerPixel * (width * height)) >> 3;
    for (s32 i = 1; i < GS_TEX_MAX_MIPMAPS; i++) {
        if (i < texture->mMipmapCount) {
            texture->mMipmaps[i] = (void *)((u32)texture->mMipmaps[i - 1] + offset);
            offset >>= 2;
        } else {
            texture->mMipmaps[i] = NULL;
        }
    }

    switch (paletteFormat) {
        case 1:
        case 2:
        case 3:  texture->mTlutData = (void *)((u32)texture->mMipmaps[texture->mMipmapCount - 1] + offset); break;
        default: texture->mTlutData = NULL; break;
    }

    fn_8023D29C(texture);
    fn_8023D420(texture);
    fn_8023D530(texture);
    texture->mFlags = (1 << 0);
    if (arg5) {
        texture->mFlags |= (1 << 1);
    }
    return texture;
}

// Makes a texture of data that the caller owns
BOOL fn_8023DF24(
    GStexture *texture, u16 width, u16 height, void *data, GStextureFormat format, s32 paletteFormat, u8 levels) {
    s32 paletteSize = 0;
    s32 i;
    memset(texture, 0, sizeof(*texture));
    texture->mWidth = width;
    texture->mHeight = height;

    switch (format) {
        case GS_TF_C4:     paletteSize = 16;
        case GS_TF_I4:
        case GS_CTF_R4:
        case GS_TF_CMPR:   texture->mBitsPerPixel = 4; break;
        case GS_TF_C8:     paletteSize = 256;
        case GS_TF_IA4:
        case GS_TF_I8:
        case GS_CTF_A8:
        case GS_CTF_R8:
        case GS_CTF_G8:
        case GS_CTF_B8:
        case GS_CTF_Z8:
        case GS_CTF_Z8M:   texture->mBitsPerPixel = 8; break;
        case GS_TF_C14X2:  paletteSize = 1024;
        case GS_TF_IA8:
        case GS_TF_RGB565:
        case GS_TF_RG5A3:
        case GS_CTF_Z16:   texture->mBitsPerPixel = 16; break;
        case GS_TF_RGBA8:
        case GS_CTF_Z24X8: texture->mBitsPerPixel = 32; break;
        default:           return FALSE;
    }

    levels++;
    texture->mMipmapCount = levels;
    texture->_6 = true;
    texture->mTextureFormat = format;
    texture->mPaletteFormat = (GStextureFormat)paletteFormat;
    texture->mWrapS = GX_CLAMP;
    texture->mWrapT = GX_CLAMP;
    texture->mMinFilter = GX_NEAR_MIP_NEAR;
    texture->mMagFilter = GX_NEAR_MIP_NEAR;
    texture->mFilterFlags = (levels > 1) ? GX_NEAR_MIP_NEAR : GX_NEAR;
    texture->_24 = NULL;
    texture->mMipmaps[0] = data;
    texture->mMipmaps[1] = NULL;
    texture->mTlutData = NULL;
    texture->_50 = 0;

    texture->mDataSize = 0;
    u32 size = (u32)(texture->mBitsPerPixel * (width * height)) >> 3;
    for (i = 0; i < levels; i++) {
        texture->mDataSize += OSRoundUp32B(size);
        size >>= 2;
    }
    if (paletteSize) {
        switch (paletteFormat) {
            case 1:
            case 2:
            case 3:  texture->mDataSize += (paletteSize * 16) >> 3; break;
            case 0:
            default: return FALSE;
        }
    }

    u32 offset = (u32)(texture->mBitsPerPixel * (width * height)) >> 3;
    for (s32 i = 1; i < GS_TEX_MAX_MIPMAPS; i++) {
        if (i < texture->mMipmapCount) {
            texture->mMipmaps[i] = (void *)((u32)texture->mMipmaps[i - 1] + offset);
            offset >>= 2;
        } else {
            texture->mMipmaps[i] = NULL;
        }
    }

    switch (paletteFormat) {
        case 1:
        case 2:
        case 3:  texture->mTlutData = (void *)((u32)texture->mMipmaps[texture->mMipmapCount - 1] + offset); break;
        default: texture->mTlutData = NULL; break;
    }

    fn_8023D29C(texture);
    fn_8023D420(texture);
    fn_8023D530(texture);
    texture->mFlags = (1 << 0);
    DCStoreRange(texture->mMipmaps[0], texture->mDataSize);
    return TRUE;
}

void GStexture::fn_8023E2D0() {
    if (_6) {
        _6 = false;

        if (_24) {
            if (_50) {
                GSrender::sInstance->fn_8023B88C(_50);
                _50 = NULL;
            }

            if ((mFlags & (1 << 1))) {
                GSmem::freeToHeap(gUnkHeap2, _24);
            } else {
                GSmem::freeToHeap(gUnkHeap1, _24);
            }
            _24 = NULL;
            mFlags = 0;
        }
    }
}

void fn_8023E36C(GStexture *texture, GXTexWrapMode wrapS, GXTexWrapMode wrapT) {
    if (texture->mWrapS != wrapS || texture->mWrapT != wrapT) {
        texture->mWrapS = wrapS;
        texture->mWrapT = wrapT;
        fn_8023D420(texture);
        texture->mFlags |= (1 << 0);
    }
}

void fn_8023E3C8(GStexture *texture, GXTexFilter minFilter, GXTexFilter magFilter, s32 flags) {
    if (texture->mMinFilter != minFilter || texture->mMagFilter != magFilter || texture->mFilterFlags != flags) {
        texture->mMinFilter = minFilter;
        texture->mMagFilter = magFilter;
        texture->mFilterFlags = flags;
        fn_8023D530(texture);
        texture->mFlags |= (1 << 0);
    }
}

// The texels of a mipmap, to change them
u8 *fn_8023E434(GStexture *texture, u32 index) {
    if (index >= GS_TEX_MAX_MIPMAPS) {
        return NULL;
    }
    if (texture->_50) {
        GSrender::sInstance->fn_8023B88C(texture->_50);
        texture->_50 = 0;
    }
    return (u8 *)texture->mMipmaps[(u8)index];
}

void *GStexture::getMipmap(u8 index) const {
    if (index >= GS_TEX_MAX_MIPMAPS) {
        return NULL;
    }
    return mMipmaps[index];
}

void GStexture::flush() {
    DCStoreRange(*mMipmaps, mDataSize);
    GSrender::sInstance->setFlag((1 << 1));
}

void *GStexture::getTlut() const {
    return mTlutData;
}

void GStexture::flushTlut() {
    DCStoreRange(*mMipmaps, mDataSize);
    GSrender::sInstance->setFlag((1 << 1));
}

u16 GStexture::getWidth() const {
    return mWidth;
}

u16 GStexture::getHeight() const {
    return mHeight;
}

u8 GStexture::getMipmapLevels() const {
    return mMipmapCount - 1;
}

bool GStexture::isCompatibleFormat(GStextureFormat format) const {
    if (mTextureFormat == format) {
        return true;
    }

    switch (mTextureFormat) {
        case GS_TF_C4:
        case GS_TF_C8:
        case GS_TF_C14X2:
        case GS_TF_CMPR:  return false;
        default:          break;
    }

    switch (format) {
        case GS_TF_C4:
        case GS_TF_C8:
        case GS_TF_C14X2:
        case GS_TF_CMPR:   return false;
        case GS_TF_I4:
        case GS_CTF_R4:    return mBitsPerPixel == 4;
        case GS_TF_IA4:
        case GS_TF_I8:
        case GS_CTF_A8:
        case GS_CTF_R8:
        case GS_CTF_G8:
        case GS_CTF_B8:
        case GS_CTF_Z8:
        case GS_CTF_Z8M:   return mBitsPerPixel == 8;
        case GS_TF_IA8:
        case GS_TF_RGB565:
        case GS_TF_RG5A3:
        case GS_CTF_Z16:   return mBitsPerPixel == 16;
        case GS_TF_RGBA8:
        case GS_CTF_Z24X8: return mBitsPerPixel == 32;
        default:           return false;
    }
}

bool GStexture::setTextureFormat(GStextureFormat format) {
    if (!isCompatibleFormat(format)) {
        return false;
    }
    mTextureFormat = format;
    return true;
}

GStextureFormat GStexture::getTextureFormat() const {
    return mTextureFormat;
}

GStextureFormat GStexture::getPaletteFormat() const {
    return mPaletteFormat;
}

s32 GStexture::getGXTextureFormat(bool isDirect) const {
    return ::getGXTextureFormat(mTextureFormat, isDirect);
}

// Changes the texels from tiles to rows
void fn_8023E6F0(GStexture *texture) {
    if (texture->mTextureFormat != GS_TF_RGB565 && texture->mTextureFormat != GS_TF_RG5A3) {
        return;
    }
    if ((texture->mWidth & 2) || (texture->mHeight & 2)) {
        return;
    }

    u16 *texels = (u16 *)fn_8023E434(texture, 0);
    for (s32 y = 0; y < texture->mHeight; y += 4) {
        u16 *tile = texels + y * texture->mWidth;
        u16 *rows = sTileRows;
        for (s32 x = 0; x < texture->mWidth; x += 4) {
            u16 *row = rows;
            *row++ = *tile++;
            *row++ = *tile++;
            *row++ = *tile++;
            *row++ = *tile++;
            row += texture->mWidth;
            row -= 4;
            *row++ = *tile++;
            *row++ = *tile++;
            *row++ = *tile++;
            *row++ = *tile++;
            row += texture->mWidth;
            row -= 4;
            *row++ = *tile++;
            *row++ = *tile++;
            *row++ = *tile++;
            *row++ = *tile++;
            row += texture->mWidth;
            row -= 4;
            *row++ = *tile++;
            *row++ = *tile++;
            *row++ = *tile++;
            *row++ = *tile++;
            rows += 4;
        }
        memcpy(texels + y * texture->mWidth, sTileRows, texture->mWidth * 4 * sizeof(u16));
    }
    texture->flush();
}

// Changes the texels from rows to tiles
// Appends a 4x4 tile of texels to the row buffer
static inline void readTile(GStexture *texture, u16 *texels, s32 x, s32 y, u16 *&tile) {
    u16 *row = texels + y * texture->mWidth + x;
    *tile++ = *row++;
    *tile++ = *row++;
    *tile++ = *row++;
    *tile++ = *row++;
    row += texture->mWidth;
    row -= 4;
    *tile++ = *row++;
    *tile++ = *row++;
    *tile++ = *row++;
    *tile++ = *row++;
    row += texture->mWidth;
    row -= 4;
    *tile++ = *row++;
    *tile++ = *row++;
    *tile++ = *row++;
    *tile++ = *row++;
    row += texture->mWidth;
    row -= 4;
    *tile++ = *row++;
    *tile++ = *row++;
    *tile++ = *row++;
    *tile++ = *row++;
}

void fn_8023E88C(GStexture *texture) {
    if (texture->mTextureFormat != GS_TF_RGB565 && texture->mTextureFormat != GS_TF_RG5A3) {
        return;
    }
    if ((texture->mWidth & 2) || (texture->mHeight & 2)) {
        return;
    }

    u16 *texels = (u16 *)fn_8023E434(texture, 0);
    for (s32 y = 0; y < texture->mHeight; y += 4) {
        u16 *tile = sTileRows;
        for (s32 x = 0; x < texture->mWidth; x += 4) {
            readTile(texture, texels, x, y, tile);
        }
        memcpy(texels + y * texture->mWidth, sTileRows, texture->mWidth * 4 * sizeof(u16));
    }
    texture->flush();
}
