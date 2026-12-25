#pragma once

#include "gs/GSmath.hpp"
#include "gs/GSrender.hpp"
#include "gs/render/8023283C.hpp"

#include <revolution/types.h>

// A texture layer of a surface.
struct Unk80213694Layer {
    /* 0x00 */ u8 _unk00[0x4];
    /* 0x04 */ u16 mTexture;
    /* 0x06 */ u8 mMinFilter; // 0: nearest, otherwise linear
    /* 0x07 */ u8 mMagFilter;
    /* 0x08 */ u8 mWrapS;
    /* 0x09 */ u8 mWrapT;
    /* 0x0A */ u8 mMode; // how it is combined with the layers before it
    /* 0x0B */ u8 _B;    // is scaled before it is moved
    /* 0x0C */ f32 mLeft;
    /* 0x10 */ f32 mRight;
    /* 0x14 */ f32 mTop;
    /* 0x18 */ f32 mBottom;
};

struct Unk80213694TextureInfo {
    /* 0x0 */ u8 _unk0[0xE];
    /* 0xE */ u8 _E;
    /* 0xF */ u8 _unkf[0x5];
    /* 0x14 */ u32 mTexture;
};

struct Unk80213694Texture {
    /* 0x0 */ Unk80213694TextureInfo *_0;
    /* 0x4 */ GStexture *mTexture;
};

// The data of a surface, from a file: a grid of points that the functions of this unit deform.
struct Unk80213694Data {
    /* 0x00 */ u8 _unk00[0x4];
    /* 0x04 */ u8 _4; // is drawn
    /* 0x05 */ u8 _5; // tests the depth
    /* 0x06 */ u8 _6; // writes the depth
    /* 0x07 */ u8 _unk07[0x1];
    /* 0x08 */ u8 _8;        // 2, 8, 10: the light changes the alpha instead of the color
    /* 0x09 */ u8 _9;        // kind of light: 1 without y, 2 without x, 3 all
    /* 0x0A */ u16 mColumns; // number of cells, there is one more point
    /* 0x0C */ u16 mRows;
    /* 0x0E */ u16 mPointCount;
    /* 0x10 */ GSvec *mPositions;
    /* 0x14 */ u8 *mColors; // RGBA
    /* 0x18 */ GSvec2 *mTexCoords;
    /* 0x1C */ GSvec *mNormals;
    /* 0x20 */ u8 _unk20[0x6];
    /* 0x26 */ u16 mTexCoordCount;
    /* 0x28 */ Unk80213694Layer *mLayers[4];
    /* 0x38 */ u16 mType; // 30 to 34: the function that deforms the surface
    /* 0x3A */ u8 _unk3a[0x2];
    /* 0x3C */ f32 mWidth;
    /* 0x40 */ f32 mHeight;
    /* 0x44 */ u8 _unk44[0x18];
    /* 0x5C */ f32 _5C; // angles in degrees
    /* 0x60 */ f32 _60;
    /* 0x64 */ f32 _64; // for a cylinder: lengths at its first and last column
    /* 0x68 */ f32 _68;
    /* 0x6C */ u8 _unk6c[0x1];
    /* 0x6D */ u8 _6D; // has a rotation and a translation of its own
    /* 0x6E */ u8 _6E;
    /* 0x6F */ u8 _6F;
    /* 0x70 */ GSvec _70; // translation
    /* 0x7C */ u8 _unk7c[0x18];
    /* 0x94 */ GSvec _94; // axes and angles of two rotations
    /* 0xA0 */ GSvec _A0;
    /* 0xAC */ f32 _AC;
    /* 0xB0 */ f32 _B0;
    /* 0xB4 */ u8 _unkb4[0x14];
    /* 0xC8 */ f32 mDepth;
    /* 0xCC */ u8 _CC; // for a cylinder: 0 and 2 straight, 2 and 3 round
    /* 0xCD */ u8 _CD; // 1: keeps its rotation, 2: turns to the camera around Y, 3: turns to the camera
    /* 0xCE */ u8 _CE;
    /* 0xCF */ u8 _CF;  // a sphere that starts at the pole
    /* 0xD0 */ f32 _D0; // width of the light, for fn_802171F0
    /* 0xD4 */ u8 _unkd4[0x4];
    /* 0xD8 */ u8 _D8; // GXCullMode

    const GSvec *getNormals() const {
        return mNormals;
    }
};

// TODO Name: size of all copies
extern u32 lbl_8063F520;

