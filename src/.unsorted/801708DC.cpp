#include ".unsorted/801708DC.hpp"

#include ".unsorted/80024DBC.hpp"
#include ".unsorted/8004D724.hpp"
#include ".unsorted/8016EFCC.hpp"
#include ".unsorted/8022910C.hpp"
#include "ds/battle/battle_constants.hpp"
#include "ds/constants/moves.hpp"
#include "ds/move_table.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GSthread.hpp"

#include <cstring>

#include "common.hpp"

// A range of message numbers.
struct Unk80170B98 {
    /* 0x0 */ int _0; // First message
    /* 0x4 */ int _4; // Number of messages
};

// TODO Name; ended by a negative number, see fn_80174D88
/* 0x8041F9B0 */ static int lbl_8041F9B0[] = {
    0,    0, 288,  2, 288,  2, 288,  2, 203,  2, 1232, 2, 1085, 2, 533, 3, 803,  1, 801, 2, 806, 1, 805, 1,
    809,  1, 808,  1, 812,  1, 811,  1, 813,  1, 1004, 1, 1076, 1, 539, 3, 1030, 3, 635, 3, 908, 3, 296, 3,
    73,   3, 95,   3, 414,  3, 424,  3, 1121, 7, 265,  3, 262,  3, 314, 3, 311,  3, 338, 3, 369, 3, 375, 3,
    1257, 3, 1039, 3, 1060, 3, 1138, 3, 47,   3, 475,  3, 439,  3, 717, 3, -1,   0,
};

// TODO Name; ended by 0, see fn_80170B98
/* 0x8041FB18 */ static Unk80170B98 lbl_8041FB18[] = {
    { 594, 3},
    { 302, 3},
    { 114, 3},
    { 117, 3},
    { 165, 7},
    { 150, 3},
    { 153, 3},
    { 332, 3},
    { 335, 3},
    {1251, 3},
    {  12, 3},
    { 796, 1},
    {1065, 2},
    {1079, 3},
    { 429, 3},
    { 603, 3},
    {1005, 1},
    {1006, 1},
    { 574, 3},
    {  15, 3},
    {  18, 3},
    {  21, 3},
    {  24, 3},
    {  27, 3},
    { 268, 3},
    {1093, 3},
    { 449, 3},
    { 391, 7},
    { 481, 3},
    { 635, 3},
    { 305, 3},
    {1144, 3},
    {1238, 3},
    { 650, 3},
    { 448, 1},
    { 299, 3},
    { 354, 3},
    {1051, 3},
    { 994, 3},
    {1054, 3},
    { 600, 3},
    {   0, 0},
};

// TODO Name; ended by 0, see fn_80170BF0
/* 0x8041FC68 */ static Unk80170B98 lbl_8041FC68[] = {
    { 750, 3},
    { 753, 3},
    { 762, 3},
    { 765, 3},
    {1093, 3},
    { 449, 3},
    {   0, 0},
};

// TODO Name; pairs of a key and a value, see fn_80174DDC
/* 0x8041FCA0 */ static int lbl_8041FCA0[] = {
    1,  40, 6,  33, 10, 22, 12, 44, 30, 27, 31, 26, 32, 23, 33, 30,
    34, 30, 35, 30, 36, 30, 37, 30, 38, 30, 39, 30, 40, 19, 0,  0,
};

// TODO Name; pairs of a key and a value, see fn_80174E30
/* 0x8041FD20 */ static int lbl_8041FD20[] = {
    1,  110, 2,  111, 3,  112, 4,  113, 5,  114, 6,  115, 8,  116, 10, 117, 12, 118, 14, 119, 17, 121,
    18, 122, 29, 124, 31, 125, 32, 126, 34, 127, 35, 128, 36, 129, 37, 130, 38, 131, 39, 132, 0,  0,
};

// Sizes of the commands
/* 0x8041FDD0 */ static u16 lbl_8041FDD0[] = {0, 4, 4, 4, 4, 4, 4, 8, 8, 8, 8, 4, 8, 8,
                                              8, 4, 8, 8, 8, 4, 4, 4, 4, 4, 4, 4, 4, 0};

// Commands of the battle log (the numbers that fn_8016FA4C gets)

// Commands 10 and 11: a message
struct Unk80170D68 {
    /* 0x0 */ u8 _0; // Command
    /* 0x1 */ u8 _1; // Battler
    /* 0x2 */ u16 _2;
    /* 0x4 */ s32 _4; // Message number
};

// Command 14: an animation, or a status change
struct Unk80170C38 {
    /* 0x0 */ u8 _0; // Command
    /* 0x1 */ u8 _1; // Battler
    /* 0x2 */ u8 _2; // Kind
    /* 0x3 */ u8 _3;
    /* 0x4 */ u16 _4;
};

// Commands 17 and 18: a loss or a gain of HP
struct Unk80170CC4 {
    /* 0x0 */ u8 _0;  // Command
    /* 0x1 */ u8 _1;  // Battler
    /* 0x2 */ u16 _2; // HP before the change
    /* 0x4 */ u16 _4; // Maximum HP
    /* 0x6 */ u16 _6; // Amount
};

s32 fn_801709B4(Unk80170EE8 *arg0, Unk8000EC58 *arg1, BOOL arg2);
BOOL fn_80171194(Unk80035CB0Sub *arg0, Unk80170EE8 *arg1);
void fn_80171A98(Unk80035CB0Sub *arg0, Unk80170EE8 *arg1);
BOOL fn_801727B0(Unk8002267C *arg0, Unk80035CB0Sub *arg1, Unk80170EE8 *arg2);
void fn_80173ACC(Unk80035CB0Sub *arg0, Unk80170EE8 *arg1);
void fn_80173E24(Unk80035CB0Sub *arg0, Unk80170EE8 *arg1);
u8 fn_801740E0(Unk80035CB0Sub *arg0, Unk80170EE8 *arg1, u8 arg2);
void fn_80174530(Unk80035CB0Sub *arg0, Unk80170EE8 *arg1);
u8 fn_80174640(Unk80035CB0Sub *arg0, Unk80170EE8 *arg1, u8 arg2, s32 *arg3);
u8 fn_80174688(Unk80035CB0Sub *arg0, Unk80170EE8 *arg1, u8 arg2, s32 *arg3);
u8 fn_801747A8(Unk80035CB0Sub *arg0, Unk80170EE8 *arg1, u8 arg2, s32 *arg3);
s32 fn_80174D88(s32 arg0);
u32 fn_80174DDC(u32 arg0);
u16 fn_80174E30(u32 arg0);
u32 fn_80174E74(const u8 *arg0);
s32 fn_80174EF0(Unk80035CB0Sub *arg0, Unk80170EE8 *arg1, s32 arg2);
s32 fn_80175194(Unk80035CB0Sub *arg0, Unk80170EE8 *arg1);
u8 fn_80175D54(Unk80035CB0Sub *arg0, Unk80170EE8 *arg1, u8 arg2);
BOOL fn_80176050(Unk80035CB0Sub *arg0, Unk80170EE8 *arg1);
void fn_8017620C(Unk80035CB0Sub *arg0, Unk80170EE8 *arg1);

// TODO Name: whether the move charges in its first turn
BOOL fn_801708DC(u16 move) {
    u16 effect = MoveTable_LoadParam(move, MOVEATTRIBUTE_EFFECT);
    if (effect == 39 || effect == 75 || effect == 145 || effect == 151 || effect == BATTLE_EFFECT_FLY ||
        effect == 255 || effect == 256 || effect == 263 || effect == 272) {
        return TRUE;
    }
    return FALSE;
}

// TODO Name: whether the move drains HP
BOOL fn_80170958(u32 move) {
    if (move == MOVE_DREAM_EATER || move == MOVE_ABSORB || move == MOVE_MEGA_DRAIN || move == MOVE_LEECH_LIFE ||
        move == MOVE_GIGA_DRAIN || move == MOVE_DRAIN_PUNCH) {
        return TRUE;
    }
    return FALSE;
}

// TODO Name: returns the command after the given one
const u8 *fn_80170998(const u8 *command) {
    return command + lbl_8041FDD0[*command];
}

// TODO Name: adds an entry to the table, linked to the previous one when arg2 is set. Returns its index.
s32 fn_801709B4(Unk80170EE8 *arg0, Unk8000EC58 *arg1, BOOL arg2) {
    if (arg0->_04 == NULL) {
        arg0->_04 = new Unk8000EC58[32];
        memset(arg0->_04, 0, sizeof(Unk8000EC58) * 32);
        arg0->_1E = 0;
    }
    if (arg2) {
        arg0->_04[arg0->_1E - 1]._01 = arg0->_1E;
    }
    Unk8000EC58 *entry = &arg0->_04[arg0->_1E];
    *entry = *arg1;
    entry->_01 = 0xFF;
    return arg0->_1E++;
}

// TODO Name: adds an entry to the list that starts at the entry arg2 (0xFF for none). Returns the start of the list.
u8 fn_80170AC0(Unk80170EE8 *arg0, Unk8000EC58 *arg1, u8 arg2) {
    if (arg2 == 0xFF) {
        arg2 = fn_801709B4(arg0, arg1, FALSE);
    } else {
        fn_801709B4(arg0, arg1, TRUE);
    }
    return arg2;
}

// TODO Name: returns the next command of the kind arg2
u8 *fn_80170B0C(u8 *command, Unk80170EE8 *arg1, u32 arg2, BOOL advance) {
    s32 size;
    while (TRUE) {
        if (*command == arg2) {
            return command;
        }
        size = lbl_8041FDD0[*command];
        command += size;
        if (advance) {
            arg1->_0C += size;
        }
    }
}

// TODO Name: returns how many commands there are before the next one of the kind arg2, or 0 when there is none
s32 fn_80170B48(const u8 *command, Unk80170EE8 *arg1, u32 arg2) {
    const u8 *end = arg1->_00 + arg1->_08 - 1;
    s32 count = 0;
    do {
        if (*command == arg2) {
            return count;
        }
        command += lbl_8041FDD0[*command];
        count++;
    } while (command < end);
    return 0;
}

// TODO Name: whether the message arg0 is in the range of lbl_8041FB18 that starts at arg1
BOOL fn_80170B98(s32 arg0, s32 arg1) {
    const Unk80170B98 *range = lbl_8041FB18;
    while (TRUE) {
        if (range->_0 == 0) {
            return FALSE;
        }
        if (range->_0 == arg1) {
            if (arg0 >= arg1 && arg0 < arg1 + range->_4) {
                return TRUE;
            }
            return FALSE;
        }
        range++;
    }
}

// TODO Name: whether the message is in a range of lbl_8041FC68
BOOL fn_80170BF0(s32 arg0) {
    const Unk80170B98 *range = lbl_8041FC68;
    while (TRUE) {
        if (range->_0 == 0) {
            return FALSE;
        }
        if (arg0 >= range->_0 && arg0 <= range->_0 + range->_4) {
            return TRUE;
        }
        range++;
    }
}

// TODO Name: returns the kind of the animation, which depends on the status
u8 fn_80170C38(const u8 *command) {
    const Unk80170C38 *data = (const Unk80170C38 *)command;
    switch (data->_4) {
        case 1:
        case 4:  return data->_2 == 12 ? 102 : 106;
        case 2:
        case 5:
        case 7:  return data->_2 == 12 ? 103 : 107;
        case 3:  return data->_2 == 12 ? 104 : 108;
        case 6:  return data->_2 == 12 ? 105 : 109;
        default: return data->_2;
    }
}

// TODO Name: reads a gain of HP. Returns the next command, as the functions below.
u8 *fn_80170CC4(u8 *command, Unk8000EC58 *arg1, Unk80170EE8 *arg2) {
    const Unk80170CC4 *data = (const Unk80170CC4 *)command;
    arg1->_00 = data->_1;
    u16 hp = data->_2;
    arg1->_14 = hp;
    u16 maxHp = data->_4;
    arg1->_18 = maxHp;
    hp += data->_6;
    arg1->_16 = hp;
    if (hp > maxHp) {
        arg1->_16 = maxHp;
    }
    arg1->_02 = 3;
    arg2->_0C += sizeof(*data);
    return command + sizeof(*data);
}

// TODO Name: reads a loss of HP
u8 *fn_80170D14(u8 *command, Unk8000EC58 *arg1, Unk80170EE8 *arg2) {
    const Unk80170CC4 *data = (const Unk80170CC4 *)command;
    arg1->_00 = data->_1;
    u16 hp = data->_2;
    arg1->_14 = hp;
    arg1->_18 = data->_4;
    if (hp < data->_6) {
        arg1->_16 = 0;
    } else {
        arg1->_16 = hp - data->_6;
    }
    arg1->_02 = 3;
    arg2->_0C += sizeof(*data);
    return command + sizeof(*data);
}

// TODO Name: reads a message into the first or the second one of the entry
u8 *fn_80170D68(u8 *command, Unk8000EC58 *arg1, Unk80170EE8 *arg2, BOOL second, BOOL setBattler) {
    const Unk80170D68 *data = (const Unk80170D68 *)command;
    if (setBattler) {
        arg1->_00 = data->_1;
    }
    if (second) {
        arg1->_08 = data->_2;
        arg1->_0c[1] = data->_4;
    } else {
        arg1->_06 = data->_2;
        arg1->_0c[0] = data->_4;
    }
    arg2->_0C += sizeof(*data);
    return command + sizeof(*data);
}

