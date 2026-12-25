#include ".unsorted/8031C124.hpp"

#include <cstring>

extern "C" {

Unk8031C598Free lbl_806402E0;
Unk8031C598Alloc lbl_806402E4;

// TODO Keeps the memory functions given to fn_8031C598.
void fn_8031C8E0(Unk8031C598Alloc alloc, Unk8031C598Free free) {
    lbl_806402E4 = alloc;
    lbl_806402E0 = free;
}

// TODO Allocates a block aligned to 0x20 with a Unk8031C8EC in front of it.
void *fn_8031C8EC(u32 arg0, u32 size) {
    Unk8031C8EC *header = static_cast<Unk8031C8EC *>(lbl_806402E4(arg0, size + sizeof(Unk8031C8EC), 0x20));

    header->_00 = 'DWCM';
    header->_04 = size;
    return header + 1;
}

// TODO fn_8031C8EC with the alignment as a parameter.
void *fn_8031C93C(u32 arg0, u32 size, s32 align) {
    Unk8031C8EC *header = static_cast<Unk8031C8EC *>(lbl_806402E4(arg0, size + sizeof(Unk8031C8EC), align));

    header->_00 = 'DWCM';
    header->_04 = size;
    return header + 1;
}

// TODO Frees a block of fn_8031C8EC or fn_8031C93C; most callers pass 0 as the size.
void fn_8031C988(u32 arg0, void *block, u32 size) {
    if (block != NULL) {
        lbl_806402E0(arg0, static_cast<Unk8031C8EC *>(block) - 1, size);
    }
}

// Allocates a block of type 9 with a Unk8031C8EC in front of it.
static inline void *allocateBlock(u32 size, s32 align) {
    Unk8031C8EC *header = static_cast<Unk8031C8EC *>(lbl_806402E4(9, size + sizeof(Unk8031C8EC), align));

    header->_00 = 'DWCM';
    header->_04 = size;
    return header + 1;
}

// TODO Allocates memory for fn_803392F8.
void *fn_8031C9A4(u32 size) {
    return allocateBlock(size, 0x20);
}

// Frees a block of allocateBlock.
static inline void freeBlock(void *block, u32 size) {
    if (block != NULL) {
        lbl_806402E0(9, static_cast<Unk8031C8EC *>(block) - 1, size);
    }
}

static inline void *reallocateBlock(void *block, u32 size) {
    void *newBlock = allocateBlock(size, 0x20);

    if (newBlock == NULL) {
        return NULL;
    }
    if (block != NULL) {
        Unk8031C8EC *header = static_cast<Unk8031C8EC *>(block) - 1;
        memcpy(newBlock, block, header->_04);
        freeBlock(block, size);
    }
    return newBlock;
}

// TODO Changes the size of a block for fn_803392F8.
void *fn_8031C9F8(void *block, u32 size) {
    return reallocateBlock(block, size);
}

// TODO Frees a block for fn_803392F8.
void fn_8031CAB4(void *block) {
    freeBlock(block, 0);
}

// TODO Allocates aligned memory for fn_803392F8.
void *fn_8031CAD8(u32 align, u32 size) {
    return allocateBlock(size, align);
}

} // extern "C"
