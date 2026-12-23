/* RAC5 role
 * Symbol: func_120B40
 * Name: RunProfileMenu
 * Kind: inferred
 * Subsystem: Multiplayer menu / Profile
 * Confidence: high
 * Behavior: Runs one frame of the menu that creates or changes a multiplayer
 *   profile. A state variable selects the step: checking the memory card,
 *   asking for confirmation, waiting for the save, reporting missing space or
 *   a wrong name, and the menu itself, where the pressed buttons confirm,
 *   leave or change the selected entry. On confirmation the chosen name,
 *   picture number and settings are copied into the current profile and the
 *   save is started.
 * Evidence: The profiles are entries of 0x5F8 bytes in the table D_001A2C38,
 *   func_1203F8 checks the entered name, func_10F9D0 returns the menu texts
 *   and func_0C5F20 opens a dialog whose answer func_0C5A28 reports. The
 *   meaning of the single state numbers and of the copied settings is
 *   inferred.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x120B40; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x120B40 */
struct Profile {
    char name[0x11];
    char clan[0x13];
    unsigned int skin;
    float volume;
    char pad_2C[0x10];
    int field_3C;
    int field_40;
    int field_44;
    int field_48;
    char pad_4C[0x5AC];
};

struct ProfileTable {
    int header;
    struct Profile list[2];
};

struct Settings {
    char pad_00[0x18];
    int field_18;
    int field_1C;
    char pad_20[4];
    int field_24;
    float volume;
    char pad_2C[0x10];
    int device;
    int field_40;
};

struct Level {
    char pad_00[0x174];
    int profile;
};

struct SettingsRef {
    struct Settings *current;
};

struct ProfileRef {
    struct ProfileTable *table;
};

struct LevelRef {
    struct Level *current;
};

struct MenuItem {
    int pad_00;
    int id;
};

struct Menu {
    struct MenuItem **items;
    int count;
    int index;
    char pad_0C[0x10];
    unsigned int color;
};

struct Blend;

extern struct SettingsRef D_001A2C34;
extern struct ProfileRef D_001A2C38;
extern struct Blend D_001ABC30;
extern unsigned char D_001BA460;
extern unsigned int D_001BCCF8;
extern float D_001BCCFC;
extern int D_001BCD00;
extern struct Menu D_001BD0D0;
extern struct LevelRef D_001E0228;
extern char D_002E1610[];
extern struct { const char *text; } D_002E1A40;
extern int D_002E1F88;
extern char D_002E1F90[];
extern char D_002E1FA8[];