// TODO Name: reads a command 15 and the message after it
u8 *fn_80170DB8(u8 *command, Unk8000EC58 *arg1, Unk80170EE8 *arg2) {
    arg1->_00 = command[1];
    arg1->_04 = 100;
    arg2->_0C += 4;
    command += 4;
    const Unk80170D68 *data = (const Unk80170D68 *)command;
    arg1->_06 = data->_2;
    arg1->_0c[0] = data->_4;
    arg2->_0C += sizeof(*data);
    return command + sizeof(*data);
}

// TODO Name: reads a loss of HP of a target of the move
u8 *fn_80170DF8(u8 *command, Unk8002267C *arg1, Unk80170EE8 *arg2, s32 type) {
    const Unk80170CC4 *data = (const Unk80170CC4 *)command;
    u16 hp = data->_2;
    arg1->_02 = hp;
    arg1->_06 = data->_4;
    if (hp < data->_6) {
        arg1->_04 = 0;
    } else {
        arg1->_04 = hp - data->_6;
    }
    if (type != 0) {
        arg1->_01 = type;
    } else {
        arg1->_01 = MoveTable_LoadParam(arg2->_18, MOVEATTRIBUTE_TYPE);
    }
    arg2->_0C += sizeof(*data);
    return command + sizeof(*data);
}

// TODO Name: reads a gain of HP of a target of the move
u8 *fn_80170E98(u8 *command, Unk8002267C *arg1, Unk80170EE8 *arg2) {
    const Unk80170CC4 *data = (const Unk80170CC4 *)command;
    arg1->_00 = data->_1;
    u16 hp = data->_2;
    arg1->_02 = hp;
    u16 maxHp = data->_4;
    arg1->_06 = maxHp;
    hp += data->_6;
    arg1->_04 = hp;
    if (hp > maxHp) {
        arg1->_04 = maxHp;
    }
    arg1->_01 = 0x20;
    arg2->_0C += sizeof(*data);
    return command + sizeof(*data);
}

static inline void setEntry(Unk80035CB0 *battle, s32 index, const Unk8000EC58 *entry) {
    if (index >= 0 && index < 32) {
        memcpy(&battle->_4e0[index], entry, sizeof(*entry));
    }
}

// TODO Name: reads the commands up to the next thing to show, and copies it to the battle
int fn_80170EE8(Unk80170EE8 *arg0, Unk80035CB0 *battle) {
    Unk80035CB0Sub action;
    memset(&action, 0, sizeof(action));
    action._24 = 0xFF;
    action._26 = 0xFF;
    action._27 = 0xFF;
    for (s32 i = 0; i < 4; i++) {
        action._2c[i]._00 = 0xFF;
        action._2c[i]._0B = 0xFF;
        action._2c[i]._36 = 0xFF;
        action._2c[i]._18[0] = 0xFF;
        action._2c[i]._18[1] = 0xFF;
        action._2c[i]._18[2] = 0xFF;
        action._2c[i]._18[3] = 0xFF;
    }
    arg0->_10 = 0;
    arg0->_21 = 0;
    if (arg0->_14 & 0x10000) {
        arg0->_14 &= ~0x10000;
        if (fn_80175194(&action, arg0) != 0) {
            arg0->_10 |= 0x2;
            action._02 = 0x1001;
            action._24 = 0;
        } else if (arg0->_14 & 0x10000) {
            return 0;
        }
    }
    if (arg0->_14 & 0x8000) {
        fn_80176050(&action, arg0);
        arg0->_14 &= ~0x8000;
    }
    if (arg0->_14 & 0x40000) {
        action._04 |= 0x8;
        if (!fn_80176050(&action, arg0)) {
            arg0->_14 &= ~0x40000;
        }
    }
    if (!(arg0->_14 & 0x1)) {
        action._24 = fn_801740E0(&action, arg0, action._24);
        if (action._24 != 0xFF) {
            arg0->_10 |= 0x2;
            action._02 = 0x1000;
        }
    }
    if (!(arg0->_10 & 0x2) && fn_80171194(&action, arg0)) {
        fn_80035E50(battle, arg0->_1B - 1);
    }
    if (arg0->_10 & 0x2) {
        if (arg0->_1E != 0) {
            action._25 = arg0->_1E;
        }
        memcpy(&battle->_860, &action, sizeof(action));
        if (arg0->_1E != 0) {
            const Unk8000EC58 *entries = arg0->_04;
            for (int i = 0; i < arg0->_1E; i++, entries++) {
                setEntry(battle, i, entries);
            }
            delete arg0->_04;
            arg0->_04 = NULL;
            arg0->_1E = 0;
        }
        arg0->_1C = 0;
        arg0->_1D = 0;
    }
    return 0;
}

// TODO Name: reads the commands up to the end of an action. Returns TRUE when a turn starts.
BOOL fn_80171194(Unk80035CB0Sub *arg0, Unk80170EE8 *arg1) {
    BOOL done = FALSE;
    BOOL result = FALSE;
    u8 *command = arg1->_00 + arg1->_0C;
    while (!done) {
        if (arg1->_08 == arg1->_0C) {
            break;
        }
        switch (*command) {
            case 1:
                arg1->_1B = command[1] + 1;
                arg1->_14 |= 0x1;
                arg1->_10 |= 0x1;
                result = TRUE;
                arg1->_0C += 4;
                fn_80174530(arg0, arg1);
                if (arg0->_26 != 0xFF) {
                    arg1->_10 |= 0x2;
                    done = TRUE;
                }
                command = arg1->_00 + arg1->_0C;
                break;
            case 3:
                arg1->_14 |= 0x2;
                arg1->_1C = arg0->_05 = command[1];
                arg1->_1D = 0xFF;
                command += 4;
                arg1->_0C += 4;
                break;
            case 10: {
                s32 move = fn_80170B48(command, arg1, 5);
                s32 turnEnd = fn_80170B48(command, arg1, 4);
                if ((move != 0 && turnEnd == 0) || (move != 0 && move < turnEnd)) {
                    fn_80173E24(arg0, arg1);
                    command = arg1->_00 + arg1->_0C;
                } else {
                    fn_80173ACC(arg0, arg1);
                    command = arg1->_00 + arg1->_0C;
                    arg1->_10 |= 0x2;
                    arg0->_02 = 0x1002;
                    arg1->_14 |= 0x200;
                    arg0->_06 = 3;
                }
                break;
            }
            case 5: {
                arg1->_14 |= 0x4;
                u16 move = ((Unk80170D68 *)command)->_2;
                arg0->_02 = move;
                arg1->_18 = move;
                if (MoveTable_LoadParam(move, MOVEATTRIBUTE_CLASS) == 2) {
                    arg1->_14 |= 0x80;
                }
                arg1->_0C += 4;
                fn_80171A98(arg0, arg1);
                if (arg1->_14 & 0x4000) {
                    arg1->_14 &= ~0x4000;
                    done = TRUE;
                }
                if (arg1->_14 & 0x20000) {
                    arg1->_14 &= ~0x20000;
                    done = TRUE;
                }
                if (!(arg1->_14 & 0x400) && (arg1->_14 & 0x200)) {
                    arg0->_02 = 0x1002;
                    arg0->_06 = 2;
                }
                command = arg1->_00 + arg1->_0C;
                break;
            }
            case 25: {
                arg1->_14 |= 0x4;
                arg1->_14 &= ~0x400;
                arg1->_14 &= ~0x80;
                arg1->_1C = arg0->_05 = command[1];
                u16 move = ((Unk80170D68 *)command)->_2;
                arg0->_02 = move;
                arg1->_18 = move;
                if (MoveTable_LoadParam(move, MOVEATTRIBUTE_CLASS) == 2) {
                    arg1->_14 |= 0x80;
                }
                arg1->_0C += 4;
                fn_80171A98(arg0, arg1);
                if (arg1->_14 & 0x4000) {
                    arg1->_14 &= ~0x4000;
                    done = TRUE;
                }
                if (arg1->_14 & 0x20000) {
                    arg1->_14 &= ~0x20000;
                    done = TRUE;
                }
                if (!(arg1->_14 & 0x400) && (arg1->_14 & 0x200)) {
                    arg0->_02 = 0x1002;
                    arg0->_06 = 2;
                }
                command = arg1->_00 + arg1->_0C;
                break;
            }
            case 6:
                if (arg1->_14 & 0x4) {
                    arg1->_10 |= 0x2;
                }
                command += 4;
                arg1->_0C += 4;
                break;
            case 24:
                arg1->_10 |= 0x80;
                arg1->_22 = command[1];
                arg1->_0C += 4;
                arg0->_24 = fn_80175D54(arg0, arg1, arg0->_24);
                command = arg1->_00 + arg1->_0C;
                if (arg1->_14 & 0x2) {
                    arg0->_24 = fn_801740E0(arg0, arg1, arg0->_24);
                    command = arg1->_00 + arg1->_0C;
                    if (arg0->_24 != 0xFF) {
                        arg1->_10 |= 0x2;
                        arg0->_02 = 0x1000;
                    }
                } else if (arg1->_14 & 0x4000) {
                    arg0->_24 = fn_80175D54(arg0, arg1, arg0->_24);
                    command = arg1->_00 + arg1->_0C;
                    if (arg0->_24 != 0xFF) {
                        arg1->_10 |= 0x2;
                        arg0->_02 = 0x1001;
                    }
                }
                break;
            case 21:
                arg1->_0C += 4;
                if (fn_80175194(arg0, arg1) != 0) {
                    arg1->_10 |= 0x2;
                    arg0->_02 = 0x1001;
                    arg0->_24 = 0;
                }
                if (arg1->_14 & 0x10000) {
                    done = TRUE;
                }
                command = arg1->_00 + arg1->_0C;
                break;
            case 7:
                if (command[8] == 10 && fn_80170B98(((Unk80170D68 *)(command + 8))->_4, 574)) {
                    arg0->_07 = 2;
                    arg0->_08 = ((Unk80170D68 *)command)->_2;
                    arg0->_05 = command[1];
                    command += 8;
                    arg1->_0C += 8;
                    arg0->_2c[0]._00 = arg0->_05;
                    arg0->_2c[0]._1C = ((Unk80170D68 *)command)->_2;
                    arg0->_2c[0]._20 = ((Unk80170D68 *)command)->_4;
                    arg0->_2c[0]._34 |= 0x1;
                    command += 8;
                    arg1->_0C += 8;
                } else if (command[8] == 12 && command[16] == 10 && ((Unk80170D68 *)(command + 16))->_4 == 580) {
                    arg0->_2c[0]._37 |= 0x1;
                    arg0->_2c[0]._37 |= command[1] << 1;
                    arg0->_07 = 2;
                    arg0->_08 = ((Unk80170D68 *)command)->_2;
                    command += 8;
                    arg1->_0C += 8;
                    while (TRUE) {
                        if (((Unk80170D68 *)(command + 8))->_4 != 580) {
                            break;
                        }
                        Unk8000EC58 entry;
                        arg1->_0C += 8;
                        memset(&entry, 0, sizeof(entry));
                        entry._00 = command[9];
                        entry._02 = 2;
                        entry._04 = 0;
                        command = fn_80170D68(command + 8, &entry, arg1, FALSE, TRUE);
                        arg0->_2c[0]._36 = fn_80170AC0(arg1, &entry, arg0->_2c[0]._36);
                        arg0->_05 = entry._00;
                    }
                } else {
                    s32 sendOut = fn_80170B48(command, arg1, 24);
                    s32 turnEnd = fn_80170B48(command, arg1, 4);
                    if ((sendOut != 0 && turnEnd == 0) || (sendOut != 0 && sendOut < turnEnd)) {
                        arg0->_04 |= 0x2;
                        if (fn_80176050(arg0, arg1)) {
                            arg1->_14 |= 0x8000;
                        }
                        done = TRUE;
                    } else {
                        Unk8000EC58 entry;
                        arg0->_07 = 2;
                        arg0->_08 = ((Unk80170D68 *)command)->_2;
                        arg0->_05 = command[1];
                        arg1->_0C += 8;
                        memset(&entry, 0, sizeof(entry));
                        entry._00 = arg0->_05;
                        entry._02 = 2;
                        entry._04 = 0;
                        command = fn_80170D68(command + 8, &entry, arg1, FALSE, FALSE);
                        arg0->_24 = fn_80170AC0(arg1, &entry, arg0->_24);
                        arg1->_10 |= 0x2;
                        arg0->_02 = 0x1002;
                        arg0->_06 = 2;
                    }
                }
                break;
            case 14:
                switch (command[2]) {
                    case 10: {
                        Unk8000EC58 entry;
                        memset(&entry, 0, sizeof(entry));
                        switch (((Unk80170C38 *)command)->_4) {
                            case 51:
                                entry._00 = arg0->_05;
                                entry._02 = 2;
                                entry._04 = 149;
                                arg0->_26 = fn_80170AC0(arg1, &entry, arg0->_26);
                                command += 8;
                                arg1->_0C += 8;
                                break;
                            case 44:
                                entry._00 = arg0->_05;
                                entry._02 = 2;
                                entry._04 = 10;
                                arg1->_0C += 8;
                                command = fn_80170D68(command + 8, &entry, arg1, FALSE, FALSE);
                                arg0->_26 = fn_80170AC0(arg1, &entry, arg0->_26);
                                break;
                            default:
                                arg0->_24 = fn_801747A8(arg0, arg1, arg0->_24, NULL);
                                command = arg1->_00 + arg1->_0C;
                                break;
                        }
                        break;
                    }
                    case 12: {
                        Unk8000EC58 entry;
                        memset(&entry, 0, sizeof(entry));
                        entry._04 = fn_80170C38(command);
                        entry._00 = arg0->_05;
                        entry._02 = 2;
                        command += 8;
                        arg1->_0C += 8;
                        if (*command == 10) {
                            command = fn_80170D68(command, &entry, arg1, FALSE, FALSE);
                        }
                        arg0->_24 = fn_80170AC0(arg1, &entry, arg0->_24);
                        break;
                    }
                    case 11:
                    default:
                        arg0->_24 = fn_801740E0(arg0, arg1, arg0->_24);
                        command = arg1->_00 + arg1->_0C;
                        break;
                }
                break;
            case 4:
                arg1->_0C += 4;
                command += 4;
                done = TRUE;
                arg1->_14 &= ~0x3EBE;
                if (*command == 21) {
                    arg1->_10 |= 0x40;
                }
                break;
            case 2:
                done = TRUE;
                arg1->_14 &= ~0x1;
                arg1->_14 &= ~0x4000;
                arg1->_0C += 4;
                command += 4;
                arg1->_10 |= 0x10;
                break;
            case 23:
                done = TRUE;
                arg1->_10 |= 0x22;
                arg1->_0C += 4;
                command += 4;
                break;
        }
    }
    return result;
}

