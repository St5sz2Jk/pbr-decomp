#include ".unsorted/80213694.hpp"

#include "gs/GSmath.hpp"
#include "gs/GSmem.hpp"
#include "gs/GSrender.hpp"
#include "main.hpp"

#include <math.h>
#include <string.h>

#include "common.hpp"

// the identity
extern GSmtx lbl_804932B0;

// TODO Name: gives all points the same color
void Unk80213694::fn_80213694(const GXColor &color, u32) {
    s32 x;
    s32 y;
    s32 columns;
    s32 rows;
    u8 *dst = mColors;
    if (dst == NULL) {
        return;
    }
    columns = _0->mColumns + 1;
    rows = _0->mRows + 1;
    for (y = 0; y < rows; y++) {
        for (x = 0; x < columns; x++) {
            dst[0] = color.r;
            dst[1] = color.g;
            dst[2] = color.b;
            dst[3] = color.a;
            dst += 4;
        }
    }
}

// TODO Name: sets the colors of the points to those of the data with another alpha
void Unk80213694::fn_802137F4(f32 alpha, BOOL hasAlpha, s32 blend, u32) {
    s32 x;
    s32 y;
    s32 columns;
    s32 rows;
    const u8 *src;
    u8 *dst = mColors;
    if (dst == NULL) {
        return;
    }
    columns = _0->mColumns + 1;
    rows = _0->mRows + 1;
    src = _0->mColors;
    if (!hasAlpha) {
        if (blend != 5) {
            u8 value = 255.0f * alpha;
            for (y = 0; y < rows; y++) {
                for (x = 0; x < columns; x++) {
                    dst[0] = src[0];
                    dst[1] = src[1];
                    dst[2] = src[2];
                    dst[3] = value;
                    src += 4;
                    dst += 4;
                }
            }
        } else {
            for (y = 0; y < rows; y++) {
                for (x = 0; x < columns; x++) {
                    *dst++ = *src++ * alpha;
                    *dst++ = *src++ * alpha;
                    *dst++ = *src++ * alpha;
                    *dst++ = 255;
                    src++;
                }
            }
        }
    } else {
        if (blend != 5) {
            for (y = 0; y < rows; y++) {
                for (x = 0; x < columns; x++) {
                    dst[0] = *src++;
                    dst[1] = *src++;
                    dst[2] = *src++;
                    const u8 a = *src++ * alpha;
                    dst[3] = a;
                    dst += 4;
                }
            }
        } else {
            for (y = 0; y < rows; y++) {
                for (x = 0; x < columns; x++) {
                    const u8 r = src[0];
                    const u8 g = src[1];
                    const u8 b = src[2];
                    const u8 a = src[3];
                    *dst++ = r * (a / 255.0f * alpha);
                    *dst++ = g * (a / 255.0f * alpha);
                    *dst++ = b * (a / 255.0f * alpha);
                    *dst++ = a;
                    src += 4;
                }
            }
        }
    }
}

// TODO Name: sets the colors of the points, one for each row or for each column
void Unk80213694::fn_80214804(f32 alpha, BOOL byRow, const u8 *colors, s32 blend, u32) {
    s32 columns;
    s32 rows;
    u8 *dst = mColors;
    if (dst == NULL) {
        return;
    }
    columns = _0->mColumns + 1;
    rows = _0->mRows + 1;
    if (blend == 2 || blend == 4) {
        const u8 *rowColor;
        const u8 *columnColor;
        s32 x;
        s32 y;
        rowColor = colors;
        for (y = 0; y < rows; y++) {
            columnColor = colors;
            for (x = 0; x < columns; x++) {
                if (!byRow) {
                    dst[0] = columnColor[0];
                    dst[1] = columnColor[1];
                    dst[2] = columnColor[2];
                    dst[3] = alpha * columnColor[3];
                    dst += 4;
                } else {
                    dst[0] = rowColor[0];
                    dst[1] = rowColor[1];
                    dst[2] = rowColor[2];
                    dst[3] = alpha * rowColor[3];
                    dst += 4;
                }
                columnColor += 4;
            }
            rowColor += 4;
        }
    } else {
        const u8 *rowColor;
        const u8 *columnColor;
        s32 x;
        s32 y;
        rowColor = colors;
        for (y = 0; y < rows; y++) {
            columnColor = colors;
            for (x = 0; x < columns; x++) {
                if (!byRow) {
                    dst[0] = alpha * (columnColor[0] * (columnColor[3] / 255.0f));
                    dst[1] = alpha * (columnColor[1] * (columnColor[3] / 255.0f));
                    dst[2] = alpha * (columnColor[2] * (columnColor[3] / 255.0f));
                    dst[3] = columnColor[3];
                    dst += 4;
                } else {
                    dst[0] = alpha * (rowColor[0] * (rowColor[3] / 255.0f));
                    dst[1] = alpha * (rowColor[1] * (rowColor[3] / 255.0f));
                    dst[2] = alpha * (rowColor[2] * (rowColor[3] / 255.0f));
                    dst[3] = rowColor[3];
                    dst += 4;
                }
                columnColor += 4;
            }
            rowColor += 4;
        }
    }
}

// TODO Name: deforms the surface
BOOL Unk80213694::fn_80214AC4(BOOL hasGrid,
                              const f32 *columns,
                              const f32 *rows,
                              BOOL hasSize,
                              f32 width,
                              f32 height,
                              BOOL hasAngle,
                              f32 angle,
                              f32 angle2,
                              u32 hasScale,
                              const f32 *scales) {
    switch (_0->mType) {
        case 30: return fn_80214B24(hasGrid, columns, rows, hasAngle, angle, hasScale, scales);
        case 31:
            return fn_80214D24(hasGrid,
                               columns,
                               rows,
                               hasSize,
                               width,
                               height,
                               hasAngle,
                               angle,
                               angle2,
                               hasScale,
                               scales);
        case 32:
            return fn_802151DC(hasGrid,
                               columns,
                               rows,
                               hasSize,
                               width,
                               height,
                               hasAngle,
                               angle,
                               angle2,
                               hasScale,
                               scales);
        case 33:
            return fn_802159CC(hasGrid,
                               columns,
                               rows,
                               hasSize,
                               width,
                               height,
                               hasAngle,
                               angle,
                               angle2,
                               hasScale,
                               scales);
        case 34:
            return fn_80215FE0(hasGrid,
                               columns,
                               rows,
                               hasSize,
                               width,
                               height,
                               hasAngle,
                               angle,
                               angle2,
                               hasScale,
                               scales);
    }
    return FALSE;
}

// TODO Name: a flat surface, which can be slanted
BOOL Unk80213694::fn_80214B24(
    BOOL hasGrid, const f32 *columns, const f32 *rows, BOOL hasAngle, f32 angle, BOOL hasZ, const f32 *z) {
    s32 x;
    f32 v;
    f32 degrees;
    s32 y;
    f32 u;
    s32 columnCount;
    s32 rowCount;
    f32 width;
    GSvec *dst = mPositions;
    if (dst == NULL) {
        return FALSE;
    }
    Unk80213694Data *data = _0;
    columnCount = data->mColumns + 1;
    rowCount = data->mRows + 1;
    width = data->mWidth;
    f32 height = data->mHeight;
    f32 left = 0.5f * -width;
    f32 top = 0.5f * -height;
    f32 slant = 0.0f;
    degrees = hasAngle ? angle : _0->_5C;
    if (fabsf(degrees) > EPSILON) {
        f32 slope = tan(0.017453292f * degrees);
        slant = data->mHeight * slope;
    }
    for (y = 0; y < rowCount; y++) {
        f32 depth = hasZ ? *z : 0.0f;
        v = hasGrid ? *rows : (f32)y / (f32)(rowCount - 1);
        for (x = 0; x < columnCount; x++) {
            u = hasGrid ? *(columns + x) : (f32)x / (f32)(columnCount - 1);
            dst->x = left + width * u + slant * v;
            dst->y = top + height * v;
            dst->z = depth;
            dst++;
        }
        z++;
        rows++;
    }
    return TRUE;
}

