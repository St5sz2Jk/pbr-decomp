#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <revolution/os/OSMutex.h>
#include <revolution/os/OSThread.h>
#include <stdio.h>
#include <string.h>

#define ENCRYPTED_SIZE_LIMIT 0x3F01 // number of bytes of an element that are encrypted at once

// "application/dime"
#define DIME_VERSION (1 << 3)
#define DIME_FIRST (1 << 2)
#define DIME_LAST (1 << 1)
#define DIME_TYPE_MEDIA (1 << 4)
#define DIME_TYPE_ADDRESS (2 << 4)

char lbl_8044BFF8[] =
    "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_@-.*"; // characters that fn_80354A68 sends as they
                                                                           // are
// Lengths for fn_803543A0. Its first call sets them all, for the elements of that call. In front of the first element,
// the "\r\n" of lbl_806403A4 and lbl_806403A8 is not sent, and lbl_806403AC makes up for it.
s32 lbl_806403A0 = 0; // of "--Qr4G823s23d---<<><><<<>--7d118e0536", or 12
s32 lbl_806403A4 = 0; // of what is always in front of the data of an element of type UNK_803542DC_TEXT
s32 lbl_806403A8 = 0; // the same, for UNK_803542DC_FILE and UNK_803542DC_2
s32 lbl_806403AC = 0; // of what follows the last element, less that "\r\n"
s32 lbl_806403B0 = 0; // the same as lbl_806403A4, for UNK_803542DC_BUFFER
s32 fn_801C9584(void *data, u32 size, u32 count, FILE *stream);
void fn_801CA0F4(FILE *stream);

// TODO Name: whether the elements to send are freed with the request
BOOL fn_80354240(const Unk80354240 *elements) {
    return elements->_18;
}

// TODO Name: frees the elements to send
void fn_80354248(Unk80354240 *elements) {
    fn_80335E54(elements->_00);
    fn_80339338(elements);
}

// TODO Name: value of "Content-Type" for the elements to send
const char *fn_80354280(Unk80351284 *request) {
    const Unk80354240 *elements = request->_160;

    if (elements == NULL) {
        return "";
    }
    if (elements->_14) {
        return "application/dime";
    }
    if (elements->_0C) {
        return "multipart/form-data; boundary=Qr4G823s23d---<<><><<<>--7d118e0536";
    }
    if (elements->_10) {
        return "text/xml";
    }
    return "application/x-www-form-urlencoded";
}

// Adds the bytes that make a length a multiple of 4.
static inline void addPadding(s32 *total, s32 length) {
    s32 padding = 4 - length % 4;
    if (padding != 4) {
        *total += padding;
    }
}

// TODO Name: number of bytes to send for the elements, joined by one byte each
s32 fn_803542DC(Unk80351284 *request) {
    const Unk80354240 *elements = request->_160;
    s32 i;
    s32 total = 0;
    s32 count = fn_80335EE8(elements->_00);

    if (count == 0) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        const Unk803542DC *element = (const Unk803542DC *)fn_80335EF0(elements->_00, i);
        if (element->_00 == UNK_803542DC_TEXT) {
            total += strlen(element->_04);
            total += element->mText._0C;
            total += element->mText._14 * 2;
            total++;
        } else if (element->_00 == UNK_803542DC_BUFFER) {
            total += fn_8033CDE4((const Unk8033CDDC *)element->_08);
        }
    }
    return total + count - 1;
}