// TODO Name: reads a move
void fn_80171A98(Unk80035CB0Sub *arg0, Unk80170EE8 *arg1) {
    Unk8000EC58 entry;
    u8 *command = arg1->_00 + arg1->_0C;
    memset(&entry, 0, sizeof(entry));
    if (fn_801708DC(arg0->_02) && *command == 12 && command[8] == 10) {
        arg1->_14 |= 0x400;
        command += 8;
        arg1->_0C += 8;
        arg0->_0A = ((Unk80170D68 *)command)->_2;
        arg0->_10 = ((Unk80170D68 *)command)->_4;
        command += 8;
        arg1->_0C += 8;
        if (*command == 14 && command[2] == 12) {
            entry._02 = 2;
            entry._04 = fn_80170C38(command);
            entry._00 = command[1];
            arg1->_0C += 8;
            command = fn_80170D68(command + 8, &entry, arg1, FALSE, FALSE);
            arg0->_27 = fn_80170AC0(arg1, &entry, arg0->_27);
            memset(&entry, 0, sizeof(entry));
        }
        if (*command == 6) {
            arg0->_04 = 1;
            return;
        }
        if (*command == 14) {
            if (command[2] == 10) {
                if (((Unk80170C38 *)command)->_4 == 98) {
                    entry._04 = 10;
                    arg1->_0C += 8;
                    command = fn_80170D68(command + 8, &entry, arg1, FALSE, FALSE);
                    entry._00 = arg0->_05;
                    arg0->_27 = fn_80170AC0(arg1, &entry, arg0->_27);
                    memset(&entry, 0, sizeof(entry));
                    arg0->_04 = 2;
                } else {
                    command += 8;
                    arg1->_0C += 8;
                }
            } else {
                command += 8;
                arg1->_0C += 8;
            }
        }
    }
    BOOL done = FALSE;
    while (!done) {
        switch (*command) {
            case 20:
                arg1->_14 |= 0x200;
                arg0->_2c[arg1->_21]._00 = arg1->_20 = command[1];
                arg0->_2c[arg1->_21]._01 = 48;
                command += 4;
                arg1->_0C += 4;
                break;
            case 7:
                arg0->_07 = 2;
                arg0->_08 = ((Unk80170D68 *)command)->_2;
                command += 8;
                arg1->_0C += 8;
                break;
            case 12: {
                Unk8002267C *target;
                arg1->_14 |= 0x400;
                if (arg0->_02 == 0x1002) {
                    arg0->_02 = arg1->_18;
                    arg0->_06 = 0;
                }
                switch (((Unk80170D68 *)command)->_2) {
                    case 0x300:
                        arg1->_0C += 8;
                        fn_801727B0(&arg0->_2c[0], arg0, arg1);
                        if (arg1->_14 & 0x20000) {
                            done = TRUE;
                            arg1->_10 |= 0x2;
                        }
                        command = arg1->_00 + arg1->_0C;
                        break;
                    case 0x100:
                    case 0x200:
                        if (arg1->_14 & 0x80) {
                            arg1->_0C += 8;
                            int index = arg1->_21;
                            arg1->_14 |= 0x10;
                            do {
                                target = &arg0->_2c[index++];
                                target->_01 = 48;
                            } while (!fn_801727B0(target, arg0, arg1));
                            command = arg1->_00 + arg1->_0C;
                            arg1->_14 &= ~0x10;
                        } else {
                            arg1->_0C += 8;
                            int index = arg1->_21;
                            arg1->_14 |= 0x10;
                            do {
                                target = &arg0->_2c[index++];
                            } while (!fn_801727B0(target, arg0, arg1));
                            command = arg1->_00 + arg1->_0C;
                            arg1->_14 &= ~0x10;
                        }
                        break;
                    default:
                        if (command[1] != 0) {
                            arg0->_2c[0]._00 = ((Unk80170D68 *)command)->_2;
                            target = &arg0->_2c[0];
                            arg1->_0C += 8;
                            arg1->_14 |= 0x2000;
                            while (!fn_801727B0(target, arg0, arg1)) {
                                if (!(arg1->_14 & 0x8)) {
                                    arg1->_14 |= 0x8;
                                    arg1->_14 &= ~0x2000;
                                }
                                target->_08++;
                            }
                            arg1->_14 &= ~0x8;
                            command = arg1->_00 + arg1->_0C;
                        } else {
                            target = &arg0->_2c[0];
                            target->_00 = ((Unk80170D68 *)command)->_2;
                            arg1->_0C += 8;
                            if (arg1->_14 & 0x80) {
                                target->_01 = 48;
                            }
                            if (arg1->_18 == MOVE_BRICK_BREAK) {
                                target->_34 = command[5];
                            }
                            fn_801727B0(target, arg0, arg1);
                            if (arg1->_14 & 0x40) {
                                fn_801727B0(&arg0->_2c[1], arg0, arg1);
                            }
                            if (arg1->_14 & 0x24000) {
                                done = TRUE;
                                arg1->_10 |= 0x2;
                            }
                            command = arg1->_00 + arg1->_0C;
                        }
                        break;
                }
                break;
            }
            case 10:
                if (arg1->_14 & 0x200) {
                    s32 message = ((Unk80170D68 *)command)->_4;
                    if (fn_80170B98(message, 268)) {
                        command = fn_80170D68(command, &entry, arg1, FALSE, FALSE);
                        fn_80170D14(command, &entry, arg1);
                        entry._04 = 136;
                        entry._02 = 1;
                        arg0->_24 = fn_80170AC0(arg1, &entry, arg0->_24);
                        memset(&entry, 0, sizeof(entry));
                        fn_80174640(arg0, arg1, 0, NULL);
                        command = arg1->_00 + arg1->_0C;
                        if (*command == 15) {
                            command = fn_80170DB8(command, &entry, arg1);
                            arg0->_24 = fn_80170AC0(arg1, &entry, arg0->_24);
                            memset(&entry, 0, sizeof(entry));
                        }
                    } else if (fn_80170B98(message, 448)) {
                        arg0->_0A = ((Unk80170D68 *)command)->_2;
                        arg0->_10 = ((Unk80170D68 *)command)->_4;
                        command += 8;
                        arg1->_0C += 8;
                    } else if (fn_80170B98(message, 994)) {
                        Unk8000EC58 text;
                        memset(&text, 0, sizeof(text));
                        text._00 = arg0->_05;
                        text._02 = 2;
                        text._04 = 0;
                        command = fn_80170D68(command, &text, arg1, FALSE, FALSE);
                        arg0->_24 = fn_80170AC0(arg1, &text, arg0->_24);
                    } else if (fn_80170B98(message, 600)) {
                        arg0->_18 = ((Unk80170D68 *)command)->_2;
                        arg0->_1C = message;
                        command += 8;
                        arg1->_0C += 8;
                    } else {
                        if (fn_80170B98(message, 12) || fn_80170B98(message, 796)) {
                            arg0->_18 = ((Unk80170D68 *)command)->_2;
                            arg0->_1C = message;
                        } else {
                            if (arg0->_2c[arg1->_21]._00 == 0xFF) {
                                arg0->_2c[arg1->_21]._00 = command[1];
                            }
                            if (arg0->_2c[arg1->_21]._1C == 0) {
                                arg0->_2c[arg1->_21]._1C = ((Unk80170D68 *)command)->_2;
                                arg0->_2c[arg1->_21]._20 = message;
                            } else if (arg0->_2c[arg1->_21]._1E == 0) {
                                arg0->_2c[arg1->_21]._1E = ((Unk80170D68 *)command)->_2;
                                arg0->_2c[arg1->_21]._24 = message;
                            } else {
                                command = fn_80170D68(command, &entry, arg1, FALSE, FALSE);
                                entry._02 = 2;
                                entry._00 = arg0->_2c[arg1->_21]._00;
                                arg0->_2c[arg1->_21]._0B = fn_80170AC0(arg1, &entry, arg0->_2c[arg1->_21]._0B);
                                break;
                            }
                        }
                        command += 8;
                        arg1->_0C += 8;
                    }
                } else if (arg1->_18 == MOVE_BEAT_UP) {
                    fn_8017620C(arg0, arg1);
                    arg1->_10 |= 0x2;
                    command = arg1->_00 + arg1->_0C;
                } else if ((arg1->_18 == MOVE_SLEEP_TALK || arg1->_18 == MOVE_SNORE) &&
                           fn_80170B98(((Unk80170D68 *)command)->_4, 299)) {
                    command = fn_80170D68(command, &entry, arg1, FALSE, FALSE);
                    entry._02 = 2;
                    entry._04 = 1;
                    entry._00 = command[1];
                    arg0->_26 = fn_80170AC0(arg1, &entry, arg0->_26);
                    command += 8;
                    arg1->_0C += 8;
                } else {
                    s32 hit = fn_80170B48(command, arg1, 12);
                    s32 turnEnd = fn_80170B48(command, arg1, 4);
                    s32 next;
                    if (hit != 0 && hit < turnEnd && ((next = fn_80170B48(command, arg1, 26)) == 0 || next > hit)) {
                        if (arg0->_0A == 0) {
                            arg0->_0A = ((Unk80170D68 *)command)->_2;
                            arg0->_10 = ((Unk80170D68 *)command)->_4;
                        } else if (arg0->_0C == 0) {
                            arg0->_0C = ((Unk80170D68 *)command)->_2;
                            arg0->_14 = ((Unk80170D68 *)command)->_4;
                        }
                        command += 8;
                        arg1->_0C += 8;
                    } else {
                        arg1->_14 |= 0x200;
                        if (arg1->_1C == command[1] && !(arg0->_2c[arg1->_21]._34 & 0x1)) {
                            arg0->_18 = ((Unk80170D68 *)command)->_2;
                            arg0->_1C = ((Unk80170D68 *)command)->_4;
                        } else if (fn_80170B98(((Unk80170D68 *)command)->_4, 1144) ||
                                   fn_80170B98(((Unk80170D68 *)command)->_4, 448)) {
                            arg0->_0A = ((Unk80170D68 *)command)->_2;
                            arg0->_10 = ((Unk80170D68 *)command)->_2;
                        } else {
                            arg0->_2c[arg1->_21]._00 = command[1];
                            arg0->_2c[arg1->_21]._01 = 48;
                            if (arg0->_2c[arg1->_21]._1C == 0) {
                                arg0->_2c[arg1->_21]._1C = ((Unk80170D68 *)command)->_2;
                                arg0->_2c[arg1->_21]._20 = ((Unk80170D68 *)command)->_4;
                            } else if (arg0->_2c[arg1->_21]._1E == 0) {
                                arg0->_2c[arg1->_21]._1E = ((Unk80170D68 *)command)->_2;
                                arg0->_2c[arg1->_21]._24 = ((Unk80170D68 *)command)->_4;
                            }
                        }
                        command += 8;
                        arg1->_0C += 8;
                    }
                }
                break;
            case 14:
                switch (command[2]) {
                    case 25:
                        entry._04 = command[2];
                        arg1->_0C += 8;
                        command = fn_80170D14(command + 8, &entry, arg1);
                        command = fn_80170D68(command, &entry, arg1, FALSE, FALSE);
                        arg0->_24 = fn_80170AC0(arg1, &entry, arg0->_24);
                        memset(&entry, 0, sizeof(entry));
                        break;
                    case 12:
                        entry._00 = command[1];
                        entry._04 = 104;
                        entry._02 = 2;
                        arg1->_0C += 8;
                        command = fn_80170D68(command + 8, &entry, arg1, FALSE, FALSE);
                        arg0->_2c[arg1->_21]._0B = fn_80170AC0(arg1, &entry, arg0->_2c[arg1->_21]._0B);
                        arg0->_2c[arg1->_21]._01 = 48;
                        memset(&entry, 0, sizeof(entry));
                        arg0->_02 = 0x1002;
                        arg0->_06 = 2;
                        break;
                    case 10:
                        arg0->_24 = fn_801747A8(arg0, arg1, arg0->_24, NULL);
                        command = arg1->_00 + arg1->_0C;
                        break;
                    default:
                        arg0->_24 = fn_801740E0(arg0, arg1, arg0->_24);
                        command = arg1->_00 + arg1->_0C;
                        break;
                }
                break;
            case 25:
                done = TRUE;
                arg1->_14 |= 0x20000;
                arg1->_10 |= 0x2;
                break;
            case 18:
                if (fn_80170B98(((Unk80170D68 *)(command + 8))->_4, 635)) {
                    command = fn_80170CC4(command, &entry, arg1);
                    entry._04 = 14;
                    command = fn_80170D68(command, &entry, arg1, FALSE, FALSE);
                    arg0->_2c[arg1->_21]._0B = fn_80170AC0(arg1, &entry, arg0->_2c[arg1->_21]._0B);
                    arg0->_2c[arg1->_21]._01 = 48;
                    memset(&entry, 0, sizeof(entry));
                    arg0->_02 = 0x1002;
                    arg0->_06 = 2;
                } else {
                    command += 8;
                    arg1->_0C += 8;
                }
                break;
            case 15:
                command = fn_80170DB8(command, &entry, arg1);
                arg0->_24 = fn_80170AC0(arg1, &entry, arg0->_24);
                memset(&entry, 0, sizeof(entry));
                break;
            case 26:
                command += 4;
                arg1->_21++;
                arg1->_0C += 4;
                break;
            case 6: done = TRUE; break;
            case 23:
                done = TRUE;
                command += 4;
                arg1->_10 |= 0x22;
                break;
        }
    }
}