extern int sprintf(char *out, const char *format, ...);
extern void *memset(void *out, int value, unsigned int size);
extern char *strcpy(char *out, const char *in);
extern int func_018918(int state, int keep);
extern unsigned int func_079AA0(int mask);
extern void func_0949F8(int index, unsigned int color, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_094A60(int index);
extern unsigned int func_0A0CB0(const struct Blend *blend);
extern int func_0A4928(int sound);
extern int func_0A7FD0(struct Menu *menu, unsigned int buttons);
extern struct MenuItem *func_0A8D30(struct Menu *menu);
extern unsigned int func_0AA6F8(void);
extern int func_0AB7E0(int mode);
extern unsigned int func_0C5A28(void);
extern unsigned int func_0C5A38(void);
extern void func_0C5D00(int keep);
extern void func_0C5F20(int mode, const char *text, const char *first, const char *second);
extern char *func_10F9D0(int key);
extern int func_110118(int unused);
extern int func_110198(void);
extern int func_1101C8(void);
extern int func_1102F8(int unused);
extern int func_110748(int id, int device);
extern int func_110B00(void);
extern int func_110B28(void);
extern int func_110B38(void);
extern int func_110BC0(int device);
extern int func_11FDB8(void);
extern int func_11FDF8(void);
extern int func_1203F8(char *name);
extern int func_1204F0(unsigned int skin);
extern void func_121C98(void);
extern void func_121DD0(void);
extern void func_1224F8(void *profile);

static inline void CloseDialog(void)
{
    if (func_0C5A38())
        func_0C5D00(0);
}

static inline void ShowBusy(void)
{
    func_0949F8(3, 0xE0000000, 0x20, 0x20, 3, 0);
}

static inline void ShowSpace(int mode, int key)
{
    int size = func_110B28();

    sprintf(D_002E1610, func_10F9D0(key), size);
    func_0C5F20(mode, D_002E1610, func_10F9D0(0x218), 0);
}

static inline struct Profile *CurrentProfile(void)
{
    return &D_001A2C38.table->list[D_001E0228.current->profile];
}

static inline void ClearName(void)
{
    D_001A2C38.table->list[D_001BCD00].name[0] = 0;
}

static inline void StoreSettings(void)
{
    D_001A2C38.table->list[D_001E0228.current->profile].skin = D_001BCCF8;
    D_001A2C38.table->list[D_001E0228.current->profile].volume = D_001A2C34.current->volume;
    D_001A2C38.table->list[D_001E0228.current->profile].field_3C = D_001A2C34.current->field_24;
    D_001A2C38.table->list[D_001E0228.current->profile].field_40 = D_001A2C34.current->field_40;
    D_001A2C38.table->list[D_001E0228.current->profile].field_44 = D_001A2C34.current->field_18;
    D_001A2C38.table->list[D_001E0228.current->profile].field_48 = D_001A2C34.current->field_1C;
}

void func_120B40(void)
{
    unsigned int buttons = func_079AA0(0x6B10);
    struct MenuItem *item;

    switch (D_002E1F88) {
    case 12:
        if (!func_0C5A38()) {
            D_001BA460 = 1;
            D_002E1F88 = 1;
        }
        break;
    case 4:
        D_001BA460 = 1;
        if (func_110118(1)) {
            ShowBusy();
        } else if (func_1102F8(0)) {
            D_002E1F88 = 1;
        } else {
            D_001BA460 = 0;
            D_002E1F88 = 0;
        }
        break;
    case 3: {
        int size;
        int answer;

        D_001BA460 = 1;
        if (!func_1102F8(0)) {
            D_001BA460 = 0;
            D_002E1F88 = 0;
            break;
        }
        size = func_110B00();
        sprintf(D_002E1610, func_10F9D0(0x6E6), size);
        func_0C5F20(3, D_002E1610, func_10F9D0(0x217), func_10F9D0(0x218));
        answer = func_0C5A28();
        if (answer == 1) {
            func_110BC0(D_001A2C34.current->device);
            D_002E1F88 = 4;
        } else if (answer == 2) {
            D_001BA460 = 0;
            D_002E1F88 = 5;
        }
        break;
    }
    case 5:
        if (!func_1102F8(0)) {
            D_002E1F88 = 0;
            break;
        }
        ShowSpace(2, 0x6E2);
        if (func_0C5A28() == 2) {
            CloseDialog();
            if (func_0AA6F8() == 0x29) {
                ClearName();
                func_018918(0, 1);
            } else {
                func_0AB7E0(0x2C);
            }
        }
        break;
    case 6:
        if (!func_1102F8(0)) {
            D_002E1F88 = 0;
            break;
        }
        if (func_110118(1)) {
            func_0C5F20(0, func_10F9D0(0x6E5), 0, 0);
        } else if (func_110B38()) {
            D_002E1F88 = 1;
        } else {
            D_001BA460 = 1;
            D_002E1F88 = 3;
        }
        break;
    case 0:
        if (func_1102F8(0)) {
            ShowBusy();
            D_002E1F88 = 9;
            break;
        }
        ShowSpace(2, 0x6E2);
        if (func_0C5A28() == 2) {
            CloseDialog();
            if (func_0AA6F8() == 0x29) {
                ClearName();
                func_018918(0, 1);
            } else {
                func_0AB7E0(0x27);
            }
        }
        break;
    case 1:
        D_001BA460 = 1;
        if (!func_11FDB8() && !func_1102F8(1)) {
            D_001BA460 = 0;
            D_002E1F88 = 13;
            break;
        }
        if (func_110748(0x14, D_001A2C34.current->device)) {
            ShowBusy();
            D_002E1F88 = 2;
        } else if (func_110198()) {
            D_001BA460 = 0;
            func_0C5F20(3, func_10F9D0(0x6E7), func_10F9D0(0x712), func_10F9D0(0x218));
            D_002E1F88 = 7;
        } else if (!func_1102F8(0)) {
            D_001BA460 = 0;
            ShowSpace(1, 0x6E2);
            D_002E1F88 = 0;
        }
        break;
    case 2:
        D_001BA460 = 1;
        if (func_110118(1))
            ShowBusy();
        else
            func_1101C8();
        break;
    case 8: {
        int answer;

        if (!func_1102F8(0)) {
            ShowSpace(2, 0x6E2);
            D_002E1F88 = 0;
            break;
        }
        func_0C5F20(3, func_10F9D0(0x6E9), func_10F9D0(0x712), func_10F9D0(0x218));
        answer = func_0C5A28();
        if (answer == 1) {
            D_001BA460 = 1;
            func_0C5F20(0, func_10F9D0(0x6E4), 0, 0);
            D_002E1F88 = 1;
        } else if (answer == 2) {
            CloseDialog();
            ClearName();
            if (func_0AA6F8() == 0x29)
                func_0AB7E0(0x27);
            else
                D_002E1F88 = 9;
        }
        break;
    }
    case 7: {
        int answer;

        if (!func_1102F8(0)) {
            ShowSpace(2, 0x6E2);
            D_002E1F88 = 0;
            break;
        }
        func_0C5F20(3, func_10F9D0(0x6E7), func_10F9D0(0x712), func_10F9D0(0x218));
        answer = func_0C5A28();
        if (answer == 1) {
            D_001BA460 = 1;
            func_0C5F20(0, func_10F9D0(0x6E4), 0, 0);
            D_002E1F88 = 1;
        } else if (answer == 2) {
            CloseDialog();
            if (func_0AA6F8() == 0x29) {
                ClearName();
                func_018918(0, 1);
            } else {
                D_002E1F88 = 9;
            }
        }
        break;
    }
    case 13:
        ShowSpace(2, 0x6E3);
        if (func_0C5A28() == 2) {
            func_0C5D00(0);
            if (func_0AA6F8() == 0x29) {
                ClearName();
                func_0AB7E0(0x27);
            } else {
                func_0AB7E0(0x27);
            }
        }
        break;
    case 15:
        func_0C5F20(2, D_002E1A40.text, func_10F9D0(0x218), 0);
        if (func_0C5A28() == 2) {
            func_0C5D00(0);
            D_002E1F88 = 9;
        }
        break;
    case 9:
        if (!func_11FDB8()) {
            D_002E1F88 = 13;
        } else if (buttons & 0x8000) {
            if (func_0AA6F8() == 0x29) {
                if (D_001BCD00 >= 0 && D_001A2C38.table->list[D_001BCD00].name[0] == 0 && func_1204F0(D_001BCCF8) && !func_1203F8(D_002E1F90)) {
                    D_001E0228.current->profile = D_001BCD00;
                    memset(CurrentProfile(), 0, sizeof(struct Profile));
                    strcpy(D_001A2C38.table->list[D_001E0228.current->profile].name, D_002E1F90);
                    strcpy(D_001A2C38.table->list[D_001E0228.current->profile].clan, D_002E1FA8);
                    StoreSettings();
                    func_11FDF8();
                    func_1224F8(&D_001A2C38.table->list[D_001E0228.current->profile]);
                    func_0C5F20(0, func_10F9D0(0x6E1), 0, 0);
                    D_002E1F88 = 12;
                    func_0A4928(1);
                } else {
                    int result;

                    func_0A4928(11);
                    result = func_1203F8(D_002E1F90);
                    if (result == 1)
                        D_002E1A40.text = func_10F9D0(0x7B6);
                    else if (result == 2)
                        D_002E1A40.text = func_10F9D0(0xA04);
                    else if (!func_1204F0(D_001BCCF8))
                        D_002E1A40.text = func_10F9D0(0x6C4);
                    func_0C5F20(2, D_002E1A40.text, func_10F9D0(0x218), 0);
                    D_002E1F88 = 15;
                }
            } else if (!func_1204F0(D_001BCCF8)) {
                func_0A4928(11);
                D_002E1A40.text = func_10F9D0(0x6C4);
                func_0C5F20(2, D_002E1A40.text, func_10F9D0(0x218), 0);
                D_002E1F88 = 15;
            } else {
                StoreSettings();
                D_002E1F88 = 12;
                func_0A4928(1);
            }
        } else if (buttons & 0x1000) {
            if (func_0C5A38()) {
                func_0C5D00(0);
            } else {
                func_0A4928(0);
                func_0A4928(6);
                if (func_0AA6F8() == 0x29) {
                    ClearName();
                    func_0AB7E0(0x27);
                } else {
                    func_0AB7E0(0x2C);
                }
                break;
            }
        } else if (buttons & 0x40A0) {
            item = func_0A8D30(&D_001BD0D0);
            if (item != 0) {
                CloseDialog();
                if (buttons & 0x4000) {
                    switch (item->id) {
                    case 0x33D:
                        D_001BA460 = 1;
                        func_0A4928(1);
                        ShowBusy();
                        D_002E1F88 = 10;
                        break;
                    case 0x340:
                        func_0A4928(1);
                        func_0A4928(6);
                        func_0AB7E0(0x31);
                        break;
                    }
                } else if ((buttons & 0x80) && item->id == 0x340) {
                    if (D_001BCCFC == 0.0f) {
                        CloseDialog();
                        func_0A4928(11);
                        func_121DD0();
                    }
                } else if ((buttons & 0x20) && item->id == 0x340) {
                    if (D_001BCCFC == 0.0f) {
                        CloseDialog();
                        func_0A4928(11);
                        func_121C98();
                    }
                }
            }
        } else {
            func_0A7FD0(&D_001BD0D0, buttons);
        }
        D_001BD0D0.color = func_0A0CB0(&D_001ABC30);
        break;
    case 10:
        D_001BA460 = 1;
        ShowBusy();
        break;
    case 11:
        D_001BA460 = 1;
        if (func_094A60(3)) {
            D_001BA460 = 0;
            D_002E1F88 = 9;
        }
        break;
    case 14:
        break;
    }
}