// TODO Name: number of bytes to send for the elements, with what comes before each one and after the last one
s32 fn_803543A0(Unk80351284 *request) {
    const Unk80354240 *elements = request->_160;
    s32 i;
    s32 length;
    s32 total = 0;
    s32 count;

    if (lbl_806403A0 == 0) {
        if (elements->_14) {
            lbl_806403A0 = 12;
            lbl_806403A4 = 12;
            lbl_806403A8 = 12;
            lbl_806403B0 = 12;
            lbl_806403AC = 0;
        } else {
            lbl_806403A0 = strlen("--Qr4G823s23d---<<><><<<>--7d118e0536");
            lbl_806403A4 = lbl_806403A0 + 47;
            lbl_806403A8 = lbl_806403A0 + 76;
            lbl_806403B0 = 0;
            lbl_806403AC = lbl_806403A0 + 4;
        }
    }
    count = fn_80335EE8(elements->_00);
    for (i = 0; i < count; i++) {
        const Unk803542DC *element = (const Unk803542DC *)fn_80335EF0(elements->_00, i);
        if (element->_00 == UNK_803542DC_TEXT) {
            total += lbl_806403A4;
            total += strlen(element->_04);
            total += element->mText._0C;
        } else if (element->_00 == UNK_803542DC_FILE) {
            total += lbl_806403A8;
            total += strlen(element->_04);
            total += strlen(element->mFile._10);
            length = ((const Unk80354720 *)fn_80335EF0(request->_164, i))->_C;
            total += length;
            if (!elements->_14) {
                total += strlen(element->mFile._0C);
            }
            if (elements->_14) {
                addPadding(&total, strlen(element->_04));
                addPadding(&total, strlen(element->mFile._10));
                addPadding(&total, length);
            }
        } else if (element->_00 == UNK_803542DC_2) {
            total += lbl_806403A8;
            total += strlen(element->_04);
            total += strlen(element->m2._14);
            total += element->m2._0C;
            if (!elements->_14) {
                total += strlen(element->m2._10);
            }
            if (elements->_14) {
                addPadding(&total, strlen(element->_04));
                addPadding(&total, strlen(element->m2._14));
                addPadding(&total, element->m2._0C);
            }
        } else if (element->_00 == UNK_803542DC_BUFFER) {
            total += lbl_806403B0;
            total += fn_8033CDE4((const Unk8033CDDC *)element->_08);
            addPadding(&total, fn_8033CDE4((const Unk8033CDDC *)element->_08));
            total += strlen("cid:id0");
            addPadding(&total, strlen("cid:id0"));
            total += strlen("http://schemas.xmlsoap.org/soap/envelope/");
            addPadding(&total, strlen("http://schemas.xmlsoap.org/soap/envelope/"));
        } else {
            return 0;
        }
    }
    return total + lbl_806403AC;
}

// TODO Name: prepares an element for sending. Finds the length of a file
BOOL fn_80354720(Unk80354720 *element) {
    Unk803542DCType type = element->_0->_00;

    element->_4 = -1;
    if (type != UNK_803542DC_TEXT) {
        if (type == UNK_803542DC_FILE) {
            if (element->_8 == NULL) {
                return FALSE;
            }
            if (fseek(element->_8, 0, SEEK_END) != 0) {
                return FALSE;
            }
            element->_C = ftell(element->_8);
            if (element->_C == -1) {
                return FALSE;
            }
            fn_801CA0F4(element->_8);
        } else if (type != UNK_803542DC_2 && type != UNK_803542DC_BUFFER) {
            return FALSE;
        }
    }
    return TRUE;
}

// Closes the file of an element.
static inline void closeElement(Unk80354720 *element) {
    if (element->_0->_00 == UNK_803542DC_TEXT) {
        return;
    }
    if (element->_0->_00 == UNK_803542DC_FILE) {
        if (element->_8 != NULL) {
            fclose(element->_8);
        }
        element->_8 = NULL;
    }
}

// Returns the number of bytes to send for the elements of a request.
static inline s32 getLength(Unk80351284 *request) {
    if (request->_160 == NULL) {
        return 0;
    }
    if (request->_160->_0C) {
        return fn_803543A0(request);
    }
    return fn_803542DC(request);
}