// Adds an entry to the list of the current hit, or to the one of all hits
static inline void addTargetEntry(Unk8002267C *target, Unk80170EE8 *reader, Unk8000EC58 *entry) {
    if ((reader->_14 & 0x2008) && !(reader->_14 & 0x1000)) {
        target->_18[target->_08] = fn_80170AC0(reader, entry, target->_18[target->_08]);
    } else {
        target->_0B = fn_80170AC0(reader, entry, target->_0B);
    }
}

// TODO Name: reads what a move does to a target. Returns FALSE when another target or hit follows.
BOOL fn_801727B0(Unk8002267C *arg0, Unk80035CB0Sub *arg1, Unk80170EE8 *arg2) {
    Unk8000EC58 entry;
    s32 done = 0;
    BOOL hasTarget = FALSE;
    u8 *command = arg2->_00 + arg2->_0C;
    while (done == 0) {
        if (arg2->_0C == arg2->_08 && (arg2->_18 == MOVE_BATON_PASS || arg2->_18 == MOVE_HEALING_WISH ||
                                       arg2->_18 == MOVE_U_TURN || arg2->_18 == MOVE_LUNAR_DANCE)) {
            arg2->_14 |= 0x4000;
            if (arg2->_18 == MOVE_U_TURN) {
                arg1->_04 = 1;
            }
            return FALSE;
        }
        switch (*command) {
            case 24:
                if (arg2->_18 == MOVE_U_TURN) {
                    arg1->_04 = 1;
                }
                done = 1;
                arg2->_14 |= 0x4000;
                break;
            case 25:
                done = 1;
                arg2->_14 |= 0x20000;
                break;
            case 7:
                if (arg2->_18 == MOVE_U_TURN) {
                    done = 1;
                    arg2->_14 |= 0x44000;
                } else {
                    command += 8;
                    arg2->_0C += 8;
                }
                break;
            case 20:
                hasTarget = TRUE;
                if (arg0->_00 == 0xFF) {
                    arg0->_00 = command[1];
                    arg0->_01 = 48;
                    command += 4;
                    arg2->_0C += 4;
                    if (*command == 10) {
                        s32 message = ((Unk80170D68 *)command)->_4;
                        if (fn_80170B98(message, 18) || fn_80170B98(message, 21) || fn_80170B98(message, 24) ||
                            fn_80170B98(message, 27) || fn_80170B98(message, 15)) {
                            arg0->_1C = ((Unk80170D68 *)command)->_2;
                            arg0->_20 = message;
                            command += 8;
                            arg2->_0C += 8;
                        }
                    }
                } else if (arg0->_00 != command[1]) {
                    done = 1;
                } else if (arg1->_02 == MOVE_BRICK_BREAK || arg1->_02 == MOVE_DEFOG) {
                    arg0->_01 = 48;
                    command += 4;
                    arg2->_0C += 4;
                    if (*command == 10) {
                        memset(&entry, 0, sizeof(entry));
                        entry._00 = arg0->_00;
                        command = fn_80170D68(command, &entry, arg2, FALSE, FALSE);
                        arg0->_0B = fn_80170AC0(arg2, &entry, arg0->_0B);
                    }
                } else if (arg0->_34 & 0x1) {
                    arg0->_01 = 48;
                    command += 4;
                    arg2->_0C += 4;
                    arg0->_1E = ((Unk80170D68 *)command)->_2;
                    arg0->_24 = ((Unk80170D68 *)command)->_4;
                    command += 8;
                    arg2->_0C += 8;
                } else {
                    command += 4;
                    arg2->_0C += 4;
                }
                break;
            case 17:
                if (arg2->_14 & 0x8) {
                    if (arg0->_00 != command[1]) {
                        memset(&entry, 0, sizeof(entry));
                        command = fn_80170D14(command, &entry, arg2);
                        entry._04 = 136;
                        if (*command == 10) {
                            command = fn_80170D68(command, &entry, arg2, FALSE, FALSE);
                        }
                        if (arg2->_14 & 0x1000) {
                            arg0->_0B = fn_80170AC0(arg2, &entry, arg0->_0B);
                        } else {
                            arg0->_18[arg0->_08] = fn_80170AC0(arg2, &entry, arg0->_18[arg0->_08]);
                        }
                    } else {
                        const Unk80170CC4 *data = (const Unk80170CC4 *)command;
                        arg0->_0C[arg0->_08 - 1] = data->_2 < data->_6 ? 0 : (u16)(data->_2 - data->_6);
                        u16 *previous = arg0->_08 > 1 ? &arg0->_0C[arg0->_08 - 2] : &arg0->_04;
                        if (*previous == 0) {
                            *previous = data->_2;
                            arg0->_06 = data->_4;
                        }
                        command += 8;
                        arg2->_14 |= 0x800;
                        arg2->_0C += 8;
                    }
                } else if (arg1->_02 == MOVE_PAIN_SPLIT) {
                    arg0->_00 = command[1];
                    command = fn_80170DF8(command, arg0, arg2, 0);
                    arg2->_14 |= 0x800;
                    if (arg2->_14 & 0x40) {
                        arg2->_14 &= ~0x40;
                    } else {
                        arg2->_14 |= 0x40;
                        if (*command == 17 || *command == 18) {
                            done = 1;
                        }
                    }
                } else {
                    if (arg0->_00 == 0xFF) {
                        arg0->_00 = command[1];
                    }
                    if (arg0->_00 == command[1] && !(arg2->_14 & 0x800)) {
                        command = fn_80170DF8(command, arg0, arg2, 0);
                        arg2->_14 |= 0x800;
                    } else if (arg2->_1C == command[1]) {
                        memset(&entry, 0, sizeof(entry));
                        entry._04 = 136;
                        command = fn_80170D14(command, &entry, arg2);
                        command = fn_80170D68(command, &entry, arg2, FALSE, FALSE);
                        addTargetEntry(arg0, arg2, &entry);
                    } else if (arg2->_14 & 0x10) {
                        done = 1;
                    } else {
                        memset(&entry, 0, sizeof(entry));
                        entry._04 = 136;
                        command = fn_80170D14(command, &entry, arg2);
                        arg0->_0B = fn_80170AC0(arg2, &entry, arg0->_0B);
                    }
                }
                break;
            case 18:
                if (arg2->_14 & 0x80) {
                    command = fn_80170E98(command, arg0, arg2);
                    if (arg1->_02 == MOVE_PAIN_SPLIT) {
                        if (arg2->_14 & 0x40) {
                            arg2->_14 &= ~0x40;
                        } else {
                            arg2->_14 |= 0x40;
                            if (*command == 17 || *command == 18) {
                                done = 1;
                            }
                            break;
                        }
                    }
                    memset(&entry, 0, sizeof(entry));
                    entry._00 = arg0->_00;
                    command = fn_80170D68(command, &entry, arg2, FALSE, FALSE);
                    arg0->_0B = fn_80170AC0(arg2, &entry, arg0->_0B);
                } else {
                    memset(&entry, 0, sizeof(entry));
                    command = fn_80170CC4(command, &entry, arg2);
                    entry._04 = 14;
                    command = fn_80170D68(command, &entry, arg2, FALSE, FALSE);
                    addTargetEntry(arg0, arg2, &entry);
                }
                break;
            case 10: {
                s32 message = ((Unk80170D68 *)command)->_4;
                u8 kind = 0;
                if (message == 780) {
                    kind = 1;
                } else if (message == 779) {
                    kind = 3;
                } else if (message == 774) {
                    kind = 2;
                } else if (message == 775) {
                    kind = 4;
                }
                if (kind != 0) {
                    if (kind == 2 && (arg2->_14 & 0x2008) && !(arg2->_14 & 0x1000)) {
                        arg0->_14[arg0->_08] = kind;
                    } else if (arg0->_09 == 0) {
                        arg0->_09 = kind;
                    } else {
                        arg0->_0A = kind;
                    }
                    command += 8;
                    arg2->_0C += 8;
                } else if (fn_80170B98(message, 481)) {
                    done = 1;
                } else if (message == 799 || message == 807 || message == 810) {
                    memset(&entry, 0, sizeof(entry));
                    command = fn_80170D68(command, &entry, arg2, FALSE, FALSE);
                    entry._00 = 0xFF;
                    arg0->_0B = fn_80170AC0(arg2, &entry, arg0->_0B);
                } else if (fn_80170B98(message, 354) || fn_80170B98(message, 1051)) {
                    memset(&entry, 0, sizeof(entry));
                    if (arg0->_00 == 0xFF) {
                        arg0->_00 = command[1];
                    }
                    command = fn_80170D68(command, &entry, arg2, FALSE, TRUE);
                    addTargetEntry(arg0, arg2, &entry);
                } else if (fn_80170B98(message, 574)) {
                    if (arg0->_34 & 0x1) {
                        done = 1;
                    } else {
                        Unk8000EC58 text;
                        memset(&text, 0, sizeof(text));
                        text._00 = arg1->_05;
                        text._02 = 2;
                        text._04 = 0;
                        command = fn_80170D68(command, &text, arg2, FALSE, FALSE);
                        arg0->_0B = fn_80170AC0(arg2, &text, arg0->_0B);
                    }
                } else if (fn_80170B98(message, 114) || fn_80170B98(message, 302)) {
                    memset(&entry, 0, sizeof(entry));
                    command = fn_80170D68(command, &entry, arg2, FALSE, FALSE);
                    entry._00 = arg0->_00;
                    if (fn_80170B98(message, 114)) {
                        entry._04 = 139;
                    } else {
                        entry._04 = 138;
                    }
                    addTargetEntry(arg0, arg2, &entry);
                } else if (fn_80170B98(message, 391)) {
                    memset(&entry, 0, sizeof(entry));
                    command = fn_80170D68(command, &entry, arg2, FALSE, FALSE);
                    command = fn_80170D14(command, &entry, arg2);
                    entry._04 = 136;
                    arg0->_0B = fn_80170AC0(arg2, &entry, arg0->_0B);
                } else if (fn_80170958(arg1->_02) && fn_80170B98(message, 1054)) {
                    memset(&entry, 0, sizeof(entry));
                    entry._00 = arg1->_05;
                    entry._02 = 2;
                    entry._04 = 0;
                    command = fn_80170D68(command, &entry, arg2, FALSE, FALSE);
                    addTargetEntry(arg0, arg2, &entry);
                } else {
                    memset(&entry, 0, sizeof(entry));
                    entry._02 = 3;
                    entry._04 = 0;
                    command = fn_80170D68(command, &entry, arg2, FALSE, TRUE);
                    addTargetEntry(arg0, arg2, &entry);
                }
                break;
            }
            case 26:
                done = 1;
                command += 4;
                arg2->_0C += 4;
                break;
            case 14:
                if ((arg2->_14 & 0x10) && (arg2->_14 & 0x80) && arg0->_00 == 0xFF) {
                    arg0->_00 = command[1];
                }
                switch (command[2]) {
                    case 10:
                        if (!(arg2->_14 & 0x800) && !(arg2->_14 & 0x80) && (!(arg2->_14 & 0x10) || !hasTarget)) {
                            arg0->_36 = fn_801747A8(arg1, arg2, arg0->_36, NULL);
                        } else if ((arg2->_14 & 0x2008) && !(arg2->_14 & 0x1000)) {
                            arg0->_18[arg0->_08] = fn_801747A8(arg1, arg2, arg0->_18[arg0->_08], NULL);
                        } else {
                            arg0->_0B = fn_801747A8(arg1, arg2, arg0->_0B, NULL);
                        }
                        command = arg2->_00 + arg2->_0C;
                        break;
                    case 12:
                    case 13: {
                        memset(&entry, 0, sizeof(entry));
                        entry._00 = command[1];
                        entry._04 = fn_80170C38(command);
                        entry._02 = 2;
                        arg2->_0C += 8;
                        s32 message = ((Unk80170D68 *)(command + 8))->_4;
                        if (fn_80170B98(message, 449) || fn_80170B98(message, 1093)) {
                            entry._04 = 102;
                        }
                        command = fn_80170D68(command + 8, &entry, arg2, FALSE, FALSE);
                        addTargetEntry(arg0, arg2, &entry);
                        while (*command == 10) {
                            if (!fn_80170BF0(((Unk80170D68 *)command)->_4)) {
                                break;
                            }
                            entry._04 = 0;
                            command = fn_80170D68(command, &entry, arg2, FALSE, FALSE);
                            addTargetEntry(arg0, arg2, &entry);
                        }
                        break;
                    }
                    case 29:
                        if ((arg2->_14 & 0x2008) && !(arg2->_14 & 0x1000)) {
                            arg0->_18[arg0->_08] = fn_80174688(arg1, arg2, arg0->_18[arg0->_08], NULL);
                        } else {
                            arg0->_0B = fn_80174688(arg1, arg2, arg0->_0B, NULL);
                        }
                        command = arg2->_00 + arg2->_0C;
                        break;
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                        memset(&entry, 0, sizeof(entry));
                        entry._04 = command[2];
                        entry._00 = command[1];
                        entry._02 = 2;
                        arg2->_0C += 8;
                        command = fn_80170D68(command + 8, &entry, arg2, FALSE, FALSE);
                        addTargetEntry(arg0, arg2, &entry);
                        break;
                    case 26:
                        memset(&entry, 0, sizeof(entry));
                        entry._04 = 26;
                        entry._00 = command[1];
                        entry._02 = 2;
                        arg2->_0C += 16;
                        command = fn_80170D68(command + 16, &entry, arg2, FALSE, FALSE);
                        addTargetEntry(arg0, arg2, &entry);
                        break;
                    case 14:
                        command += 8;
                        arg2->_0C += 8;
                        break;
                    case 18:
                    case 19:
                    case 20:
                    case 21:
                    case 22:
                        memset(&entry, 0, sizeof(entry));
                        entry._04 = command[2];
                        entry._00 = 0xFF;
                        command += 8;
                        arg2->_0C += 8;
                        if (*command == 10) {
                            command = fn_80170D68(command, &entry, arg2, FALSE, FALSE);
                        }
                        arg0->_0B = fn_80170AC0(arg2, &entry, arg0->_0B);
                        break;
                    case 15:
                    case 16:
                        command += 8;
                        arg2->_0C += 8;
                        break;
                    default:
                        command += 8;
                        arg2->_0C += 8;
                        break;
                }
                break;
            case 22:
                memset(&entry, 0, sizeof(entry));
                entry._04 = 142;
                entry._00 = command[1];
                entry._02 = 2;
                entry._03 = command[2];
                arg2->_0C += 4;
                command = fn_80170D68(command + 4, &entry, arg2, FALSE, FALSE);
                addTargetEntry(arg0, arg2, &entry);
                break;
            case 15:
                memset(&entry, 0, sizeof(entry));
                entry._00 = command[1];
                entry._04 = 100;
                entry._02 = 2;
                command += 4;
                arg2->_0C += 4;
                entry._06 = ((Unk80170D68 *)command)->_2;
                entry._0c[0] = ((Unk80170D68 *)command)->_4;
                command += 8;
                arg2->_0C += 8;
                arg0->_0B = fn_80170AC0(arg2, &entry, arg0->_0B);
                break;
            case 12:
                if (command[1] != 0) {
                    if (command[1] == 1) {
                        arg2->_14 |= 0x1000;
                    }
                    done = 1;
                    command += 8;
                    arg2->_0C += 8;
                } else if ((arg0->_34 & 0x1) || arg1->_02 == MOVE_U_TURN || (arg2->_14 & 0x40000)) {
                    command += 8;
                    arg2->_0C += 8;
                } else if (arg2->_18 == MOVE_THIEF || arg2->_18 == MOVE_COVET) {
                    arg2->_0C += 8;
                    memset(&entry, 0, sizeof(entry));
                    command = fn_80170D68(command + 8, &entry, arg2, FALSE, FALSE);
                    entry._00 = arg1->_05;
                    entry._02 = 0;
                    entry._04 = 10;
                    arg0->_0B = fn_80170AC0(arg2, &entry, arg0->_0B);
                } else {
                    command += 8;
                    arg2->_0C += 8;
                }
                break;
            case 6:
                arg2->_10 |= 0x2;
                done = 2;
                break;
            case 23:
                arg2->_10 |= 0x20;
                done = 2;
                break;
        }
    }
    arg2->_14 &= ~0x800;
    return done - 1;
}