// Wraps an angle to -pi to pi.
static inline f32 wrapAngle(f32 x) {
    if (x > 3.1415927f) {
        x -= 6.2831855f * (s32)(x / 6.2831855f);
        if (x > 3.1415927f) {
            x -= 6.2831855f;
        }
    } else if (x < -3.1415927f) {
        x -= 6.2831855f * (s32)(x / 6.2831855f);
        if (x < -3.1415927f) {
            x += 6.2831855f;
        }
    }
    return x;
}

static inline f32 fastAbs(f32 x) {
    *(u32 *)&x &= 0x7FFFFFFF;
    return x;
}

// Sine and cosine from their series.
static inline void fastSinCos(f32 x, f32 *sine, f32 *cosine) {
    f32 y;
    x = wrapAngle(x);
    if (x < -1.5707964f) {
        y = -3.1415927f - x;
    } else if (x <= 1.5707964f) {
        y = x;
    } else {
        y = 3.1415927f - x;
    }
    y = 2.0f * y;
    f32 sq = y * y;
    *sine = y * (0.5f + sq * (-1.0f / 48.0f + sq * (1.0f / 3840.0f + sq * (-1.0f / 645120.0f))));
    *cosine = 1.0f + sq * (-1.0f / 8.0f + sq * (1.0f / 384.0f + sq * (-1.0f / 46080.0f)));
    if (fastAbs(x) > 1.5707964f) {
        *cosine = -*cosine;
    }
}

// TODO Name: a part of a disc or a cone
BOOL Unk80213694::fn_80214D24(BOOL hasGrid,
                              const f32 *columns,
                              const f32 *rows,
                              BOOL hasSize,
                              f32 width,
                              f32 height,
                              BOOL hasAngle,
                              f32 angle,
                              f32 angle2,
                              u32 hasScale,
                              const f32 *scales) {
    f32 start;
    f32 depth;
    Unk80213694Data *data;
    f32 arc;
    f32 radius;
    s32 x;
    f32 rad;
    f32 degrees;
    f32 u;
    s32 y;
    f32 cosine;
    f32 scale;
    s32 columnCount;
    s32 rowCount;
    f32 sine;
    GSvec *dst = mPositions;
    if (dst == NULL) {
        return FALSE;
    }
    data = _0;
    columnCount = data->mColumns + 1;
    rowCount = data->mRows + 1;
    degrees = hasAngle ? angle : _0->_5C;
    if (degrees < EPSILON) {
        degrees = 0.0f;
    }
    if (degrees > 360.0f) {
        degrees = 360.0f;
    }
    start = degrees < EPSILON ? 0.0f : 0.5f * (360.0f - degrees);
    start += 90.0f;
    start *= 0.017453292f;
    arc = degrees;
    arc *= 0.017453292f;
    if (!hasSize) {
        width = data->mWidth;
        height = data->mHeight;
    }
    f32 difference = width - height;
    depth = data->mDepth;
    for (y = 0; y < rowCount; y++) {
        if (hasScale == TRUE) {
            scale = 1.0f + scales[y];
        }
        f32 v = hasGrid ? rows[y] : (f32)y / (f32)(rowCount - 1);
        for (x = 0; x < columnCount; x++) {
            u = hasGrid ? columns[x] : (f32)x / (f32)(columnCount - 1);
            rad = start + arc * u;
            radius = height + difference * v;
            if (hasScale == TRUE) {
                radius *= scale;
            }
            if (x == 0 || x == columnCount - 1) {
                sine = sin(rad);
                cosine = cos(rad);
            } else {
                fastSinCos(rad, &sine, &cosine);
            }
            dst->x = radius * cosine;
            dst->y = radius * sine;
            dst->z = depth * v;
            dst++;
        }
    }
    return TRUE;
}

// TODO Name: a part of a cylinder or a cone, which can bulge
static inline f32 lerp(f32 a, f32 b, f32 t) {
    return a * (1.0f - t) + b * t;
}

BOOL Unk80213694::fn_802151DC(BOOL hasGrid,
                              const f32 *columns,
                              const f32 *rows,
                              BOOL hasSize,
                              f32 width,
                              f32 height,
                              BOOL hasAngle,
                              f32 angle,
                              f32 angle2,
                              u32 hasScale,
                              const f32 *scales) {
    f32 difference;
    f32 cosine;
    f32 sq;
    f32 radius;
    s32 x;
    f32 slant;
    s32 y;
    f32 v;
    f32 depth;
    f32 rad;
    f32 degrees2;
    f32 firstLength;
    f32 side;
    s32 columnCount;
    f32 t;
    f32 scale;
    f32 degrees;
    u16 cellCount;
    s32 rowCount;
    f32 sine;
    GSvec *dst = mPositions;
    if (dst == NULL) {
        return FALSE;
    }
    Unk80213694Data *data = _0;
    cellCount = data->mColumns;
    columnCount = cellCount + 1;
    rowCount = data->mRows + 1;
    GSvec *normals = NULL;
    if (!hasSize) {
        width = data->mWidth;
        height = data->mHeight;
    }
    if (hasAngle) {
        normals = data->mNormals;
        degrees = angle;
        degrees2 = angle2;
    } else {
        degrees = data->_5C;
        degrees2 = data->_60;
    }
    depth = data->mDepth;
    firstLength = data->_64;
    f32 lastLength = data->_68;
    f32 start = 0.017453292f * degrees;
    f32 arc = 0.017453292f * (degrees2 - degrees);
    difference = height - width;
    slant = safe_sqrt(depth * depth + difference * difference);
    f32 bulge = 0.25f * (depth * depth);
    f32 inset = 1.0f - 2.0f / (f32)cellCount;
    bool isStraight = data->_CC % 2 == 0;
    bool isRound = data->_CC >= 2;
    for (y = 0; y < rowCount; y++) {
        if (hasScale == TRUE) {
            scale = 1.0f + *scales;
        }
        v = hasGrid ? *rows : (f32)y / (f32)(rowCount - 1);
        for (x = 0; x < columnCount; x++) {
            f32 u = hasGrid ? columns[x] : (f32)x / (f32)(columnCount - 1);
            rad = start + arc * u;
            f32 length = lerp(firstLength, lastLength, u);
            if (isStraight == TRUE || slant < EPSILON) {
                if (isRound == TRUE) {
                    u = 0.5f + (u - 0.5f) * inset;
                    radius = lerp(width, height, u);
                    side = depth * fabsf(u - 0.5f);
                    sq = bulge - side * side;
                    if (sq > 0.0f) {
                        radius += safe_sqrt(sq);
                    }
                } else {
                    radius = lerp(width, height, u);
                }
                if (hasScale == TRUE) {
                    radius *= scale;
                }
                fastSinCos(rad, &sine, &cosine);
                dst->x = radius * cosine;
                dst->y = radius * sine;
                dst->z = depth * u - 0.5f * length + length * v;
                dst++;
            } else {
                if (isRound == TRUE) {
                    length /= slant;
                    u = 0.5f + (u - 0.5f) * (1.0f - length);
                    t = u - 0.5f * length + length * v;
                    t = 0.5f + (t - 0.5f) * inset;
                    radius = lerp(width, height, t);
                    side = depth * fabsf(t - 0.5f);
                    sq = bulge - side * side;
                    if (sq > 0.0f) {
                        radius += safe_sqrt(sq);
                    }
                } else {
                    length /= slant;
                    u = 0.5f + (u - 0.5f) * (1.0f - length);
                    t = u - 0.5f * length + length * v;
                    radius = lerp(width, height, t);
                }
                if (hasScale == TRUE) {
                    radius *= scale;
                }
                fastSinCos(rad, &sine, &cosine);
                dst->x = radius * cosine;
                dst->y = radius * sine;
                f32 scaledLength = depth * length;
                dst->z = depth * u - 0.5f * scaledLength + scaledLength * v;
                dst++;
            }
            if (normals != NULL) {
                normals->x = cosine;
                normals->y = sine;
                normals->z = 0.0f;
                normals++;
            }
        }
        scales++;
        rows++;
    }
    return TRUE;
}