// TODO Name: prepares the elements of a request to be sent
BOOL fn_803547DC(Unk80351284 *request) {
    Unk80354720 element;
    s32 count;
    s32 i;

    if (request->_160 == NULL) {
        return FALSE;
    }
    request->_168 = 0;
    request->_16C = 0;
    request->_170 = 0;
    request->_180 = FALSE;
    request->_174 = request->_160->_04;
    request->_178 = request->_160->_08;
    count = fn_80335EE8(request->_160->_00);
    request->_164 = fn_80335DB8(sizeof(Unk80354720), count, NULL);
    if (request->_164 == NULL) {
        return FALSE;
    }
    for (i = 0; i < count; i++) {
        Unk803542DC *source = (Unk803542DC *)fn_80335EF0(request->_160->_00, i);
        memset(&element, 0, sizeof(element));
        element._0 = source;
        if (!fn_80354720(&element)) {
            for (i--; i >= 0; i--) {
                closeElement((Unk80354720 *)fn_80335EF0(request->_164, i));
            }
            fn_80335E54(request->_164);
            request->_164 = NULL;
            return FALSE;
        }
        fn_80335F20(request->_164, &element);
    }
    request->_170 = getLength(request);
    request->_17C = TRUE;
    return TRUE;
}

// TODO Name: closes the elements to send, and frees them if the request owns them
void fn_8035498C(Unk80351284 *request) {
    s32 i;
    s32 count;

    if (request->_164 != NULL) {
        count = fn_80335EE8(request->_164);
        for (i = 0; i < count; i++) {
            closeElement((Unk80354720 *)fn_80335EF0(request->_164, i));
        }
        fn_80335E54(request->_164);
        request->_164 = NULL;
    }
    if (request->_160 != NULL && fn_80354240(request->_160)) {
        fn_80354248(request->_160);
        request->_160 = NULL;
    }
}

// TODO Name: sends an element of type UNK_803542DC_TEXT. If _10 of the element is set, and neither _0C nor _10 of
// Unk80354240 is, a space becomes "+", and the characters that are not in lbl_8044BFF8 become "%" and two digits
Unk80351638Result fn_80354A68(Unk80354720 *element, Unk80351284 *request) {
    if (element->_0->mText._0C == 0) {
        return UNK_80351638_SENT;
    }
    if (!request->_160->_0C && !request->_160->_10 && element->_0->mText._10) {
        const char *text = (const char *)element->_0->_08;
        static char digits[] = "0123456789ABCDEF";
        char code[4] = "%00";
        s32 character;
        Unk80350ABC *buffer = !request->_190._04 ? &request->_054 : &request->_078;
        while ((character = *text) != '\0') {
            if (strchr(lbl_8044BFF8, character) != NULL) {
                fn_80350EAC(buffer, character);
            } else if (character == ' ') {
                fn_80350EAC(buffer, '+');
            } else {
                code[1] = digits[character / 16];
                code[2] = digits[character % 16];
                fn_80350ABC(buffer, code, 3);
            }
            text++;
        }
    } else {
        if (fn_80351638(request, (const char *)element->_0->_08, element->_0->mText._0C) == UNK_80351638_FAILED) {
            return UNK_80351638_FAILED;
        }
        return UNK_80351638_SENT;
    }
    if (!request->_190._04) {
        if (!fn_80351054(request)) {
            return UNK_80351638_FAILED;
        }
        if (request->_054._10 == request->_054.mLength) {
            fn_80351030(&request->_054);
        }
        return UNK_80351638_SENT;
    }
    return UNK_80351638_SENT;
}

// TODO Name: sends an element of type UNK_803542DC_BUFFER
Unk80351638Result fn_80354C14(Unk80354720 *element, Unk80351284 *request) {
    s32 length;
    const Unk8033CDDC *buffer = (const Unk8033CDDC *)element->_0->_08;
    char padding[3] = {0};
    s32 count = 0;

    if (request->_160->_14) {
        count = 4 - fn_8033CDE4(buffer) % 4;
        if (count == 4) {
            count = 0;
        }
    }
    if (!request->_190._04) {
        length = fn_8033CDE4(buffer);
        if (fn_80351638(request, fn_8033CDDC(buffer), length) == UNK_80351638_FAILED) {
            return UNK_80351638_FAILED;
        }
        if (fn_80351638(request, padding, count) == UNK_80351638_FAILED) {
            return UNK_80351638_FAILED;
        }
        return UNK_80351638_SENT;
    }
    length = fn_8033CDE4(buffer);
    if (!fn_80350ABC(&request->_078, fn_8033CDDC(buffer), length) || !fn_80350ABC(&request->_078, padding, count) ||
        !fn_80350C2C(&request->_054, request->_078.mData, request->_078.mLength)) {
        return UNK_80351638_FAILED;
    }
    fn_80351030(&request->_078);
    if (!fn_80351054(request)) {
        return UNK_80351638_FAILED;
    }
    if (request->_054._10 == request->_054.mLength) {
        fn_80351030(&request->_054);
    }
    return UNK_80351638_SENT;
}