// TODO Name: reads messages and animations of the end of a turn
void fn_80173ACC(Unk80035CB0Sub *arg0, Unk80170EE8 *arg1) {
    BOOL done = FALSE;
    u8 *command = arg1->_00 + arg1->_0C;
    while (!done) {
        Unk8000EC58 entry;
        memset(&entry, 0, sizeof(entry));
        entry._02 = 2;
        entry._00 = arg1->_1C;
        entry._04 = 0;
        if (*command == 4 || *command != 10) {
            break;
        }
        s32 message = ((Unk80170D68 *)command)->_4;
        command = fn_80170D68(command, &entry, arg1, FALSE, FALSE);
        if (*command == 14) {
            u8 kind = ((Unk80170C38 *)command)->_2;
            switch (kind) {
                case 7:
                    entry._04 = 7;
                    command += 8;
                    arg1->_0C += 8;
                    arg0->_24 = fn_80170AC0(arg1, &entry, arg0->_24);
                    if (*command == 10 && ((Unk80170D68 *)command)->_4 == 172) {
                        entry._00 = arg1->_1C;
                        entry._04 = 0;
                        command = fn_80170D68(command, &entry, arg1, FALSE, FALSE);
                        arg0->_24 = fn_80170AC0(arg1, &entry, arg0->_24);
                        done = TRUE;
                    }
                    break;
                case 6:
                    entry._04 = 6;
                    command += 8;
                    arg1->_0C += 8;
                    arg0->_24 = fn_80170AC0(arg1, &entry, arg0->_24);
                    if (*command == 10 && ((Unk80170D68 *)command)->_4 == 797) {
                        command = fn_80170D68(command, &entry, arg1, FALSE, FALSE);
                        command = fn_80170D14(command, &entry, arg1);
                        entry._04 = 136;
                        entry._02 = 3;
                        arg0->_24 = fn_80170AC0(arg1, &entry, arg0->_24);
                        fn_80174640(arg0, arg1, 0, NULL);
                        command = arg1->_00 + arg1->_0C;
                        if (*command == 15) {
                            command = fn_80170DB8(command, &entry, arg1);
                            arg0->_24 = fn_80170AC0(arg1, &entry, arg0->_24);
                        }
                        done = TRUE;
                    }
                    break;
                case 12:
                    arg0->_24 = fn_80170AC0(arg1, &entry, arg0->_24);
                    done = TRUE;
                    break;
                default:
                    entry._04 = kind;
                    command += 8;
                    arg1->_0C += 8;
                    arg0->_24 = fn_80170AC0(arg1, &entry, arg0->_24);
                    break;
            }
        } else {
            if (fn_80170B98(message, 302) || fn_80170B98(message, 305)) {
                entry._04 = 138;
            } else if (fn_80170B98(message, 114)) {
                entry._04 = 139;
            }
            arg0->_24 = fn_80170AC0(arg1, &entry, arg0->_24);
        }
        if (message == 832 || message == 360 || message == 181 || message == 609 || message == 613 || message == 616 ||
            message == 1001 || message == 1057 || message == 130 || message == 172 || message == 111) {
            done = TRUE;
        }
    }
}

// TODO Name: reads the messages before a move
void fn_80173E24(Unk80035CB0Sub *arg0, Unk80170EE8 *arg1) {
    u8 *command;
    s32 message;
    s32 kind;
    do {
        Unk8000EC58 entry;
        memset(&entry, 0, sizeof(entry));
        entry._02 = 2;
        command = arg1->_00 + arg1->_0C;
        message = ((Unk80170D68 *)command)->_4;
        command = fn_80170D68(command, &entry, arg1, FALSE, FALSE);
        entry._00 = arg1->_1C;
        if (fn_80170B98(message, 302)) {
            kind = 1;
        } else if (fn_80170B98(message, 114)) {
            kind = 2;
        } else if (fn_80170B98(message, 117)) {
            kind = 3;
        } else if (fn_80170B98(message, 165)) {
            kind = 4;
        } else if (fn_80170B98(message, 150)) {
            kind = 5;
        } else if (fn_80170B98(message, 153)) {
            kind = 6;
        } else if (fn_80170B98(message, 332)) {
            kind = 7;
        } else if (fn_80170B98(message, 335)) {
            kind = 8;
        } else if (fn_80170B98(message, 305)) {
            kind = 9;
        }
        switch (kind) {
            case 1:
            case 9: entry._04 = 138; break;
            case 2:
            case 3: entry._04 = 139; break;
            case 4:
                entry._04 = 7;
                command += 8;
                arg1->_0C += 8;
                break;
            case 5:
                entry._04 = 6;
                command += 8;
                arg1->_0C += 8;
                break;
            case 6:
            case 7:
            case 8:
                if (kind == 6) {
                    entry._04 = 0;
                } else {
                    entry._04 = 148;
                }
                if (kind == 7) {
                    arg0->_04 = 1;
                }
                if (kind == 8) {
                    if (*command == 10) {
                        arg0->_18 = ((Unk80170D68 *)command)->_2;
                        arg0->_1C = message;
                        command += 8;
                        arg1->_0C += 8;
                        arg0->_04 = 3;
                        entry._04 = 0;
                        arg0->_02 = 0x1002;
                        arg1->_14 |= 0x200;
                    } else {
                        arg0->_04 = 2;
                    }
                }
                break;
        }
        if (arg0->_26 == 0xFF) {
            arg0->_26 = fn_801709B4(arg1, &entry, FALSE);
        } else {
            fn_801709B4(arg1, &entry, TRUE);
        }
    } while (*command == 10);
}

// TODO Name: reads messages and animations into the list that starts at the entry arg2. Returns the start of the list.
u8 fn_801740E0(Unk80035CB0Sub *arg0, Unk80170EE8 *arg1, u8 arg2) {
    Unk8000EC58 entry;
    BOOL hasAnimation = FALSE;
    s32 state = 0;
    memset(&entry, 0, sizeof(entry));
    entry._02 = 2;
    u8 *command = arg1->_00 + arg1->_0C;
    if (*command == 10) {
        s32 message = ((Unk80170D68 *)command)->_4;
        if (fn_80170B98(message, 1006) || fn_80170B98(message, 1005)) {
            BOOL done = FALSE;
            entry._04 = 153;
            while (!done) {
                switch (*command) {
                    case 10:
                        if (entry._06 == 0) {
                            entry._06 = ((Unk80170D68 *)command)->_2;
                            entry._0c[0] = ((Unk80170D68 *)command)->_4;
                        } else if (entry._08 == 0) {
                            entry._08 = ((Unk80170D68 *)command)->_2;
                            entry._0c[1] = ((Unk80170D68 *)command)->_4;
                            entry._00 = arg1->_22;
                            done = TRUE;
                        }
                        command += 8;
                        arg1->_0C += 8;
                        break;
                    case 14:
                        command += 8;
                        arg1->_0C += 8;
                        break;
                    case 18: command = fn_80170CC4(command, &entry, arg1); break;
                }
            }
            arg2 = fn_80170AC0(arg1, &entry, arg2);
            memset(&entry, 0, sizeof(entry));
            entry._02 = 2;
        }
    }
    while (state == 0) {
        if (arg1->_08 == arg1->_0C) {
            break;
        }
        switch (*command) {
            case 10:
                if (hasAnimation == TRUE) {
                    command = fn_80170D68(command, &entry, arg1, FALSE, FALSE);
                    hasAnimation = FALSE;
                } else {
                    if (fn_80170B98(((Unk80170D68 *)command)->_4, 1238)) {
                        entry._04 = 152;
                    } else {
                        entry._04 = 0;
                    }
                    command = fn_80170D68(command, &entry, arg1, FALSE, TRUE);
                }
                state = 1;
                break;
            case 14: {
                u8 kind = ((Unk80170C38 *)command)->_2;
                hasAnimation = TRUE;
                if (kind >= 18 && kind <= 22) {
                    entry._04 = kind;
                    entry._00 = 0xFF;
                    command += 8;
                    arg1->_0C += 8;
                } else if (kind == 29) {
                    arg2 = fn_80174688(arg0, arg1, arg2, NULL);
                    command = arg1->_00 + arg1->_0C;
                    hasAnimation = FALSE;
                } else if (kind == 10) {
                    arg2 = fn_801747A8(arg0, arg1, arg2, NULL);
                    command = arg1->_00 + arg1->_0C;
                    hasAnimation = FALSE;
                } else if (kind == 12 || kind == 13) {
                    entry._04 = fn_80170C38(command);
                    entry._00 = command[1];
                    command += 8;
                    arg1->_0C += 8;
                } else if (kind == 15 || kind == 16) {
                    command += 8;
                    arg1->_0C += 8;
                    hasAnimation = FALSE;
                } else if (kind == 5 || kind == 6) {
                    memset(&entry, 0, sizeof(entry));
                    entry._04 = kind;
                    entry._00 = command[1];
                    entry._02 = 2;
                    command += 8;
                    arg1->_0C += 8;
                } else {
                    command += 8;
                    arg1->_0C += 8;
                    hasAnimation = FALSE;
                }
                break;
            }
            case 22:
                entry._04 = 142;
                hasAnimation = TRUE;
                entry._00 = command[1];
                entry._02 = 2;
                entry._03 = command[2];
                command += 4;
                arg1->_0C += 4;
                break;
            case 1: state = 2; break;
            case 4:
                if (arg1->_14 & 0x2) {
                    state = 2;
                }
                break;
            case 6:
                if (arg1->_14 & 0x4) {
                    state = 2;
                }
                break;
            case 23: state = 2; break;
            default: state = 2; break;
        }
        if (state == 1) {
            arg2 = fn_80170AC0(arg1, &entry, arg2);
            memset(&entry, 0, sizeof(entry));
            entry._02 = 2;
            state = 0;
        }
    }
    return arg2;
}

