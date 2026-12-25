#include ".unsorted/80007AC4.hpp"
#include ".unsorted/8038F424.hpp"
#include "gs/GSfsys.hpp"

// Data tables that are built into the game. The rows are extracted from the game when it is split.

// A header with its rows after it.
#define DATA_TABLE(rowCount, rowSize, rows)                                                                            \
    {rowCount, rowSize, NULL, 0, rows, rowCount * rowSize, NULL, 0, NULL, {0}, 0, 1}

// The floors, read by 8000AAC4.
extern u8 lbl_8044E5E0[];
DataTableHeader lbl_8044E5B0 = DATA_TABLE(29, 0x14, lbl_8044E5E0);
u8 lbl_8044E5E0[] = {
#include ".unsorted/lbl_8044E5E0.inc"
};

// How each type of file in an fsys archive is loaded, for GSfsys::setFileTypeHandlers.
GSfsysFileTypeHandler lbl_8044E828[] = {
    {800, 0,  0x0,                     NULL,                     NULL},
    {  1, 0,  0x1, (GSfsysFunc1)fn_800087A0, (GSfsysFunc2)fn_80008814},
    {800, 0,  0x2, (GSfsysFunc1)fn_80008E68, (GSfsysFunc2)fn_80008F20},
    {810, 0,  0x3, (GSfsysFunc1)fn_8000904C, (GSfsysFunc2)fn_800090C0},
    {820, 0,  0x4, (GSfsysFunc1)fn_80009148, (GSfsysFunc2)fn_800091BC},
    {820, 0,  0x5, (GSfsysFunc1)fn_80009220, (GSfsysFunc2)fn_800092E8},
    {800, 0,  0x6, (GSfsysFunc1)fn_800094F0, (GSfsysFunc2)fn_80009590},
    {900, 0,  0x7,                     NULL,                     NULL},
    {900, 0,  0x8,                     NULL,                     NULL},
    {100, 0,  0x9, (GSfsysFunc1)fn_80007C54, (GSfsysFunc2)fn_80007D18},
    {800, 0,  0xA, (GSfsysFunc1)fn_80007EA0, (GSfsysFunc2)fn_80007F14},
    {200, 0,  0xB, (GSfsysFunc1)fn_800080CC, (GSfsysFunc2)fn_80008140},
    {250, 0,  0xC, (GSfsysFunc1)fn_80007FCC, (GSfsysFunc2)fn_80008040},
    {800, 0,  0xD, (GSfsysFunc1)fn_800081A8, (GSfsysFunc2)fn_8000821C},
    { 50, 1,  0xE, (GSfsysFunc1)fn_80009640,                     NULL},
    { 80, 3,  0xF, (GSfsysFunc1)fn_80009644,                     NULL},
    { 50, 1, 0x10, (GSfsysFunc1)fn_80009648,                     NULL},
    { 80, 3, 0x11, (GSfsysFunc1)fn_8000964C,                     NULL},
    {800, 0, 0x12, (GSfsysFunc1)fn_80009390, (GSfsysFunc2)fn_80009448},
    {800, 0, 0x13,                     NULL,                     NULL},
    {800, 0, 0x14, (GSfsysFunc1)fn_80009650, (GSfsysFunc2)fn_800096C0},
    {800, 0, 0x15, (GSfsysFunc1)fn_80009704, (GSfsysFunc2)fn_80009774},
    {800, 0, 0x16,                     NULL,                     NULL},
    {800, 0, 0x17,                     NULL,                     NULL},
    { -1, 0, 0x63,                     NULL,                     NULL},
};

// Read by 8000ADC0.
extern u8 lbl_8044E9E8[];
DataTableHeader lbl_8044E9B8 = DATA_TABLE(67, 0x1, lbl_8044E9E8);
u8 lbl_8044E9E8[] = {
#include ".unsorted/lbl_8044E9E8.inc"
};

extern u8 lbl_8044EA60[];
DataTableHeader lbl_8044EA30 = DATA_TABLE(5223, 0x8, lbl_8044EA60);
u8 lbl_8044EA60[] = {
#include ".unsorted/lbl_8044EA60.inc"
};

extern u8 lbl_80458DC8[];
DataTableHeader lbl_80458D98 = DATA_TABLE(5, 0x38, lbl_80458DC8);
u8 lbl_80458DC8[] = {
#include ".unsorted/lbl_80458DC8.inc"
};

// Read by 80024924.
extern u8 lbl_80458F10[];
DataTableHeader lbl_80458EE0 = DATA_TABLE(619, 0x46, lbl_80458F10);
u8 lbl_80458F10[] = {
#include ".unsorted/lbl_80458F10.inc"
};

extern u8 lbl_80463888[];
DataTableHeader lbl_80463858 = DATA_TABLE(494, 0x14, lbl_80463888);
u8 lbl_80463888[] = {
#include ".unsorted/lbl_80463888.inc"
};

extern u8 lbl_80465F50[];
DataTableHeader lbl_80465F20 = DATA_TABLE(494, 0x14, lbl_80465F50);
u8 lbl_80465F50[] = {
#include ".unsorted/lbl_80465F50.inc"
};

extern u8 lbl_80468618[];
DataTableHeader lbl_804685E8 = DATA_TABLE(494, 0x14, lbl_80468618);
u8 lbl_80468618[] = {
#include ".unsorted/lbl_80468618.inc"
};

extern u8 lbl_8046ACE0[];
DataTableHeader lbl_8046ACB0 = DATA_TABLE(494, 0x14, lbl_8046ACE0);
u8 lbl_8046ACE0[] = {
#include ".unsorted/lbl_8046ACE0.inc"
};

extern u8 lbl_8046D3A8[];
DataTableHeader lbl_8046D378 = DATA_TABLE(494, 0x14, lbl_8046D3A8);
u8 lbl_8046D3A8[] = {
#include ".unsorted/lbl_8046D3A8.inc"
};

extern u8 lbl_8046FA70[];
DataTableHeader lbl_8046FA40 = DATA_TABLE(468, 0x14, lbl_8046FA70);
u8 lbl_8046FA70[] = {
#include ".unsorted/lbl_8046FA70.inc"
};

extern u8 lbl_80471F30[];
DataTableHeader lbl_80471F00 = DATA_TABLE(97, 0xA, lbl_80471F30);
u8 lbl_80471F30[] = {
#include ".unsorted/lbl_80471F30.inc"
};