// TODO Name: sends an element of type UNK_803542DC_FILE
Unk80351638Result fn_80354DA8(Unk80354720 *element, Unk80351284 *request) {
    char data[0x1000];
    s32 size;
    Unk80351638Result result;

    do {
        size = fn_801C9584(data, 1, sizeof(data), element->_8);
        if (size <= 0) {
            request->_120 = TRUE;
            request->_03C = UNK_80353C6C_FILE_ERROR;
            return UNK_80351638_FAILED;
        }
        element->_4 += size;
        if (element->_4 > element->_C) {
            request->_120 = TRUE;
            request->_03C = UNK_80353C6C_FILE_ERROR;
            return UNK_80351638_FAILED;
        }
        result = fn_80351638(request, data, size);
        if (result == UNK_80351638_FAILED) {
            return UNK_80351638_FAILED;
        }
        if (element->_4 == element->_C) {
            if (request->_160->_14) {
                char padding[3] = {0};
                s32 count = 4 - element->_C % 4;
                if (count != 4 && count > 0) {
                    if (fn_80351638(request, padding, count) == UNK_80351638_FAILED) {
                        return UNK_80351638_FAILED;
                    }
                }
            }
            return UNK_80351638_SENT;
        }
    } while (result == UNK_80351638_SENT);
    return UNK_80351638_LATER;
}

// TODO Name: sends an element of type UNK_803542DC_TEXT
Unk80351638Result fn_80354EE8(Unk80354720 *element, Unk80351284 *request) {
    s32 size;
    Unk80351638Result result;

    if (element->_0->mText._0C == 0) {
        return UNK_80351638_SENT;
    }
    if (!request->_190._04) {
        do {
            size = fn_8035157C(request, (char *)element->_0->_08 + element->_4, element->_0->mText._0C - element->_4);
            if (size == -1) {
                return UNK_80351638_FAILED;
            }
            element->_4 += size;
            if (element->_0->mText._0C == element->_4) {
                if (request->_160->_14) {
                    char padding[3] = {0};
                    s32 count = 4 - element->_0->mText._0C % 4;
                    if (count != 4 && count > 0) {
                        if (fn_80351638(request, padding, count) == UNK_80351638_FAILED) {
                            return UNK_80351638_FAILED;
                        }
                    }
                }
                return UNK_80351638_SENT;
            }
        } while (size != 0);
        return UNK_80351638_LATER;
    }
    do {
        size = ENCRYPTED_SIZE_LIMIT;
        if (size > element->_0->mText._0C - element->_4) {
            size = element->_0->mText._0C - element->_4;
        }
        result = fn_80351638(request, (char *)element->_0->_08 + element->_4, size);
        if (result == UNK_80351638_FAILED) {
            return UNK_80351638_FAILED;
        }
        element->_4 += size;
        if (element->_0->mText._0C == element->_4) {
            if (request->_160->_14) {
                char padding[3] = {0};
                s32 count = 4 - element->_0->mText._0C % 4;
                if (count != 4 && count > 0) {
                    if (fn_80351638(request, padding, count) == UNK_80351638_FAILED) {
                        return UNK_80351638_FAILED;
                    }
                }
            }
            return UNK_80351638_SENT;
        }
    } while (result == UNK_80351638_SENT);
    return UNK_80351638_LATER;
}