// TODO Name: reads the animations 264 and their messages
void fn_80174530(Unk80035CB0Sub *arg0, Unk80170EE8 *arg1) {
    Unk8000EC58 entry;
    s32 state = 0;
    memset(&entry, 0, sizeof(entry));
    entry._02 = 2;
    u8 *command = arg1->_00 + arg1->_0C;
    while (state == 0) {
        switch (*command) {
            case 16:
                if (((Unk80170C38 *)command)->_4 == 264) {
                    entry._04 = 143;
                    entry._00 = command[1];
                    entry._02 = 2;
                    arg1->_0C += 8;
                    command = fn_80170D68(command + 8, &entry, arg1, FALSE, FALSE);
                    if (arg0->_26 == 0xFF) {
                        arg0->_26 = fn_801709B4(arg1, &entry, FALSE);
                    } else {
                        fn_801709B4(arg1, &entry, TRUE);
                    }
                }
                break;
            case 3:  state = 2; break;
            default: state = 2; break;
        }
    }
}

// TODO Name: reads a status change if it is the next command
u8 fn_80174640(Unk80035CB0Sub *arg0, Unk80170EE8 *arg1, u8 arg2, s32 *count) {
    const u8 *command = arg1->_00 + arg1->_0C;
    if (*command == 14 && command[2] == 10) {
        arg2 = fn_801747A8(arg0, arg1, arg2, count);
    }
    return arg2;
}

// TODO Name: reads an animation 29 and its message. Adds to the number of entries at arg3.
u8 fn_80174688(Unk80035CB0Sub *arg0, Unk80170EE8 *arg1, u8 arg2, s32 *count) {
    Unk8000EC58 entry;
    u8 *command = arg1->_00 + arg1->_0C;
    memset(&entry, 0, sizeof(entry));
    entry._02 = 2;
    switch (((Unk80170C38 *)command)->_4) {
        case 5:  entry._04 = 138; break;
        case 8:  entry._04 = 139; break;
        default: entry._04 = 137; break;
    }
    entry._00 = command[1];
    arg1->_0C += 8;
    fn_80170D68(command + 8, &entry, arg1, FALSE, FALSE);
    if (arg2 == 0xFF) {
        arg2 = fn_801709B4(arg1, &entry, FALSE);
    } else {
        fn_801709B4(arg1, &entry, TRUE);
    }
    if (count != NULL) {
        *count += *count + 1;
    }
    return arg2;
}

#define ADD_ENTRY()                                                                                                    \
    if (arg2 == 0xFF) {                                                                                                \
        arg2 = fn_801709B4(arg1, &entry, FALSE);                                                                       \
    } else {                                                                                                           \
        fn_801709B4(arg1, &entry, TRUE);                                                                               \
    }                                                                                                                  \
    if (count != NULL) {                                                                                               \
        *count += *count + 1;                                                                                          \
    }                                                                                                                  \
    memset(&entry, 0, sizeof(entry))

// TODO Name: reads a status change and the commands that belong to it. Adds to the number of entries at arg3.
u8 fn_801747A8(Unk80035CB0Sub *arg0, Unk80170EE8 *arg1, u8 arg2, s32 *count) {
    Unk8000EC58 entry;
    u16 status;
    u8 *command = arg1->_00 + arg1->_0C;
    memset(&entry, 0, sizeof(entry));
    entry._02 = 2;
    entry._04 = 10;
    entry._00 = command[1];
    status = ((Unk80170C38 *)command)->_4;
    arg1->_0C += 8;
    switch (status) {
        case 1:
        case 12:
        case 42:
            command = fn_80170CC4(command + 8, &entry, arg1);
            entry._04 = 14;
            fn_80170D68(command, &entry, arg1, FALSE, FALSE);
            break;
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
        case 33:
        case 34:  fn_80170D68(command + 8, &entry, arg1, FALSE, FALSE); break;
        case 40:
        case 43:
        case 48:
        case 53:
        case 64:
        case 102: fn_80170D68(command + 8, &entry, arg1, FALSE, FALSE); break;
        case 4:
        case 6:
        case 7:
        case 9:
        case 10:
        case 11:
            entry._04 = 14;
            fn_80170D68(command + 8, &entry, arg1, FALSE, FALSE);
            break;
        case 5:
        case 8: {
            entry._04 = 14;
            u8 battler = entry._00;
            ADD_ENTRY();
            if (status == 5) {
                entry._04 = 138;
            } else {
                entry._04 = 139;
            }
            entry._00 = battler;
            entry._02 = 2;
            fn_80170D68(command + 8, &entry, arg1, FALSE, FALSE);
            break;
        }
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
            entry._04 = 14;
            command = fn_80170CC4(command + 8, &entry, arg1);
            command = fn_80170D68(command, &entry, arg1, FALSE, FALSE);
            if (*command == 10 && fn_80170B98(((Unk80170D68 *)command)->_4, 594)) {
                command = fn_80170D68(command, &entry, arg1, TRUE, FALSE);
                if (fn_80170B98(((Unk80170D68 *)command)->_4, 796)) {
                    u8 battler = entry._00;
                    ADD_ENTRY();
                    entry._00 = battler;
                    entry._04 = 0;
                    fn_80170D68(command, &entry, arg1, FALSE, FALSE);
                }
            }
            break;
        case 35:
        case 36:
        case 37:
        case 38:
        case 39:
        case 41:
            ADD_ENTRY();
            entry._04 = fn_80170C38(command + 8);
            entry._00 = command[9];
            entry._02 = 2;
            arg1->_0C += 8;
            fn_80170D68(command + 16, &entry, arg1, FALSE, FALSE);
            break;
        case 68:
        case 87:
            command = fn_80170CC4(command + 8, &entry, arg1);
            entry._04 = 14;
            fn_80170D68(command, &entry, arg1, FALSE, FALSE);
            break;
        case 99:
        case 100:
            ADD_ENTRY();
            entry._04 = command[10];
            entry._00 = command[9];
            entry._02 = 2;
            arg1->_0C += 8;
            fn_80170D68(command + 16, &entry, arg1, FALSE, FALSE);
            break;
        case 107: {
            u8 battler = entry._00;
            ADD_ENTRY();
            entry._04 = 7;
            entry._00 = battler;
            entry._02 = 2;
            fn_80170D68(command + 8, &entry, arg1, FALSE, FALSE);
            break;
        }
        case 45:
        case 46:
        case 115:
            entry._04 = 101;
            command = fn_80170D14(command + 8, &entry, arg1);
            if (*command == 10) {
                fn_80170D68(command, &entry, arg1, FALSE, FALSE);
            }
            break;
        case 108:
            if (command[8] == 17) {
                entry._04 = 2;
                command = fn_80170D14(command + 8, &entry, arg1);
                if (*command == 10) {
                    fn_80170D68(command, &entry, arg1, FALSE, FALSE);
                }
            } else if (command[8] == 18) {
                command = fn_80170CC4(command + 8, &entry, arg1);
                entry._04 = 14;
                fn_80170D68(command, &entry, arg1, FALSE, FALSE);
            }
            break;
        case 97:
            entry._04 = 101;
            fn_80170D14(command + 8, &entry, arg1);
            break;
    }
    if (arg2 == 0xFF) {
        arg2 = fn_801709B4(arg1, &entry, FALSE);
    } else {
        fn_801709B4(arg1, &entry, TRUE);
    }
    if (count != NULL) {
        *count += 1;
    }
    return arg2;
}

// TODO Name: returns the index of the range of lbl_8041F9B0 that has the message, or 0
s32 fn_80174D88(s32 message) {
    for (int i = 0;; i++) {
        int first = lbl_8041F9B0[i * 2];
        if (first < 0) {
            break;
        }
        if (message >= first && message < first + lbl_8041F9B0[i * 2 + 1]) {
            return i;
        }
    }
    return 0;
}

// TODO Name: returns the value of lbl_8041FCA0 for the key, or 0
u32 fn_80174DDC(u32 key) {
    for (int i = 0;; i++) {
        if (lbl_8041FCA0[i * 2] == 0 || key < lbl_8041FCA0[i * 2]) {
            return 0;
        }
        if (key == lbl_8041FCA0[i * 2]) {
            return lbl_8041FCA0[i * 2 + 1];
        }
    }
}

// TODO Name: returns the value of lbl_8041FD20 for the key
u16 fn_80174E30(u32 key) {
    for (int i = 0;; i++) {
        if (key == lbl_8041FD20[i * 2]) {
            return lbl_8041FD20[i * 2 + 1];
        }
    }
}

// TODO Name
u32 fn_80174E74(const u8 *command) {
    u32 result = 0;
    switch (*command) {
        case 18: result = fn_80174D88(((Unk80170D68 *)fn_80170998(command))->_4); break;
        case 10: result = fn_80174D88(((Unk80170D68 *)command)->_4); break;
        case 14: result = fn_80174DDC(command[2]); break;
    }
    return result;
}

// TODO Name: reads messages and changes of HP. Returns how many entries it added.
s32 fn_80174EF0(Unk80035CB0Sub *arg0, Unk80170EE8 *arg1, s32 arg2) {
    Unk8000EC58 entry;
    BOOL done = FALSE;
    s32 pending = 0;
    BOOL add = FALSE;
    s32 count = 0;
    u8 *command = arg1->_00 + arg1->_0C;
    memset(&entry, 0, sizeof(entry));
    entry._02 = 2;
    while (!done) {
        if (arg1->_08 == arg1->_0C) {
            break;
        }
        switch (*command) {
            case 2:
            case 23:
            case 24: done = TRUE; break;
            case 10:
                if (pending == 0) {
                    if (fn_80174D88(((Unk80170D68 *)command)->_4) != 0) {
                        done = TRUE;
                    } else {
                        u8 next = *fn_80170998(command);
                        if (next == 17 || next == 18) {
                            pending = 1;
                            command = fn_80170D68(command, &entry, arg1, FALSE, FALSE);
                        } else {
                            done = TRUE;
                        }
                    }
                } else if (pending == 2) {
                    command = fn_80170D68(command, &entry, arg1, FALSE, FALSE);
                    add = TRUE;
                } else {
                    command += 8;
                    arg1->_0C += 8;
                }
                break;
            case 17:
                if (pending == 0) {
                    entry._04 = 136;
                    pending = 2;
                    command = fn_80170D14(command, &entry, arg1);
                } else if (pending == 1) {
                    switch (arg2) {
                        case 11: entry._04 = 150; break;
                        case 15: entry._04 = 151; break;
                        default: entry._04 = 136; break;
                    }
                    command = fn_80170D14(command, &entry, arg1);
                    add = TRUE;
                } else {
                    command += 8;
                    arg1->_0C += 8;
                }
                break;
            case 18:
                if (pending == 0) {
                    entry._04 = 14;
                    pending = 2;
                    command = fn_80170CC4(command, &entry, arg1);
                } else if (pending == 1) {
                    entry._04 = 14;
                    command = fn_80170CC4(command, &entry, arg1);
                    add = TRUE;
                } else {
                    command += 8;
                    arg1->_0C += 8;
                }
                break;
            case 15:
                command = fn_80170DB8(command, &entry, arg1);
                add = TRUE;
                break;
            case 14: done = TRUE; break;
        }
        if (add) {
            fn_801709B4(arg1, &entry, TRUE);
            memset(&entry, 0, sizeof(entry));
            add = FALSE;
            pending = 0;
            count++;
        }
    }
    return count;
}