// A surface.
// size: 0x838
class Unk80213694 {
public:
    /* 0x000 */ Unk80213694Data *_0;
    /* 0x004 */ GSvertexFormat _4;
    /* 0x3D8 */ GSvec *mPositions;
    /* 0x3DC */ u8 *mColors; // RGBA
    /* 0x3E0 */ GSvec2 *mTexCoords[4];
    /* 0x3F0 */ u8 mTevStageCount;
    /* 0x3F1 */ GScolor<u8> mTevColors[4];
    /* 0x404 */ GSmtx mMtx;
    /* 0x434 */ GSdisplayList *mDisplayList;
    /* 0x438 */ void *_438[256]; // two copies of the points for each user

    // TODO Name
    void clearCopies() {
        mPositions = NULL;
        mColors = NULL;
        mTexCoords[0] = NULL;
        mTexCoords[1] = NULL;
        mTexCoords[2] = NULL;
        mTexCoords[3] = NULL;
    }

    // TODO Name; of the two copies of the points for a user
    u32 getCopySize() const {
        return _0->mPointCount * (_0->mTexCoordCount * sizeof(GSvec2) + 16) * 2;
    }

    // TODO Names
    void fn_80213694(const GScolor<u8> &color, u32);
    void fn_802137F4(f32 alpha, BOOL hasAlpha, s32 blend, u32);
    void fn_80214804(f32 alpha, BOOL byRow, const u8 *colors, s32 blend, u32);
    BOOL fn_80214AC4(BOOL hasGrid,
                     const f32 *columns,
                     const f32 *rows,
                     BOOL hasSize,
                     f32 width,
                     f32 height,
                     BOOL hasAngle,
                     f32 angle,
                     f32 angle2,
                     u32 hasScale,
                     const f32 *scales);
    BOOL
    fn_80214B24(BOOL hasGrid, const f32 *columns, const f32 *rows, BOOL hasAngle, f32 angle, BOOL hasZ, const f32 *z);
    BOOL fn_80214D24(BOOL hasGrid,
                     const f32 *columns,
                     const f32 *rows,
                     BOOL hasSize,
                     f32 width,
                     f32 height,
                     BOOL hasAngle,
                     f32 angle,
                     f32 angle2,
                     u32 hasScale,
                     const f32 *scales);
    BOOL fn_802151DC(BOOL hasGrid,
                     const f32 *columns,
                     const f32 *rows,
                     BOOL hasSize,
                     f32 width,
                     f32 height,
                     BOOL hasAngle,
                     f32 angle,
                     f32 angle2,
                     u32 hasScale,
                     const f32 *scales);
    BOOL fn_802159CC(BOOL hasGrid,
                     const f32 *columns,
                     const f32 *rows,
                     BOOL hasSize,
                     f32 width,
                     f32 height,
                     BOOL hasAngle,
                     f32 angle,
                     f32 angle2,
                     u32 hasScale,
                     const f32 *scales);
    BOOL fn_80215FE0(BOOL hasGrid,
                     const f32 *columns,
                     const f32 *rows,
                     BOOL hasSize,
                     f32 width,
                     f32 height,
                     BOOL hasAngle,
                     f32 angle,
                     f32 angle2,
                     u32 hasScale,
                     const f32 *scales);
    BOOL
    fn_802165DC(s32 index, u32 hasColumns, const f32 *columns, const f32 *rows, u32 hasOffsets, const f32 *offsets);
    BOOL fn_802168CC(f32 s, f32 t, s32 index, const GSmtx *mtx, BOOL keep);
    void fn_80217018(f32 distance, const GSmtx *mtx);
    BOOL fn_80217294(f32 distance, const GSmtx *mtx0, const GSmtx *mtx1, const GSmtx *mtx2, BOOL arg4);
    BOOL fn_802177FC(f32 s, f32 t, f32 distance, const GSmtx *mtx0, const GSmtx *mtx1, const GSmtx *mtx2);
    BOOL fn_80218184(u32 arg0, u32 arg1); // the arguments are not used
    void fn_802182B0(GSrender *render, u32 arg1, u32 arg2);
    void fn_8021848C();
    void fn_80218050();
    void fn_802180D4(GSrender *render, u32 arg1, u32 arg2);
    void fn_80218134();
    void fn_8021864C(GSrender *render);
    void fn_802189A4(GSrender *render, const Unk80213694Texture *textures, GStexture *texture0);
    BOOL fn_80219C58(s32 index);
    u32 fn_80219D90(s32 index);
    u32 fn_80219DFC();
    Unk80213694Layer *fn_80219E14(s32 index);
};

BOOL fn_80216D6C(GSmtx *mtx, const GSvec *from, GSvec *to);
BOOL fn_80216ED8(GSmtx *mtx, const GSvec *from, GSvec *to);