// Header of an element, for "application/dime".
typedef struct {
    /* 0x0 */ u8 mFlags;
    /* 0x1 */ u8 mTypeFormat;
    /* 0x2 */ u16 mOptionsLength;
    /* 0x4 */ u16 mNameLength;
    /* 0x6 */ u16 mTypeLength;
    /* 0x8 */ u32 mDataLength;
} ElementHeader;

// Adds zeros up to a multiple of 4.
static inline void addZeros(char *message, s32 *length, const char *text) {
    s32 padding = 4 - strlen(text) % 4;
    if (padding != 4) {
        for (; padding > 0; padding--) {
            message[(*length)++] = 0;
        }
    }
}

// TODO Name: sends an element, with what comes before it
Unk80351638Result fn_803550E0(Unk80354720 *element, Unk80351284 *request, BOOL first, BOOL last) {
    char text[2048];
    s32 size;
    const char *fileName;
    const char *type;
    s32 length = 0;
    Unk80351638Result result;

    if (element->_4 == -1) {
        element->_4 = 0;
        if (!request->_160->_0C && !request->_160->_10) {
            if (first) {
                sprintf(text, "%s=", element->_0->_04);
            } else {
                sprintf(text, "&%s=", element->_0->_04);
            }
        } else if (element->_0->_00 == UNK_803542DC_TEXT) {
            sprintf(text,
                    "%sContent-Disposition: form-data; name=\"%s\"\r\n\r\n",
                    first ? "--Qr4G823s23d---<<><><<<>--7d118e0536\r\n" :
                            "\r\n--Qr4G823s23d---<<><><<<>--7d118e0536\r\n",
                    element->_0->_04);
        } else if (element->_0->_00 == UNK_803542DC_BUFFER) {
            if (request->_160->_14) {
                ElementHeader header;
                header.mFlags = DIME_VERSION;
                if (first) {
                    header.mFlags |= DIME_FIRST;
                }
                if (last) {
                    header.mFlags |= DIME_LAST;
                }
                header.mTypeFormat = DIME_TYPE_ADDRESS;
                header.mOptionsLength = 0;
                header.mNameLength = SOHtoNs(strlen("cid:id0"));
                header.mTypeLength = SOHtoNs(strlen("http://schemas.xmlsoap.org/soap/envelope/"));
                header.mDataLength = SOHtoNl(fn_8033CDE4((const Unk8033CDDC *)element->_0->_08));
                memcpy(text, &header, sizeof(header));
                length = sizeof(header);
                strcpy(text + length, "cid:id0");
                length += strlen("cid:id0");
                addZeros(text, &length, "cid:id0");
                strcpy(text + length, "http://schemas.xmlsoap.org/soap/envelope/");
                length += strlen("http://schemas.xmlsoap.org/soap/envelope/");
                addZeros(text, &length, "http://schemas.xmlsoap.org/soap/envelope/");
            } else {
                text[0] = '\0';
            }
        } else if (element->_0->_00 == UNK_803542DC_FILE || element->_0->_00 == UNK_803542DC_2) {
            if (element->_0->_00 == UNK_803542DC_FILE) {
                size = element->_C;
                fileName = element->_0->mFile._0C;
                type = element->_0->mFile._10;
            } else {
                size = element->_0->m2._0C;
                fileName = element->_0->m2._10;
                type = element->_0->m2._14;
            }
            if (request->_160->_14) {
                ElementHeader header;
                header.mFlags = DIME_VERSION;
                if (first) {
                    header.mFlags |= DIME_FIRST;
                }
                if (last) {
                    header.mFlags |= DIME_LAST;
                }
                header.mTypeFormat = DIME_TYPE_MEDIA;
                header.mOptionsLength = 0;
                header.mNameLength = SOHtoNs(strlen(element->_0->_04));
                header.mTypeLength = SOHtoNs(strlen(type));
                header.mDataLength = SOHtoNl(size);
                memcpy(text, &header, sizeof(header));
                length = sizeof(header);
                strcpy(text + length, element->_0->_04);
                length += strlen(element->_0->_04);
                addZeros(text, &length, element->_0->_04);
                strcpy(text + length, type);
                length += strlen(type);
                addZeros(text, &length, type);
            } else {
                sprintf(text,
                        "%sContent-Disposition: form-data; name=\"%s\"; filename=\"%s\"\r\nContent-Type: %s\r\n\r\n",
                        first ? "--Qr4G823s23d---<<><><<<>--7d118e0536\r\n" :
                                "\r\n--Qr4G823s23d---<<><><<<>--7d118e0536\r\n",
                        element->_0->_04,
                        fileName,
                        type);
            }
        }

        if (!request->_190._04) {
            if (length == 0) {
                length = strlen(text);
            }
            result = fn_80351638(request, text, length);
            if (result == UNK_80351638_FAILED) {
                return UNK_80351638_FAILED;
            }
            if (result == UNK_80351638_LATER) {
                return UNK_80351638_LATER;
            }
            fn_80351030(&request->_054);
        } else {
            if (length == 0) {
                length = strlen(text);
            }
            if (!fn_80350C2C(&request->_054, text, length)) {
                return UNK_80351638_FAILED;
            }
            if (!fn_80351054(request)) {
                return UNK_80351638_FAILED;
            }
            if (request->_054._10 < request->_054.mLength) {
                return UNK_80351638_LATER;
            }
            fn_80351030(&request->_054);
        }
    }

    if (element->_0->_00 == UNK_803542DC_TEXT) {
        return fn_80354A68(element, request);
    }
    if (element->_0->_00 == UNK_803542DC_BUFFER) {
        return fn_80354C14(element, request);
    }
    if (element->_0->_00 == UNK_803542DC_FILE) {
        return fn_80354DA8(element, request);
    }
    return fn_80354EE8(element, request);
}