// TODO Name: reads the end of a turn. Returns the number of entries that it added.
s32 fn_80175194(Unk80035CB0Sub *arg0, Unk80170EE8 *arg1) {
    Unk8000EC58 entry;
    s32 count = 0;
    u32 kind;
    u32 pending = 0;
    u32 fifteen = 0;
    BOOL added = FALSE;
    u8 *command = arg1->_00 + arg1->_0C;
    while (TRUE) {
        if (arg1->_08 == arg1->_0C) {
            arg1->_14 |= 0x10000;
            return count;
        }
        if (*command == 24) {
            if (count != 0) {
                arg1->_14 |= 0x10000;
                return count;
            }
            arg1->_22 = command[1];
            arg1->_10 |= 0x80;
            arg1->_0C += 4;
            s32 previous = arg1->_1E;
            arg0->_24 = fn_80175D54(arg0, arg1, arg0->_24);
            command = arg1->_00 + arg1->_0C;
            count += arg1->_1E - previous;
            if (arg1->_08 == arg1->_0C) {
                arg1->_14 |= 0x10000;
                return count;
            }
            if (*command == 24) {
                arg1->_14 |= 0x10000;
                return count;
            }
        }
        if (*command == 2 || *command == 23) {
            return count;
        }
        kind = fn_80174E74(command);
        memset(&entry, 0, sizeof(entry));
        entry._02 = 2;
        switch (kind) {
            case 0:
                if (((Unk80170D68 *)command)->_4 == 305) {
                    entry._04 = 138;
                } else {
                    entry._04 = 0;
                }
                command = fn_80170D68(command, &entry, arg1, FALSE, TRUE);
                break;
            case 1:
            case 2:
            case 3: {
                u32 messageCount;
                const u16 *index = fn_8016F628(((Unk80170D68 *)command)->_2 - 2);
                BattleMessage *messages = fn_8016F40C(&messageCount);
                switch (messages[*index].params[0]) {
                    case 115: entry._04 = 110; break;
                    case 113: entry._04 = 111; break;
                    case 54:  entry._04 = 112; break;
                    default:  entry._04 = 110; break;
                }
                command = fn_80170D68(command, &entry, arg1, FALSE, TRUE);
                break;
            }
            case 4:
            case 5:
            case 6:
                entry._04 = fn_80174E30(kind);
                command = fn_80170D68(command, &entry, arg1, FALSE, TRUE);
                break;
            case 7: {
                BOOL done = FALSE;
                while (!done) {
                    switch (*command) {
                        case 10:
                            if (entry._06 == 0) {
                                entry._06 = ((Unk80170D68 *)command)->_2;
                                entry._0c[0] = ((Unk80170D68 *)command)->_4;
                                entry._00 = command[1];
                            } else if (entry._08 == 0) {
                                entry._08 = ((Unk80170D68 *)command)->_2;
                                entry._0c[1] = ((Unk80170D68 *)command)->_4;
                                done = TRUE;
                            }
                            command += 8;
                            arg1->_0C += 8;
                            break;
                        case 14:
                            entry._04 = 14;
                            command += 8;
                            arg1->_0C += 8;
                            break;
                        case 18: command = fn_80170CC4(command, &entry, arg1); break;
                    }
                }
                break;
            }
            case 8:
            case 10:
            case 12:
            case 14:
            case 17:
            case 18:
                entry._04 = fn_80174E30(kind);
                command = fn_80170D68(command, &entry, arg1, FALSE, FALSE);
                entry._00 = 0xFF;
                break;
            case 9:
                command = fn_80170D68(command, &entry, arg1, FALSE, FALSE);
                entry._04 = 19;
                entry._00 = 0xFF;
                command += 8;
                arg1->_0C += 8;
                break;
            case 11:
                command = fn_80170D68(command, &entry, arg1, FALSE, FALSE);
                entry._04 = 21;
                entry._00 = 0xFF;
                command += 8;
                arg1->_0C += 8;
                pending = kind;
                break;
            case 13:
                command = fn_80170D68(command, &entry, arg1, FALSE, FALSE);
                entry._04 = 22;
                entry._00 = 0xFF;
                command += 8;
                arg1->_0C += 8;
                pending = kind;
                break;
            case 15:
                command = fn_80170D68(command, &entry, arg1, FALSE, FALSE);
                entry._04 = 20;
                entry._00 = 0xFF;
                command += 8;
                arg1->_0C += 8;
                pending = kind;
                break;
            case 19:
                entry._04 = 40;
                arg1->_0C += 8;
                command = fn_80170D68(command + 8, &entry, arg1, FALSE, FALSE);
                command = fn_80170CC4(command, &entry, arg1);
                break;
            case 20:
                command = fn_80170D68(command, &entry, arg1, FALSE, FALSE);
                entry._04 = 123;
                arg1->_0C += 8;
                command = fn_80170CC4(command + 8, &entry, arg1);
                break;
            case 21:
                command = fn_80170CC4(command, &entry, arg1);
                entry._04 = 14;
                command = fn_80170D68(command, &entry, arg1, FALSE, FALSE);
                break;
            case 22:
                arg0->_24 = fn_801747A8(arg0, arg1, arg0->_24, &count);
                added = TRUE;
                command = arg1->_00 + arg1->_0C;
                if (*command == 15) {
                    fifteen = kind;
                }
                break;
            case 23: {
                entry._04 = 32;
                entry._00 = command[1];
                u8 battler = command[3];
                arg1->_0C += 8;
                command = fn_80170D14(command + 8, &entry, arg1);
                arg0->_24 = fn_80170AC0(arg1, &entry, arg0->_24);
                count++;
                memset(&entry, 0, sizeof(entry));
                switch (*command) {
                    case 18:
                        entry._04 = 14;
                        command = fn_80170CC4(command, &entry, arg1);
                        command = fn_80170D68(command, &entry, arg1, FALSE, FALSE);
                        break;
                    case 17:
                        command = fn_80170D14(command, &entry, arg1);
                        command = fn_80170D68(command, &entry, arg1, FALSE, FALSE);
                        break;
                    case 10:
                        entry._04 = 0;
                        entry._00 = battler;
                        command = fn_80170D68(command, &entry, arg1, FALSE, FALSE);
                        break;
                }
                if (*command == 15) {
                    fifteen = kind;
                }
                break;
            }
            case 24:
            case 25:
                command = fn_80170D68(command, &entry, arg1, FALSE, FALSE);
                entry._04 = command[2];
                arg1->_0C += 8;
                command = fn_80170D14(command + 8, &entry, arg1);
                if (*command == 15) {
                    fifteen = kind;
                }
                break;
            case 26:
            case 27:
            case 30:
                entry._04 = command[2];
                arg1->_0C += 8;
                command = fn_80170D68(command + 8, &entry, arg1, FALSE, FALSE);
                command = fn_80170D14(command, &entry, arg1);
                if (*command == 15) {
                    fifteen = kind;
                }
                break;
            case 28:
                command = fn_80170D68(command, &entry, arg1, FALSE, FALSE);
                command = fn_80170D14(command, &entry, arg1);
                entry._04 = 136;
                if (*command == 15) {
                    fifteen = kind;
                }
                break;
            case 29:
                command = fn_80170D68(command, &entry, arg1, FALSE, TRUE);
                entry._04 = 124;
                break;
            case 31:
            case 32:
                command = fn_80170D68(command, &entry, arg1, FALSE, TRUE);
                entry._04 = fn_80174E30(kind);
                break;
            case 33:
                entry._04 = 6;
                entry._00 = command[1];
                arg1->_0C += 8;
                command = fn_80170D68(command + 8, &entry, arg1, FALSE, FALSE);
                break;
            case 34:
            case 35:
            case 36:
            case 37:
            case 38:
            case 39:
                entry._04 = fn_80174E30(kind);
                command = fn_80170D68(command, &entry, arg1, FALSE, TRUE);
                break;
            case 40:
                entry._04 = 1;
                entry._00 = command[1];
                arg1->_0C += 8;
                command = fn_80170D68(command + 8, &entry, arg1, FALSE, FALSE);
                break;
            case 41:
                command = fn_80170D68(command, &entry, arg1, FALSE, FALSE);
                if (*command == 11) {
                    entry._00 = command[1];
                    entry._04 = 0;
                    arg1->_0C += 4;
                    command = fn_80170D68(command + 4, &entry, arg1, TRUE, FALSE);
                } else {
                    entry._00 = command[2];
                    if (((Unk80170C38 *)command)->_4 == 248) {
                        entry._04 = 133;
                    } else {
                        entry._04 = 140;
                    }
                    command += 8;
                    arg1->_0C += 8;
                    switch (*command) {
                        case 17:
                            command = fn_80170D14(command, &entry, arg1);
                            if (*command == 15) {
                                fifteen = kind;
                            }
                            break;
                        case 10:
                            command = fn_80170D68(command, &entry, arg1, TRUE, FALSE);
                            if (*command == 14 && command[2] == 26) {
                                arg0->_24 = fn_80170AC0(arg1, &entry, arg0->_24);
                                count++;
                                memset(&entry, 0, sizeof(entry));
                                entry._04 = 26;
                                entry._00 = command[1];
                                entry._02 = 2;
                                arg1->_0C += 16;
                                command = fn_80170D68(command + 16, &entry, arg1, FALSE, FALSE);
                            }
                            break;
                    }
                }
                break;
            case 42:
                command = fn_80170D68(command, &entry, arg1, FALSE, TRUE);
                if (*command == 17) {
                    entry._04 = 135;
                    command = fn_80170D14(command, &entry, arg1);
                    if (*command == 15) {
                        fifteen = kind;
                    }
                } else {
                    entry._04 = 134;
                }
                break;
            case 16:
                command = fn_80170D68(command, &entry, arg1, FALSE, FALSE);
                entry._04 = 18;
                entry._00 = 0xFF;
                command += 8;
                arg1->_0C += 8;
                break;
            case 43:
                entry._04 = 137;
                command = fn_80170D68(command, &entry, arg1, FALSE, TRUE);
                break;
            case 44:
                entry._04 = 104;
                entry._00 = command[1];
                arg1->_0C += 8;
                command = fn_80170D68(command + 8, &entry, arg1, FALSE, FALSE);
                break;
        }
        if (added) {
            added = FALSE;
        } else {
            arg0->_24 = fn_80170AC0(arg1, &entry, arg0->_24);
            count++;
        }
        if (pending != 0) {
            count += fn_80174EF0(arg0, arg1, pending);
            pending = 0;
            command = arg1->_00 + arg1->_0C;
        }
        while (fifteen != 0) {
            command = fn_80170DB8(command, &entry, arg1);
            fn_801709B4(arg1, &entry, TRUE);
            count++;
            memset(&entry, 0, sizeof(entry));
            if (arg1->_08 == arg1->_0C) {
                fifteen = 0;
                break;
            }
            if (*command != 15) {
                fifteen = 0;
                break;
            }
        }
    }
}

// TODO Name: reads the commands after a Pokemon was sent out. Returns the start of the list of entries.
u8 fn_80175D54(Unk80035CB0Sub *arg0, Unk80170EE8 *arg1, u8 arg2) {
    Unk8000EC58 entry;
    BOOL done = FALSE;
    BOOL add = FALSE;
    s32 message;
    memset(&entry, 0, sizeof(entry));
    if (arg1->_0C == arg1->_08) {
        return arg2;
    }
    u8 *command = arg1->_00 + arg1->_0C;
    while (!done) {
        switch (*command) {
            case 10:
                message = ((Unk80170D68 *)command)->_4;
                if (fn_80170B98(message, 1065)) {
                    entry._02 = 2;
                    entry._04 = 146;
                    entry._00 = arg1->_22;
                    command = fn_80170D68(command, &entry, arg1, FALSE, FALSE);
                    add = TRUE;
                } else if (fn_80170B98(message, 603) || fn_80170B98(message, 650)) {
                    entry._02 = 2;
                    entry._04 = 0;
                    command = fn_80170D68(command, &entry, arg1, FALSE, TRUE);
                    add = TRUE;
                } else {
                    done = TRUE;
                }
                break;
            case 17:
                command = fn_80170D14(command, &entry, arg1);
                message = ((Unk80170D68 *)command)->_4;
                if (fn_80170B98(message, 429)) {
                    entry._04 = 144;
                } else if (fn_80170B98(message, 1079)) {
                    entry._04 = 147;
                }
                command = fn_80170D68(command, &entry, arg1, FALSE, FALSE);
                add = TRUE;
                if (*command == 15) {
                    arg2 = fn_80170AC0(arg1, &entry, arg2);
                    memset(&entry, 0, sizeof(entry));
                    command = fn_80170DB8(command, &entry, arg1);
                }
                break;
            case 14:
                if (command[2] == 2) {
                    entry._04 = 145;
                    entry._00 = command[1];
                    entry._02 = 2;
                    arg1->_0C += 8;
                    command = fn_80170D68(command + 8, &entry, arg1, FALSE, FALSE);
                    add = TRUE;
                } else {
                    done = TRUE;
                }
                break;
            case 15:
                memset(&entry, 0, sizeof(entry));
                command = fn_80170DB8(command, &entry, arg1);
                arg2 = fn_80170AC0(arg1, &entry, arg2);
                break;
            default: done = TRUE; break;
        }
        if (add) {
            arg2 = fn_80170AC0(arg1, &entry, arg2);
            memset(&entry, 0, sizeof(entry));
            add = FALSE;
        }
        if (arg1->_08 == arg1->_0C) {
            done = TRUE;
        }
    }
    return arg2;
}