// TODO Name: a part of a sphere
BOOL Unk80213694::fn_802159CC(BOOL hasGrid,
                              const f32 *columns,
                              const f32 *rows,
                              BOOL hasSize,
                              f32 width,
                              f32 height,
                              BOOL hasAngle,
                              f32 angle,
                              f32 angle2,
                              u32 hasScale,
                              const f32 *scales) {
    Unk80213694Data *data;
    f32 radius;
    s32 x;
    f32 rad;
    s32 y;
    s32 columnCount;
    f32 rowCosine;
    s32 rowCount;
    f32 start;
    f32 cosine;
    f32 arc;
    f32 rowSine;
    f32 rowStart;
    f32 sine;
    f32 rowArc;
    f32 scale;
    f32 degrees;
    f32 degrees2;
    GSvec *dst = mPositions;
    if (dst == NULL) {
        return FALSE;
    }
    data = _0;
    columnCount = data->mColumns + 1;
    rowCount = data->mRows + 1;
    if (hasAngle) {
        degrees = angle;
        degrees2 = angle2;
    } else {
        degrees = data->_5C;
        degrees2 = data->_60;
    }
    if (degrees < EPSILON) {
        degrees = EPSILON;
    }
    if (degrees > 360.0f) {
        degrees = 360.0f;
    }
    if (degrees2 < EPSILON) {
        degrees2 = EPSILON;
    }
    if (degrees2 > 360.0f) {
        degrees2 = 360.0f;
    }
    start = degrees < EPSILON ? 0.0f : 0.5f * (360.0f - degrees);
    start += 90.0f;
    arc = degrees;
    arc *= 0.017453292f;
    start *= 0.017453292f;
    if (data->_CF == 0) {
        rowStart = 0.017453292f * (0.5f * -degrees2);
    } else {
        rowStart = -1.5707964f;
    }
    rowArc = 0.017453292f * degrees2;
    if (!hasSize) {
        width = data->mWidth;
    }
    for (y = 0; y < rowCount; y++) {
        if (hasScale == TRUE) {
            scale = 1.0f + scales[y];
        }
        f32 v = hasGrid ? rows[y] : (f32)y / (f32)(rowCount - 1);
        fastSinCos(rowStart + rowArc * v, &rowSine, &rowCosine);
        for (x = 0; x < columnCount; x++) {
            f32 u = hasGrid ? columns[x] : (f32)x / (f32)(columnCount - 1);
            rad = start + arc * u;
            radius = width * rowCosine;
            if (hasScale == TRUE) {
                radius *= scale;
            }
            if (x == 0 || x == columnCount - 1) {
                sine = sin(rad);
                cosine = cos(rad);
            } else {
                fastSinCos(rad, &sine, &cosine);
            }
            dst->x = radius * cosine;
            dst->y = radius * sine;
            dst->z = width * rowSine;
            dst++;
        }
    }
    return TRUE;
}

// TODO Name: a part of a torus; the scales are not used
BOOL Unk80213694::fn_80215FE0(BOOL hasGrid,
                              const f32 *columns,
                              const f32 *rows,
                              BOOL hasSize,
                              f32 width,
                              f32 height,
                              BOOL hasAngle,
                              f32 angle,
                              f32 angle2,
                              u32 hasScale,
                              const f32 *scales) {
    s32 x;
    f32 radius;
    f32 rad;
    f32 start;
    f32 scale;
    s32 y;
    f32 sine;
    f32 rowCosine;
    f32 arc;
    f32 rowSine;
    s32 columnCount;
    f32 cosine;
    s32 rowCount;
    GSvec *dst = mPositions;
    if (dst == NULL) {
        return FALSE;
    }
    Unk80213694Data *data = _0;
    columnCount = data->mColumns + 1;
    rowCount = data->mRows + 1;
    if (!hasSize) {
        width = data->mWidth;
        height = data->mHeight;
    }
    f32 degrees;
    f32 degrees2;
    if (hasAngle) {
        degrees = angle;
        degrees2 = angle2;
    } else {
        degrees = data->_5C;
        degrees2 = data->_60;
    }
    if (degrees < EPSILON) {
        degrees = EPSILON;
    }
    if (degrees > 360.0f) {
        degrees = 360.0f;
    }
    if (degrees2 < EPSILON) {
        degrees2 = EPSILON;
    }
    if (degrees2 > 360.0f) {
        degrees2 = 360.0f;
    }
    start = degrees < EPSILON ? 0.0f : 0.5f * (360.0f - degrees);
    start += 90.0f;
    f32 rowStart = degrees2 < EPSILON ? 0.0f : 0.5f * (360.0f - degrees2);
    rowStart += 180.0f;
    start *= 0.017453292f;
    arc = degrees;
    arc *= 0.017453292f;
    rowStart *= 0.017453292f;
    f32 rowArc = degrees2;
    rowArc *= 0.017453292f;
    for (y = 0; y < rowCount; y++) {
        if (hasScale == TRUE) {
            scale = 1.0f + scales[y];
        }
        f32 v = hasGrid ? rows[y] : (f32)y / (f32)(rowCount - 1);
        fastSinCos(rowStart + rowArc * v, &rowSine, &rowCosine);
        for (x = 0; x < columnCount; x++) {
            f32 u = hasGrid ? columns[x] : (f32)x / (f32)(columnCount - 1);
            rad = start + arc * u;
            radius = width + height * rowCosine;
            if (x == 0 || x == columnCount - 1) {
                sine = sin(rad);
                cosine = cos(rad);
            } else {
                fastSinCos(rad, &sine, &cosine);
            }
            dst->x = radius * cosine;
            dst->y = radius * sine;
            dst->z = height * rowSine;
            dst++;
        }
    }
    return TRUE;
}

// TODO Name: moves the texture coordinates, by columns and rows or all of them
BOOL Unk80213694::fn_802165DC(
    s32 index, u32 hasColumns, const f32 *columns, const f32 *rows, u32 hasOffsets, const f32 *offsets) {
    s32 x;
    s32 y;
    if (mTexCoords[index] == NULL) {
        return FALSE;
    }
    GSvec2 *dst = mTexCoords[index];
    s32 columnCount = _0->mColumns + 1;
    f32 offset = 0.0f;
    s32 rowCount = _0->mRows + 1;
    const GSvec2 *src = _0->mTexCoords;
    const f32 *row = rows;
    const f32 *rowOffset = offsets;
    for (y = 0; y < rowCount; y++) {
        if (hasOffsets == TRUE) {
            offset = *rowOffset;
        }
        if (hasColumns == TRUE) {
            for (x = 0; x < columnCount; x++) {
                dst->x = offset + columns[x];
                dst->y = *row;
                dst++;
            }
        } else {
            for (x = 0; x < columnCount; x++) {
                dst->x = src->x + offset;
                dst->y = src->y;
                src++;
                dst++;
            }
        }
        rowOffset++;
        row++;
    }
    return TRUE;
}