// TODO Name: sends the elements of a request
Unk80351638Result fn_803556F0(Unk80351284 *request) {
    s32 count = fn_80335EE8(request->_164);
    Unk80351638Result result;

    if (request->_054._10 < request->_054.mLength) {
        if (!fn_80351054(request)) {
            return UNK_80351638_FAILED;
        }
        if (request->_054._10 < request->_054.mLength) {
            return UNK_80351638_LATER;
        }
        fn_80351030(&request->_054);
        if (request->_17C) {
            return UNK_80351638_3;
        }
        if (request->_168 == count) {
            return UNK_80351638_SENT;
        }
    }
    if (request->_17C) {
        if (request->_160->_0C || request->_160->_10) {
            result = fn_80351638(request, "\r\n", strlen("\r\n"));
            if (result == UNK_80351638_FAILED) {
                return UNK_80351638_FAILED;
            }
            if (result == UNK_80351638_LATER) {
                return UNK_80351638_LATER;
            }
            if (request->_17C == TRUE) {
                return UNK_80351638_3;
            }
        } else {
            request->_17C = FALSE;
        }
    }
    for (; request->_168 < count; request->_168++) {
        Unk80354720 *element = (Unk80354720 *)fn_80335EF0(request->_164, request->_168);
        result = fn_803550E0(element, request, request->_168 == 0, request->_168 == fn_80335EE8(request->_164) - 1);
        if (result == UNK_80351638_FAILED) {
            return UNK_80351638_FAILED;
        }
        if (result == UNK_80351638_LATER) {
            return UNK_80351638_LATER;
        }
    }
    if (request->_190._04 && request->_078.mLength > 0) {
        if (!fn_80350C2C(&request->_054, request->_078.mData, request->_078.mLength)) {
            return UNK_80351638_FAILED;
        }
        fn_80351030(&request->_078);
    }
    if (request->_160->_0C && !request->_160->_14) {
        if (fn_80351638(request,
                        "\r\n--Qr4G823s23d---<<><><<<>--7d118e0536--\r\n",
                        strlen("\r\n--Qr4G823s23d---<<><><<<>--7d118e0536--\r\n")) == UNK_80351638_FAILED) {
            return UNK_80351638_FAILED;
        }
    }
    if (request->_054._10 < request->_054.mLength) {
        return UNK_80351638_LATER;
    }
    return UNK_80351638_SENT;
}