// TODO Name: reads a use of Pursuit against a Pokemon that is switched out
BOOL fn_80176050(Unk80035CB0Sub *arg0, Unk80170EE8 *arg1) {
    u8 *command = arg1->_00 + arg1->_0C;
    arg0->_02 = MOVE_PURSUIT;
    arg0->_04 |= 0x1;
    arg1->_18 = MOVE_PURSUIT;
    arg1->_14 |= 0x4;
    arg1->_1C = command[1];
    arg0->_05 = command[1];

    s32 faint = fn_80170B48(command + 8, arg1, 7);
    s32 turnEnd = fn_80170B48(command + 8, arg1, 4);
    s32 sendOut = fn_80170B48(command + 8, arg1, 24);
    s32 last = 0;
    if (turnEnd != 0) {
        if (faint != 0 && faint > turnEnd) {
            faint = 0;
        }
        if (sendOut != 0 && sendOut > turnEnd) {
            sendOut = 0;
        }
        if (faint != 0) {
            last = 7;
        } else if (sendOut != 0) {
            last = 24;
        }
    } else {
        if (sendOut != 0) {
            last = 24;
        }
        if (faint != 0) {
            last = 7;
        }
    }
    u8 *end; // The command that ends the move for fn_80171A98
    if (last != 0) {
        end = fn_80170B0C(command + 8, arg1, last, FALSE);
        *end = 6;
    } else {
        end = arg1->_00 + arg1->_08;
        *end = 6;
    }
    fn_80171A98(arg0, arg1);
    if (!(arg1->_14 & 0x400) && (arg1->_14 & 0x200)) {
        arg0->_02 = 0x1002;
        arg0->_06 = 2;
    }
    if (end != NULL) {
        *end = last;
    }
    arg1->_10 |= 0x2;
    if (last == 7) {
        return TRUE;
    }
    arg0->_04 |= 0x4;
    return FALSE;
}

// TODO Name: reads the hits of Beat Up
void fn_8017620C(Unk80035CB0Sub *arg0, Unk80170EE8 *arg1) {
    Unk8002267C *target = &arg0->_2c[0];
    u8 *command = arg1->_00 + arg1->_0C;
    while (TRUE) {
        Unk8000EC58 entry;
        memset(&entry, 0, sizeof(entry));
        command = fn_80170D68(command, &entry, arg1, FALSE, FALSE);
        u16 battler = ((Unk80170D68 *)command)->_2;
        arg1->_0C += 8;
        switch (command[8]) {
            case 17:
                command = fn_80170D14(command + 8, &entry, arg1);
                entry._04 = 136;
                if (*command == 10 && ((Unk80170D68 *)command)->_4 == 774) {
                    entry._03 = 2;
                    arg1->_0C += 8;
                }
                target->_0B = fn_80170AC0(arg1, &entry, target->_0B);
                break;
            case 10: {
                BOOL critical = FALSE;
                entry._04 = 136;
                entry._00 = battler;
                if (command[16] == 10 && ((Unk80170D68 *)(command + 16))->_4 == 774) {
                    entry._03 = 2;
                    critical = TRUE;
                }
                target->_0B = fn_80170AC0(arg1, &entry, target->_0B);
                memset(&entry, 0, sizeof(entry));
                entry._02 = 2;
                entry._04 = 0;
                entry._00 = battler;
                fn_80170D68(command + 8, &entry, arg1, FALSE, FALSE);
                target->_0B = fn_80170AC0(arg1, &entry, target->_0B);
                if (critical) {
                    arg1->_0C += 8;
                }
                break;
            }
        }
        target->_08++;
        arg1->_14 |= 0x800;
        if (fn_801727B0(target, arg0, arg1)) {
            break;
        }
        command = arg1->_00 + arg1->_0C;
    }
}

// Whether it is the id of an archive
static inline bool isFsysId(const u32 &fsysId) {
    return fsysId != 0;
}

Unk801763E4::Unk801763E4() {
    _00 = false;
    _04 = 0;
    memset(_0C, 0, sizeof(_0C));
}

Unk801763E4::~Unk801763E4() {
    Unk8063EAF0 *effects = fn_8004D80C();
    if (effects != NULL) {
        effects->fn_8004D96C();
    }
    if (_00 && isFsysId(_04)) {
        GSfsys::fn_80249890(_04);
        GScache::freeFsysCacheEntries(_04);
    }
    _08 = 0;
}

// TODO Name: loads the archive
BOOL Unk801763E4::fn_801764BC(u32 fsysId) {
    GSfsys::loadFsys(fsysId);
    _04 = fsysId;
    _00 = true;
    return TRUE;
}

// TODO Name: loads the archive of the move of the battle, if it has one
BOOL Unk801763E4::fn_80176508() {
    Unk80035CB0 *battle = fn_80035D9C();
    if (battle == NULL) {
        return FALSE;
    }
    s32 move = fn_80035EA8(battle);
    if (fn_80035EF0(battle) == 0) {
        u32 fsysId = 0;
        if (move == 0x1000) {
            fsysId = 7701;
        } else if (move == 0x1001) {
            fsysId = 7700;
        } else if (move > 0 && move <= MOVE_SHADOW_FORCE) {
            fsysId = move + 7200;
        }
        if (fsysId != 0) {
            GSfsys::loadFsys(fsysId);
            _04 = fsysId;
            _00 = true;
            return TRUE;
        }
    }
    return FALSE;
}

// Waits until the script function has ended
static inline void waitForScript(Unk80024914 *scripts, int index, const s32 &thread) {
    GSscript::Tiga *tiga = fn_800250E8(scripts, index);
    do {
        GSthreadManager::sInstance->sleepCurrentThread();
    } while (tiga->fn_8022A900(thread));
}

// TODO Name: starts the function that shows the action of the battle
void Unk801763E4::fn_801765D0(BOOL wait) {
    GSscript::Tiga *tiga;
    Unk80024914 *scripts = lbl_8063E9B0;
    if (scripts == NULL) {
        return;
    }
    Unk80035CB0 *battle = fn_80035D9C();
    if (battle == NULL) {
        return;
    }
    s32 move = fn_80035EA8(battle);
    s32 arg = fn_80035EF0(battle);
    if (fn_80035F98(battle)) {
        _08 = fn_800252EC(scripts, 0, "fightcommon", 12, arg, 0, 0);
        if (_08 != 0) {
            tiga = fn_800250E8(scripts, 0);
            do {
                GSthreadManager::sInstance->sleepCurrentThread();
            } while (tiga->fn_8022A900(_08));
        }
    }
    if (move == 0x1002) {
        _08 = fn_800252EC(scripts, 0, "fightcommon", 1, arg, 0, 0);
        if (wait) {
            tiga = fn_800250E8(scripts, 0);
            do {
                GSthreadManager::sInstance->sleepCurrentThread();
            } while (tiga->fn_8022A900(_08));
        }
    } else if (_00) {
        _08 = fn_800252EC(scripts, 2, "battleMain", 2, _0C[0], _0C[1], _0C[2]);
        if (wait) {
            tiga = fn_800250E8(scripts, 2);
            do {
                GSthreadManager::sInstance->sleepCurrentThread();
            } while (tiga->fn_8022A900(_08));
        }
    }
}

void Unk801763E4::fn_80176770(u32 floorId, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    _08 = fn_801767CC("battleMain", floorId, arg1, arg2, arg3, arg4);
}

// TODO Name: starts a function of the script, and waits for it when arg5 is not 0
s32 Unk801763E4::fn_801767CC(const char *name, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    Unk80024914 *scripts = lbl_8063E9B0;
    if (scripts == NULL) {
        return 0;
    }
    if (fn_80035D9C() == NULL) {
        return 0;
    }
    if (!_00) {
        return 0;
    }
    s32 thread = fn_800252EC(scripts, 2, name, arg1, arg2, arg3, arg4);
    if (arg5) {
        waitForScript(scripts, 2, thread);
        return 0;
    }
    return thread;
}

void Unk801763E4::fn_801768AC() {
    Unk80024914 *scripts = lbl_8063E9B0;
    if (scripts != NULL && _08 != 0) {
        waitForScript(scripts, 2, _08);
    }
}

// TODO Name: starts the function arg0 of the common script
s32 Unk80176B1C::fn_80176920(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Unk80024914 *scripts = lbl_8063E9B0;
    if (scripts == NULL) {
        return 0;
    }
    fn_800250E8(scripts, 0);
    return fn_800252EC(scripts, 0, "fightcommon", arg0, arg1, arg2, arg3);
}

// TODO Name: waits for a function that fn_80176920 started
void Unk80176B1C::fn_801769A0(s32 thread) {
    if (thread != 0 && lbl_8063E9B0 != NULL) {
        GSscript::Tiga *tiga = fn_800250E8(lbl_8063E9B0, 0);
        while (tiga->fn_8022A900(thread)) {
            GSthreadManager::sInstance->sleepCurrentThread();
        }
    }
}

// TODO Name: starts the function that moves the camera, unless it runs already with the same values
void Unk80176B1C::fn_80176A10(s32 arg0, s32 arg1) {
    Unk80024914 *scripts = lbl_8063E9B0;
    if (scripts == NULL) {
        return;
    }
    GSscript::Tiga *tiga = fn_800250E8(scripts, 0);
    if (arg0 == 16) {
        Unk8063EAF0 *effects = fn_8004D80C();
        if (effects != NULL) {
            Unk8004E9F0 *fade = &effects->_34c0;
            if (fade != NULL) {
                GXColor color;
                color.r = 0;
                color.g = 0;
                color.b = 0;
                color.a = 0;
                fade->fn_8004EBA0(&color);
            }
        }
    }
    if (_0 != 0 && tiga->fn_8022A900(_0)) {
        if (_5 == (u8)arg0 && _6 == (u8)arg1) {
            return;
        }
        tiga->fn_8022A8A8(_0);
    }
    _0 = fn_800252EC(scripts, 0, "battleCamera", arg0, arg1, 0, 0);
    _5 = arg0;
    _6 = arg1;
}

// TODO Name: fn_8016A25C passes 1, and fn_8016A7E0 passes 0 at the end of the battle
void Unk80176B1C::fn_80176B14(u8 arg0) {
    _4 = arg0;
}

Unk80176B1C::Unk80176B1C() : _0(0), _4(0), _5(0), _6(0) {}

Unk80176B1C::~Unk80176B1C() {
    if (lbl_8063E9B0 != NULL) {
        GSscript::Tiga *tiga = fn_800250E8(lbl_8063E9B0, 0);
        if (_0 != 0 && tiga->fn_8022A900(_0)) {
            tiga->fn_8022A8A8(_0);
        }
    }
}

// TODO Name: stops all functions of the common script
void Unk80176B1C::fn_80176BC8() {
    if (lbl_8063E9B0 != NULL) {
        GSscript::Tiga *tiga = fn_800250E8(lbl_8063E9B0, 0);
        if (tiga != NULL) {
            tiga->fn_8022A940();
        }
    }
}

// TODO Name: stops the function that moves the camera
void Unk80176B1C::fn_80176C04() {
    if (_0 != 0 && lbl_8063E9B0 != NULL) {
        GSscript::Tiga *tiga = fn_800250E8(lbl_8063E9B0, 0);
        if (_0 != 0 && tiga->fn_8022A900(_0)) {
            tiga->fn_8022A8A8(_0);
        }
        _0 = 0;
    }
}

// TODO Name
s32 Unk80176B1C::fn_80176C84(s32 arg0, s32 arg1, BOOL wait) {
    s32 thread = fn_80176920(11, arg0, arg1, 0);
    if (!wait) {
        return thread;
    }
    fn_801769A0(thread);
    return 0;
}

// TODO Name
s32 Unk80176B1C::fn_80176CEC(s32 arg0, s32 arg1, s32 arg2, BOOL wait) {
    s32 thread = fn_80176920(15, arg0, arg1, arg2);
    if (!wait) {
        return thread;
    }
    fn_801769A0(thread);
    return 0;
}

// TODO Name
s32 Unk80176B1C::fn_80176D58(s32 arg0, s32 arg1, s32 arg2, BOOL wait) {
    s32 thread = fn_80176920(5, arg0, arg1, arg2);
    if (!wait) {
        return thread;
    }
    fn_801769A0(thread);
    return 0;
}

// TODO Name
s32 Unk80176B1C::fn_80176DC4(s32 arg0, BOOL wait) {
    s32 thread = fn_80176920(17, arg0, 0, 0);
    if (!wait) {
        return thread;
    }
    fn_801769A0(thread);
    return 0;
}

// TODO Name
s32 Unk80176B1C::fn_80176E2C(s32 arg0, BOOL wait) {
    s32 thread = fn_80176920(16, arg0, 0, 0);
    if (!wait) {
        return thread;
    }
    fn_801769A0(thread);
    return 0;
}