static inline f32 fraction(f32 x) {
    if (x > 1.0f) {
        x -= (f32)(s32)x;
    } else if (x < 0.0f) {
        x -= (f32)((s32)x - 1);
    }
    return x;
}

// TODO Name: moves the texture coordinates by the vectors of the data, which scroll over the surface
BOOL Unk80213694::fn_802168CC(f32 s, f32 t, s32 index, const GSmtx *mtx, BOOL keep) {
    f32 columnPos;
    const GSvec *vectors;
    s32 pointCount;
    GSvec2 *dst;
    s32 below;
    s32 point;
    s32 x;
    s32 y;
    dst = mTexCoords[index];
    if (dst == NULL) {
        return FALSE;
    }
    if (index == 0 && _0->mTexCoordCount >= 2) {
        return FALSE;
    }
    vectors = _0->getNormals();
    if (vectors == NULL) {
        return FALSE;
    }
    pointCount = _0->mPointCount;
    if (!keep) {
        memcpy(dst, _0->mTexCoords, pointCount * sizeof(GSvec2));
    }
    s32 columnCount = _0->mColumns + 1;
    s32 rowCount = _0->mRows + 1;
    s = fraction(s);
    t = fraction(t);
    s32 firstColumn = (s32)(s * (f32)_0->mColumns) % _0->mColumns;
    s32 firstRow = (s32)(t * (f32)_0->mRows) % _0->mRows;
    columnPos = (f32)_0->mColumns * (s - (f32)firstColumn / (f32)_0->mColumns);
    f32 rowPos = (f32)_0->mRows * (t - (f32)firstRow / (f32)_0->mRows);
    f32 u = columnPos - (f32)(s32)columnPos;
    f32 v = rowPos - (f32)(s32)rowPos;
    f32 invS = 1.0f - u;
    f32 invT = 1.0f - v;
    for (y = 0; y < rowCount; y++) {
        for (x = 0; x < columnCount; x++) {
            GSvec vec;
            point = y * columnCount + x;
            s32 column = (x + firstColumn) % _0->mColumns;
            s32 row = (y + firstRow) % _0->mRows;
            if (column == 0 && x == columnCount - 1) {
                column = _0->mColumns;
            }
            if (row == 0 && y == rowCount - 1) {
                row = _0->mRows;
            }
            s32 i = row * columnCount + column;
            if (column == columnCount - 1 || row == rowCount - 1) {
                vec = vectors[i];
            } else {
                below = i + columnCount;
                vec = vectors[i] * (invS * invT) + vectors[i + 1] * (u * invT) + vectors[below] * (invS * v) +
                      vectors[below + 1] * (u * v);
            }
            mtx->multVecSR(vec, vec);
            dst[point].x += vec.x;
            dst[point].y += vec.y;
        }
    }
    return TRUE;
}

// TODO Name: turns the matrix from one direction to another; FALSE when it can not
BOOL fn_80216D6C(GSmtx *mtx, const GSvec *from, GSvec *to) {
    if (fabsf(to->x) > EPSILON || fabsf(to->y) > EPSILON || fabsf(to->z) > EPSILON) {
        GSvec axis;
        VECNormalize(to, to);
        VECCrossProduct(from, to, &axis);
        if (fabsf(axis.x) > EPSILON || fabsf(axis.y) > EPSILON || fabsf(axis.z) > EPSILON) {
            VECNormalize(&axis, &axis);
            f32 dot = VECDotProduct(from, to);
            if (dot >= -1.0f && dot <= 1.0f) {
                GSmtx rotation;
                MTXRotAxisRad(rotation.mMatrix, &axis, safeAcos(dot));
                MTXConcat(rotation.mMatrix, mtx->mMatrix, mtx->mMatrix);
                return TRUE;
            }
        }
    }
    return FALSE;
}

// TODO Name: like fn_80216D6C, but only around the Y axis
BOOL fn_80216ED8(GSmtx *mtx, const GSvec *from, GSvec *to) {
    if (fabsf(to->x) > EPSILON || fabsf(to->z) > EPSILON) {
        VECNormalize(to, to);
        f32 dot = from->x * to->x + from->z * to->z;
        if (dot >= -1.0f && dot <= 1.0f) {
            f32 angle = safeAcos(dot);
            if (to->x > 0.0f) {
                mtx->rotate('Y', angle);
            } else {
                mtx->rotate('Y', -angle);
            }
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Name: sets the matrix from the one of the parent; the surface can turn to a camera at a distance
void Unk80213694::fn_80217018(f32 distance, GSmtx *mtx) {
    GSvec translation;
    GSvec scale;
    translation.x = mtx->mMatrix[0][3];
    translation.y = mtx->mMatrix[1][3];
    translation.z = mtx->mMatrix[2][3];
    scale.x = VECMag((const Vec *)mtx->mMatrix[0]);
    scale.y = VECMag((const Vec *)mtx->mMatrix[1]);
    scale.z = VECMag((const Vec *)mtx->mMatrix[2]);
    mMtx.setScale(scale);
    switch (_0->_CD) {
        case 1: mMtx.translate(translation); break;
        case 2: {
            GSvec from(0.0f, 0.0f, 1.0f);
            GSvec to(-translation.x, 0.0f, distance - translation.z);
            if (!fn_80216ED8(&mMtx, &from, &to)) {
                memcpy(&mMtx, &lbl_804932B0, sizeof(GSmtx));
            }
            mMtx.translate(translation);
            break;
        }
        case 3: {
            GSvec from(0.0f, 0.0f, 1.0f);
            GSvec to(-translation.x, -translation.y, distance - translation.z);
            if (!fn_80216D6C(&mMtx, &from, &to)) {
                memcpy(&mMtx, &lbl_804932B0, sizeof(GSmtx));
            }
            mMtx.translate(translation);
            break;
        }
    }
}

// TODO Name: how much a wave of the given width moves a point, from 0 to 1
f32 fn_802171F0(f32 distance, f32 width) {
    if (distance > 1.0f || width < 0.00001f) {
        return 1.0f;
    }
    f32 root = safe_sqrt(1.0f - distance);
    f32 edge = 1.0f - width;
    if (root <= edge) {
        return 1.0f;
    }
    f32 c = cos(1.5707964f * (root - edge) / width);
    return c * c;
}

// TODO Name: lights the colors of the points
BOOL Unk80213694::fn_80217294(f32 distance, const GSmtx *mtx0, const GSmtx *mtx1, const GSmtx *mtx2, BOOL arg4) {
    if (mColors == NULL) {
        return FALSE;
    }
    GSmtx mtx(*mtx1);
    MTXConcat(*mtx0, mtx, mtx);
    MTXConcat(*mtx2, mtx, mtx);
    s32 i;
    s32 count = _0->mPointCount;
    const GSvec *normals = _0->mNormals;
    const GSvec *positions = _0->mPositions;
    const u8 *colors = mColors;
    for (i = 0; i < count; i++) {
        f32 light;
        GSvec srcNormal = normals[i];
        GSvec srcPosition = positions[i];
        GSvec normal;
        GSvec position;
        mtx.multVecSR(srcNormal, normal);
        mtx.multVec(srcPosition, position);
        f32 z = position.z;
        position.z = z - distance;
        if (_0->_9 == 1) {
            normal.y = 0.0f;
            position.y = 0.0f;
            if (VECSquareMag(&normal) > EPSILON * EPSILON && VECSquareMag(&position) > EPSILON * EPSILON) {
                VECNormalize(&normal, &normal);
                VECNormalize(&position, &position);
                light = fn_802171F0(fabsf(VECDotProduct(&normal, &position)), _0->_D0);
            } else {
                light = 0.0f;
            }
        } else if (_0->_9 == 2) {
            normal.x = 0.0f;
            position.x = 0.0f;
            if (VECSquareMag(&normal) > EPSILON * EPSILON && VECSquareMag(&position) > EPSILON * EPSILON) {
                VECNormalize(&normal, &normal);
                VECNormalize(&position, &position);
                light = fn_802171F0(fabsf(VECDotProduct(&normal, &position)), _0->_D0);
            } else {
                light = 0.0f;
            }
        } else if (_0->_9 == 3) {
            if ((_0->mType == 31 && _0->_CE == 1 && !arg4) || (_0->mType == 32 && _0->_CC % 2 == 0)) {
                GSvec axis(0.0f, 0.0f, 1.0f);
                GSvec cross;
                mtx.multVecSR(axis, axis);
                VECCrossProduct(&position, &axis, &cross);
                if (VECSquareMag(&cross) > EPSILON * EPSILON && VECSquareMag(&position) > EPSILON * EPSILON) {
                    VECNormalize(&cross, &cross);
                    VECNormalize(&position, &position);
                    GSmtx rotation;
                    MTXRotAxisRad(rotation, &cross, 1.5707964f - safeAcos(VECDotProduct(&axis, &position)));
                    rotation.multVecSR(normal, normal);
                    light = fn_802171F0(fabsf(VECDotProduct(&normal, &position)), _0->_D0);
                } else {
                    light = 0.0f;
                }
            } else {
                if (VECSquareMag(&normal) > EPSILON * EPSILON && VECSquareMag(&position) > EPSILON * EPSILON) {
                    VECNormalize(&normal, &normal);
                    VECNormalize(&position, &position);
                    light = fn_802171F0(fabsf(VECDotProduct(&normal, &position)), _0->_D0);
                } else {
                    light = 0.0f;
                }
            }
        } else {
            light = 1.0f;
        }
        if (z > 0.0f && distance > EPSILON) {
            light *= z > distance ? 0.0f : (distance - z) / distance;
        }
        switch (_0->_8) {
            case 2:
            case 8:
            case 10: mColors[i * 4 + 3] = light * colors[i * 4 + 3]; break;
            default:
                mColors[i * 4] = light * colors[i * 4];
                mColors[i * 4 + 1] = light * colors[i * 4 + 1];
                mColors[i * 4 + 2] = light * colors[i * 4 + 2];
                break;
        }
    }
    return TRUE;
}

// TODO Name: refracts what is behind the surface: the texture coordinates are the points on the screen, moved along the
// normals
BOOL Unk80213694::fn_802177FC(f32 s, f32 t, f32, const GSmtx *mtx0, const GSmtx *mtx1, const GSmtx *mtx2) {
    s32 layer;
    const GSvec *positions;
    s32 x;
    s32 y;
    s32 columnCount;
    s32 rowCount;
    s32 firstColumn;
    s32 firstRow;
    s32 i;
    f32 width;
    f32 screenX;
    u32 size;
    f32 screenY;
    GSrender *render;
    f32 screenZ;
    int below;
    f32 projection[7];
    f32 viewport[6];
    GSmtx normalMtx;
    GSmtx viewMtx;

    render = GSrender::sInstance;
    render->getProjection(projection);
    viewport[0] = 0.0f;
    viewport[1] = 0.0f;
    width = (f32)render->getWidth();
    viewport[2] = width;
    f32 height = (f32)render->getHeight();
    viewport[3] = height;
    viewport[4] = 0.0f;
    viewport[5] = 1.0f;
    size = _0->mPointCount * sizeof(GSvec2);
    for (layer = 0; layer < _0->mTexCoordCount; layer++) {
        const GSvec *normals = _0->getNormals();
        positions = _0->mPositions;
        if (normals == NULL) {
            continue;
        }
        if (mTexCoords[layer] == NULL) {
            continue;
        }
        GSvec2 *dst = mTexCoords[layer];
        if (layer == 0) {
            MTXCopy(*mtx1, normalMtx);
            MTXConcat(*mtx0, normalMtx, normalMtx);
            MTXConcat(*mtx2, normalMtx, normalMtx);
            memcpy(&viewMtx, &normalMtx, sizeof(GSmtx));
        } else {
            MTXCopy(*mtx1, normalMtx);
            memcpy(dst, _0->mTexCoords, size);
        }
        columnCount = _0->mColumns + 1;
        rowCount = _0->mRows + 1;
        s = fraction(s);
        t = fraction(t);
        firstColumn = (s32)(s * (f32)_0->mColumns) % _0->mColumns;
        firstRow = (s32)(t * (f32)_0->mRows) % _0->mRows;
        f32 columnPos = (f32)_0->mColumns * (s - (f32)firstColumn / (f32)_0->mColumns);
        f32 rowPos = (f32)_0->mRows * (t - (f32)firstRow / (f32)_0->mRows);
        f32 u = columnPos - (f32)(s32)columnPos;
        f32 v = rowPos - (f32)(s32)rowPos;
        f32 invS = 1.0f - u;
        f32 invT = 1.0f - v;
        for (y = 0; y < rowCount; y++) {
            for (x = 0; x < columnCount; x++) {
                GSvec vec;
                s32 column = (x + firstColumn) % _0->mColumns;
                s32 row = (y + firstRow) % _0->mRows;
                if (column == 0 && x == columnCount - 1) {
                    column = _0->mColumns;
                }
                if (row == 0 && y == rowCount - 1) {
                    row = _0->mRows;
                }
                i = row * columnCount + column;
                if (column == columnCount - 1) {
                    if (row == rowCount - 1) {
                        vec = normals[i];
                    } else {
                        below = i + columnCount;
                        vec = normals[i] * (invS * invT) + normals[i - 1] * (u * invT) + normals[below] * (invS * v) +
                              normals[below + 1] * (u * v);
                    }
                } else if (row == rowCount - 1) {
                    below = i - columnCount;
                    vec = normals[i] * (invS * invT) + normals[i + 1] * (u * invT) + normals[below] * (invS * v) +
                          normals[below + 1] * (u * v);
                } else {
                    below = i + columnCount;
                    vec = normals[i] * (invS * invT) + normals[i + 1] * (u * invT) + normals[below] * (invS * v) +
                          normals[below + 1] * (u * v);
                }
                normalMtx.multVecSR(vec, vec);
                s32 point = y * columnCount + x;
                const GSvec &position = positions[point];
                if (layer == 0) {
                    GXProject(position.x,
                              position.y,
                              position.z,
                              viewMtx,
                              projection,
                              viewport,
                              &screenX,
                              &screenY,
                              &screenZ);
                    if (fabsf(vec.x) > EPSILON || fabsf(vec.y) > EPSILON || fabsf(vec.z) > EPSILON) {
                        vec.normalize();
                        if (vec.x <= 0.0f) {
                            screenX *= 1.0f + vec.x;
                        } else {
                            screenX += vec.x * (width - screenX);
                        }
                        if (vec.y <= 0.0f) {
                            screenY += -vec.y * (height - screenY);
                        } else {
                            screenY *= 1.0f - vec.y;
                        }
                    }
                    dst[point].x = screenX / width;
                    dst[point].y = screenY / height;
                } else {
                    dst[point].x += vec.x;
                    dst[point].y += vec.y;
                }
            }
        }
    }
    return TRUE;
}

// TODO Name: makes the display list
void Unk80213694::fn_80218050() {
    mDisplayList = (GSdisplayList *)GSmem::allocFromHeap(gUnkHeap2, sizeof(GSdisplayList));
    memset(mDisplayList, 0, sizeof(GSdisplayList));
    if (mDisplayList != NULL) {
        mDisplayList->fn_80232BF0(&_4, _0->mRows, (u16)(_0->mRows * ((_0->mColumns + 1) * 2)));
        fn_8021848C();
        mDisplayList->fn_80232CB8();
    }
}

// TODO Name: draws the surface
void Unk80213694::fn_802180D4(GSrender *render, u32 arg1, u32 arg2) {
    if (mDisplayList != NULL) {
        fn_80218184(arg1, arg2);
        render->callDisplayList(mDisplayList);
    } else {
        fn_802182B0(render, arg1, arg2);
    }
}

// TODO Name: frees the display list
void Unk80213694::fn_80218134() {
    if (mDisplayList != NULL) {
        mDisplayList->fn_802328AC();
        GSmem::freeToHeap(gUnkHeap2, mDisplayList);
        mDisplayList = NULL;
    }
}

// TODO Name: sets the arrays of the vertex format
BOOL Unk80213694::fn_80218184(u32, u32) {
    s32 i;
    s32 count = _0->mPointCount;
    const s32 texCoordAttrs[4] = {GX_VA_TEX0, GX_VA_TEX1, GX_VA_TEX2, GX_VA_TEX3};
    if (mPositions == NULL) {
        return FALSE;
    }
    if (mPositions != NULL) {
        _4.fn_8023CC30(GX_VA_POS, GX_INDEX16, mPositions, sizeof(GSvec), count * sizeof(GSvec));
    } else {
        return FALSE;
    }
    if (mColors != NULL) {
        _4.fn_8023CC30(GX_VA_CLR0, GX_INDEX16, mColors, 4, count * 4);
    } else {
        return FALSE;
    }
    for (i = 0; i < _0->mTexCoordCount; i++) {
        if (mTexCoords[i] != NULL) {
            _4.fn_8023CC30(texCoordAttrs[i], GX_INDEX16, mTexCoords[i], sizeof(GSvec2), count * sizeof(GSvec2));
        } else {
            return FALSE;
        }
    }
    return TRUE;
}

// TODO Name: draws the surface without a display list
void Unk80213694::fn_802182B0(GSrender *render, u32 arg1, u32 arg2) {
    u16 y;
    u16 row;
    u16 nextRow;
    u16 texCoordCount = _0->mTexCoordCount;
    u16 columns = _0->mColumns + 1;
    if (!fn_80218184(arg1, arg2)) {
        return;
    }
    render->setCurrentVertexFormat(&_4);
    render->setPrimitiveType(GX_TRIANGLESTRIP);
    for (y = 0; y < _0->mRows; y++) {
        row = y * columns;
        nextRow = (y + 1) * columns;
        render->fn_8023352C((u16)(columns * 2));
        for (u16 x = 0; x < columns; x++) {
            u16 index = x + row;
            u16 nextIndex = x + nextRow;
            u16 i;
            GXPosition1x16(index);
            GXColor1x16(index);
            for (i = 0; i < texCoordCount; i++) {
                GXTexCoord1x16(index);
            }
            GXPosition1x16(nextIndex);
            GXColor1x16(nextIndex);
            for (i = 0; i < texCoordCount; i++) {
                GXTexCoord1x16(nextIndex);
            }
        }
        render->fn_80233580();
    }
}

// TODO Name: writes the vertices of the display list
void Unk80213694::fn_8021848C() {
    u16 y;
    u16 row;
    u16 nextRow;
    u16 texCoordCount = _0->mTexCoordCount;
    u16 columns = _0->mColumns + 1;
    for (y = 0; y < _0->mRows; y++) {
        row = y * columns;
        nextRow = (y + 1) * columns;
        GXCmd1u8(mDisplayList->getVertexFormat()->mVtxFmt | GX_TRIANGLESTRIP);
        GXCmd1u16(columns * 2);
        for (u16 x = 0; x < columns; x++) {
            u16 index = x + row;
            u16 nextIndex = x + nextRow;
            u16 i;
            GXPosition1x16(index);
            GXColor1x16(index);
            for (i = 0; i < texCoordCount; i++) {
                GXTexCoord1x16(index);
            }
            GXPosition1x16(nextIndex);
            GXColor1x16(nextIndex);
            for (i = 0; i < texCoordCount; i++) {
                GXTexCoord1x16(nextIndex);
            }
        }
    }
}

// TODO Name: sets the depth test, the culling and the blending
void Unk80213694::fn_8021864C(GSrender *render) {
    bool compareZ = _0->_5 != 0;
    bool updateZ = _0->_6 != 0;
    if (_0->_8 == 8) {
        compareZ = true;
        updateZ = true;
    }
    render->setZCompare(compareZ, GX_LESS);
    render->setEfbUpdate(true, true, updateZ);
    render->setCullMode((GXCullMode)_0->_D8);
    u8 mode = _0->_8;
    if (mode == 10 && _0->mTexCoordCount >= 2) {
        switch (_0->mLayers[1]->mMode) {
            case 2:
            case 4: mode = _0->mLayers[1]->mMode; break;
            case 3: break;
        }
    }
    switch (mode) {
        case 4:  render->setBlend(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE); break;
        case 5:  render->setBlend(GX_BM_SUBTRACT, GX_BL_SRCALPHA, GX_BL_ONE); break;
        case 2:  render->setBlend(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA); break;
        case 8:  render->setBlend(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA); break;
        case 10: render->setBlend(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA); break;
        default: render->setBlend(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA); break;
    }
}

// TODO Name: sets the textures and the TEV stages that combine them
void Unk80213694::fn_802189A4(GSrender *render, const Unk80213694Texture *textures, GStexture *texture0) {
    u8 i;
    u8 count;
    s32 nextSel;
    u8 stage;
    const GXTevKColorSel colorSels[4] = {GX_TEV_KCSEL_K0, GX_TEV_KCSEL_K1, GX_TEV_KCSEL_K2, GX_TEV_KCSEL_K3};
    const GXTevKAlphaSel alphaSels[4] = {GX_TEV_KASEL_K0_A, GX_TEV_KASEL_K1_A, GX_TEV_KASEL_K2_A, GX_TEV_KASEL_K3_A};
    count = _0->mTexCoordCount;
    stage = 0;
    for (i = 0; i < count; i++) {
        const Unk80213694Layer *layer = fn_80219E14(i);
        const Unk80213694Texture *entry = &textures[layer->mTexture];
        fn_8023E3C8(entry->mTexture,
                    layer->mMinFilter != 0 ? GX_NEAR_MIP_NEAR : GX_LINEAR,
                    layer->mMagFilter != 0 ? GX_NEAR_MIP_NEAR : GX_LINEAR,
                    layer->mMinFilter != 0 ? GX_NEAR_MIP_NEAR : GX_LINEAR);
        fn_8023E36C(entry->mTexture, (GXTexWrapMode)layer->mWrapS, (GXTexWrapMode)layer->mWrapT);
        s32 texCoord = i;
        s32 texMap = i;
        GStexture *texture = entry->mTexture;
        if (texMap == 0 && texture0 != NULL) {
            texture = texture0;
        }
        if (_0->_8 == 10 && i == 0 && _0->mTexCoordCount >= 2) {
            render->setTexture(texMap, texture);
            render->setTevStage(stage, texCoord, texMap, 0);
            render->setTevColorIn(stage, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
            render->setTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            render->setTevAlphaIn(stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
            render->setTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            stage++;
            render->setTevStage(stage, texCoord, texMap, 0);
            render->setTevColorIn(stage, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
            render->setTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            render->setTevAlphaIn(stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
            render->setTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            stage++;
            if (entry->_0->_E == 1) {
                render->setTevStage(stage, texCoord, texMap, 0);
                render->setTevColorIn(stage, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
                render->setTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                render->setTevAlphaIn(stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
                render->setTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                stage++;
            }
        } else if (i < 2) {
            if (entry->_0->_E != 0) {
                nextSel = i * 2 + 1;
                render->setTevKColorSel(stage, colorSels[i * 2]);
                render->setTevKAlphaSel(stage, alphaSels[i * 2]);
                render->setTevKColorSel(stage + 1, colorSels[nextSel]);
                render->setTevKAlphaSel(stage + 1, alphaSels[nextSel]);
                render->setTevKAlphaSel(stage + 2, alphaSels[1]);
                render->setTexture(texMap, texture);
                render->setTevStage(stage, texCoord, texMap, 0);
                render->setTevColorIn(stage, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_KONST);
                render->setTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG0);
                render->setTevAlphaIn(stage, GX_CA_ZERO, GX_CA_KONST, GX_CA_TEXA, GX_CA_ZERO);
                render->setTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG0);
                render->setTevStage(stage + 1, texCoord, texMap, 0);
                render->setTevColorIn(stage + 1, GX_CC_KONST, GX_CC_C0, GX_CC_TEXC, GX_CC_ZERO);
                render->setTevColorOp(stage + 1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG1);
                render->setTevAlphaIn(stage + 1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
                render->setTevAlphaOp(stage + 1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG1);
                render->setTevStage(stage + 2, texCoord, texMap, 0);
                switch (layer->mMode) {
                    case 0:
                        render->setTevColorIn(stage + 2,
                                              GX_CC_ZERO,
                                              GX_CC_C1,
                                              i == 0 ? GX_CC_ONE : GX_CC_CPREV,
                                              GX_CC_ZERO);
                        render->setTevColorOp(stage + 2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        render->setTevAlphaIn(stage + 2,
                                              GX_CA_ZERO,
                                              GX_CA_A1,
                                              i == 0 ? GX_CA_KONST : GX_CA_APREV,
                                              GX_CA_ZERO);
                        render->setTevAlphaOp(stage + 2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        break;
                    case 2:
                        render->setTevColorIn(stage + 2,
                                              i == 0 ? GX_CC_C1 : GX_CC_CPREV,
                                              GX_CC_C1,
                                              GX_CC_TEXA,
                                              GX_CC_ZERO);
                        render->setTevColorOp(stage + 2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        render->setTevAlphaIn(stage + 2,
                                              i == 0 ? GX_CA_A1 : GX_CA_APREV,
                                              GX_CA_A1,
                                              GX_CA_TEXA,
                                              GX_CA_ZERO);
                        render->setTevAlphaOp(stage + 2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        break;
                    case 3:
                        render->setTevColorIn(stage + 2, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C1);
                        render->setTevColorOp(stage + 2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        render->setTevAlphaIn(stage + 2, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A1);
                        render->setTevAlphaOp(stage + 2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        break;
                    case 4:
                        render->setTevColorIn(stage + 2,
                                              GX_CC_C1,
                                              GX_CC_ZERO,
                                              GX_CC_ZERO,
                                              i == 0 ? GX_CC_ZERO : GX_CC_CPREV);
                        render->setTevColorOp(stage + 2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        render->setTevAlphaIn(stage + 2,
                                              GX_CA_A1,
                                              GX_CA_ZERO,
                                              GX_CA_ZERO,
                                              i == 0 ? GX_CA_ZERO : GX_CA_APREV);
                        render->setTevAlphaOp(stage + 2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        break;
                    case 5:
                        render->setTevColorIn(stage + 2,
                                              GX_CC_C1,
                                              GX_CC_ZERO,
                                              GX_CC_ZERO,
                                              i == 0 ? GX_CC_ZERO : GX_CC_CPREV);
                        render->setTevColorOp(stage + 2,
                                              i != 0 ? GX_TEV_SUB : GX_TEV_ADD,
                                              GX_TB_ZERO,
                                              GX_CS_SCALE_1,
                                              GX_TRUE,
                                              GX_TEVPREV);
                        render->setTevAlphaIn(stage + 2,
                                              GX_CA_A1,
                                              GX_CA_ZERO,
                                              GX_CA_ZERO,
                                              i == 0 ? GX_CA_ZERO : GX_CA_APREV);
                        render->setTevAlphaOp(stage + 2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        break;
                    case 9:
                        render->setTevColorIn(stage + 2,
                                              GX_CC_ZERO,
                                              GX_CC_ZERO,
                                              GX_CC_ZERO,
                                              i == 0 ? GX_CC_C1 : GX_CC_CPREV);
                        render->setTevColorOp(stage + 2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        render->setTevAlphaIn(stage + 2,
                                              GX_CA_ZERO,
                                              GX_CA_A1,
                                              i == 0 ? GX_CA_KONST : GX_CA_APREV,
                                              GX_CA_ZERO);
                        render->setTevAlphaOp(stage + 2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        break;
                    default:
                        render->setTevColorIn(stage + 2,
                                              GX_CC_C1,
                                              GX_CC_ZERO,
                                              GX_CC_ZERO,
                                              i == 0 ? GX_CC_RASC : GX_CC_CPREV);
                        render->setTevColorOp(stage + 2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        render->setTevAlphaIn(stage + 2,
                                              GX_CA_A1,
                                              GX_CA_ZERO,
                                              GX_CA_ZERO,
                                              i == 0 ? GX_CA_RASA : GX_CA_APREV);
                        render->setTevAlphaOp(stage + 2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        break;
                }
                stage += 3;
            } else {
                render->setTevKColorSel(stage, colorSels[i * 2]);
                render->setTevKAlphaSel(stage, alphaSels[i * 2]);
                render->setTevKAlphaSel(stage + 1, alphaSels[1]);
                render->setTexture(texMap, texture);
                render->setTevStage(stage, texCoord, texMap, 0);
                render->setTevColorIn(stage, GX_CC_ZERO, GX_CC_KONST, GX_CC_TEXC, GX_CC_ZERO);
                render->setTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG0);
                render->setTevAlphaIn(stage, GX_CA_ZERO, GX_CA_KONST, GX_CA_TEXA, GX_CA_ZERO);
                render->setTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG0);
                render->setTevStage(stage + 1, texCoord, texMap, 0);
                switch (layer->mMode) {
                    case 0:
                        render->setTevColorIn(stage + 1,
                                              GX_CC_ZERO,
                                              i == 0 ? GX_CC_ONE : GX_CC_CPREV,
                                              GX_CC_C0,
                                              GX_CC_ZERO);
                        render->setTevColorOp(stage + 1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        render->setTevAlphaIn(stage + 1,
                                              GX_CA_ZERO,
                                              i == 0 ? GX_CA_KONST : GX_CA_APREV,
                                              GX_CA_A0,
                                              GX_CA_ZERO);
                        render->setTevAlphaOp(stage + 1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        break;
                    case 2:
                        render->setTevColorIn(stage + 1,
                                              i == 0 ? GX_CC_ONE : GX_CC_CPREV,
                                              GX_CC_C0,
                                              GX_CC_TEXA,
                                              GX_CC_ZERO);
                        render->setTevColorOp(stage + 1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        render->setTevAlphaIn(stage + 1,
                                              i == 0 ? GX_CA_KONST : GX_CA_APREV,
                                              GX_CA_A0,
                                              GX_CA_TEXA,
                                              GX_CA_ZERO);
                        render->setTevAlphaOp(stage + 1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        break;
                    case 3:
                        render->setTevColorIn(stage + 1, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
                        render->setTevColorOp(stage + 1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        render->setTevAlphaIn(stage + 1, GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, GX_CA_ZERO);
                        render->setTevAlphaOp(stage + 1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        break;
                    case 4:
                        render->setTevColorIn(stage + 1,
                                              GX_CC_C0,
                                              GX_CC_ZERO,
                                              GX_CC_ZERO,
                                              i == 0 ? GX_CC_ZERO : GX_CC_CPREV);
                        render->setTevColorOp(stage + 1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        render->setTevAlphaIn(stage + 1,
                                              GX_CA_A0,
                                              GX_CA_ZERO,
                                              GX_CA_ZERO,
                                              i == 0 ? GX_CA_ZERO : GX_CA_APREV);
                        render->setTevAlphaOp(stage + 1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        break;
                    case 5:
                        render->setTevColorIn(stage + 1,
                                              GX_CC_C0,
                                              GX_CC_ZERO,
                                              GX_CC_ZERO,
                                              i == 0 ? GX_CC_ZERO : GX_CC_CPREV);
                        render->setTevColorOp(stage + 1,
                                              i != 0 ? GX_TEV_SUB : GX_TEV_ADD,
                                              GX_TB_ZERO,
                                              GX_CS_SCALE_1,
                                              GX_TRUE,
                                              GX_TEVPREV);
                        render->setTevAlphaIn(stage + 1,
                                              GX_CA_A0,
                                              GX_CA_ZERO,
                                              GX_CA_ZERO,
                                              i == 0 ? GX_CA_ZERO : GX_CA_APREV);
                        render->setTevAlphaOp(stage + 1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        break;
                    case 9:
                        render->setTevColorIn(stage + 1,
                                              GX_CC_ZERO,
                                              GX_CC_ZERO,
                                              GX_CC_ZERO,
                                              i == 0 ? GX_CC_TEXC : GX_CC_CPREV);
                        render->setTevColorOp(stage + 1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        render->setTevAlphaIn(stage + 1,
                                              GX_CA_ZERO,
                                              i == 0 ? GX_CA_KONST : GX_CA_APREV,
                                              GX_CA_A0,
                                              GX_CA_ZERO);
                        render->setTevAlphaOp(stage + 1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        break;
                    default:
                        render->setTevColorIn(stage + 1,
                                              GX_CC_C0,
                                              GX_CC_ZERO,
                                              GX_CC_ZERO,
                                              i == 0 ? GX_CC_ZERO : GX_CC_CPREV);
                        render->setTevColorOp(stage + 1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        render->setTevAlphaIn(stage + 1,
                                              GX_CA_A0,
                                              GX_CA_ZERO,
                                              GX_CA_ZERO,
                                              i == 0 ? GX_CA_ZERO : GX_CA_APREV);
                        render->setTevAlphaOp(stage + 1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                        break;
                }
                stage += 2;
            }
        } else {
            render->setTexture(texMap, texture);
            render->setTevStage(stage, texCoord, texMap, 0);
            switch (layer->mMode) {
                case 0:
                    render->setTevColorIn(stage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_CPREV, GX_CC_ZERO);
                    render->setTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                    render->setTevAlphaIn(stage, GX_CA_ZERO, GX_CA_TEXA, GX_CA_APREV, GX_CA_ZERO);
                    render->setTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                    break;
                case 2:
                    render->setTevColorIn(stage, GX_CC_CPREV, GX_CC_TEXC, GX_CC_TEXA, GX_CC_ZERO);
                    render->setTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                    render->setTevAlphaIn(stage, GX_CA_TEXA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
                    render->setTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                    break;
                case 3:
                    render->setTevColorIn(stage, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
                    render->setTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                    render->setTevAlphaIn(stage, GX_CA_TEXA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
                    render->setTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                    break;
                case 4:
                    render->setTevColorIn(stage, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
                    render->setTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                    render->setTevAlphaIn(stage, GX_CA_TEXA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
                    render->setTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                    break;
                case 5:
                    render->setTevColorIn(stage, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
                    render->setTevColorOp(stage, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                    render->setTevAlphaIn(stage, GX_CA_TEXA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
                    render->setTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                    break;
                case 9:
                    render->setTevColorIn(stage, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
                    render->setTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                    render->setTevAlphaIn(stage, GX_CA_ZERO, GX_CA_TEXA, GX_CA_APREV, GX_CA_ZERO);
                    render->setTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                    break;
                default:
                    render->setTevColorIn(stage, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
                    render->setTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                    render->setTevAlphaIn(stage, GX_CA_TEXA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
                    render->setTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                    break;
            }
            stage++;
        }
        if (i == count - 1) {
            render->setTevStage(stage, texCoord, texMap, 0);
            render->setTevColorIn(stage, GX_CC_ZERO, GX_CC_RASC, GX_CC_CPREV, GX_CC_ZERO);
            render->setTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            render->setTevAlphaIn(stage, GX_CA_ZERO, GX_CA_RASA, GX_CA_APREV, GX_CA_ZERO);
            render->setTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            stage++;
        }
    }
}

// TODO Name: makes the copies of the points for a user
BOOL Unk80213694::fn_80219C58(s32 index) {
    u32 positionSize;
    u32 colorSize;
    u32 texCoordSize;
    s32 count;
    s32 j;
    s32 i;
    if (index < 0 || index >= 256) {
        return FALSE;
    }
    _438[index] = GSmem::allocFromHeap(gUnkHeap2, _0->mPointCount * (_0->mTexCoordCount * sizeof(GSvec2) + 16) * 2);
    if (_438[index] == NULL) {
        return FALSE;
    }
    count = _0->mPointCount;
    positionSize = count * sizeof(GSvec);
    colorSize = count * 4;
    texCoordSize = count * sizeof(GSvec2);
    for (i = 0; i < 2; i++) {
        u32 offset = 0;
        if (i != 0) {
            offset = count * (_0->mTexCoordCount * sizeof(GSvec2) + 16);
        }
        u8 *positions = (u8 *)((u32)_438[index] + offset);
        memcpy(positions, _0->mPositions, positionSize);
        u8 *colors = positions + positionSize;
        memcpy(colors, _0->mColors, colorSize);
        for (j = 0; j < _0->mTexCoordCount; j++) {
            memcpy(colors + count * (j * sizeof(GSvec2) + 4), _0->mTexCoords, texCoordSize);
        }
    }
    return TRUE;
}

// TODO Name: frees the copies of the points of a user
u32 Unk80213694::fn_80219D90(s32 index) {
    if (index < 0 || index >= 256) {
        return FALSE;
    }
    if (_438[index] != NULL) {
        GSmem::freeToHeap(gUnkHeap2, _438[index]);
        _438[index] = NULL;
        return TRUE;
    }
    return FALSE;
}

// TODO Name: number of triangles
u32 Unk80213694::fn_80219DFC() {
    return _0->mColumns * _0->mRows * 2;
}

// TODO Name
Unk80213694Layer *Unk80213694::fn_80219E14(s32 index) {
    return _0->mLayers[index];
}
