/* RAC5 role
 * Symbol: func_1201D8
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
 * Evidence: The profiles are entries of 0x5F8 bytes in the table D_001A1AB8,
 *   func_11FA90 checks the entered name, func_10F330 returns the menu texts
 *   and func_0C6648 opens a dialog whose answer func_0C6150 reports. The
 *   meaning of the single state numbers and of the copied settings is
 *   inferred.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x1201D8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x1201D8 */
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

extern struct SettingsRef D_001A1AB4;
extern struct ProfileRef D_001A1AB8;
extern struct Blend D_001AAAB0;
extern unsigned char D_001B92E8;
extern unsigned int D_001BBB80;
extern float D_001BBB84;
extern int D_001BBB88;
extern struct Menu D_001BBF58;
extern struct LevelRef D_001E00A8;
extern char D_002E1490[];
extern struct { const char *text; } D_002E18C0;
extern int D_002E1E08;
extern char D_002E1E10[];
extern char D_002E1E28[];

extern int sprintf(char *out, const char *format, ...);
extern void *memset(void *out, int value, unsigned int size);
extern char *strcpy(char *out, const char *in);
extern int func_018C18(int state, int keep);
extern unsigned int func_0795B8(int mask);
extern void func_095168(int index, unsigned int color, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_0951D0(int index);
extern unsigned int func_0A1420(const struct Blend *blend);
extern int func_0A50B0(int sound);
extern int func_0A86F8(struct Menu *menu, unsigned int buttons);
extern struct MenuItem *func_0A9458(struct Menu *menu);
extern unsigned int func_0AAE20(void);
extern int func_0ABF08(int mode);
extern unsigned int func_0C6150(void);
extern unsigned int func_0C6160(void);
extern void func_0C6428(int keep);
extern void func_0C6648(int mode, const char *text, const char *first, const char *second);
extern char *func_10F330(int key);
extern int func_10FA78(int unused);
extern int func_10FAF8(void);
extern int func_10FB28(void);
extern int func_10FC58(int unused);
extern int func_1100A8(int id, int device);
extern int func_110460(void);
extern int func_110488(void);
extern int func_110498(void);
extern int func_110520(int device);
extern int func_11F450(void);
extern int func_11F490(void);
extern int func_11FA90(char *name);
extern int func_11FB88(unsigned int skin);
extern void func_121330(void);
extern void func_121468(void);
extern void func_121B90(void *profile);

static inline void CloseDialog(void)
{
    if (func_0C6160())
        func_0C6428(0);
}

static inline void ShowBusy(void)
{
    func_095168(3, 0xE0000000, 0x20, 0x20, 3, 0);
}

static inline void ShowSpace(int mode, int key)
{
    int size = func_110488();

    sprintf(D_002E1490, func_10F330(key), size);
    func_0C6648(mode, D_002E1490, func_10F330(0x218), 0);
}

static inline struct Profile *CurrentProfile(void)
{
    return &D_001A1AB8.table->list[D_001E00A8.current->profile];
}

static inline void ClearName(void)
{
    D_001A1AB8.table->list[D_001BBB88].name[0] = 0;
}

static inline void StoreSettings(void)
{
    D_001A1AB8.table->list[D_001E00A8.current->profile].skin = D_001BBB80;
    D_001A1AB8.table->list[D_001E00A8.current->profile].volume = D_001A1AB4.current->volume;
    D_001A1AB8.table->list[D_001E00A8.current->profile].field_3C = D_001A1AB4.current->field_24;
    D_001A1AB8.table->list[D_001E00A8.current->profile].field_40 = D_001A1AB4.current->field_40;
    D_001A1AB8.table->list[D_001E00A8.current->profile].field_44 = D_001A1AB4.current->field_18;
    D_001A1AB8.table->list[D_001E00A8.current->profile].field_48 = D_001A1AB4.current->field_1C;
}

void func_1201D8(void)
{
    unsigned int buttons = func_0795B8(0x6B10);
    struct MenuItem *item;

    switch (D_002E1E08) {
    case 12:
        if (!func_0C6160()) {
            D_001B92E8 = 1;
            D_002E1E08 = 1;
        }
        break;
    case 4:
        D_001B92E8 = 1;
        if (func_10FA78(1)) {
            ShowBusy();
        } else if (func_10FC58(0)) {
            D_002E1E08 = 1;
        } else {
            D_001B92E8 = 0;
            D_002E1E08 = 0;
        }
        break;
    case 3: {
        int size;
        int answer;

        D_001B92E8 = 1;
        if (!func_10FC58(0)) {
            D_001B92E8 = 0;
            D_002E1E08 = 0;
            break;
        }
        size = func_110460();
        sprintf(D_002E1490, func_10F330(0x6E6), size);
        func_0C6648(3, D_002E1490, func_10F330(0x217), func_10F330(0x218));
        answer = func_0C6150();
        if (answer == 1) {
            func_110520(D_001A1AB4.current->device);
            D_002E1E08 = 4;
        } else if (answer == 2) {
            D_001B92E8 = 0;
            D_002E1E08 = 5;
        }
        break;
    }
    case 5:
        if (!func_10FC58(0)) {
            D_002E1E08 = 0;
            break;
        }
        ShowSpace(2, 0x6E2);
        if (func_0C6150() == 2) {
            CloseDialog();
            if (func_0AAE20() == 0x29) {
                ClearName();
                func_018C18(0, 1);
            } else {
                func_0ABF08(0x2C);
            }
        }
        break;
    case 6:
        if (!func_10FC58(0)) {
            D_002E1E08 = 0;
            break;
        }
        if (func_10FA78(1)) {
            func_0C6648(0, func_10F330(0x6E5), 0, 0);
        } else if (func_110498()) {
            D_002E1E08 = 1;
        } else {
            D_001B92E8 = 1;
            D_002E1E08 = 3;
        }
        break;
    case 0:
        if (func_10FC58(0)) {
            ShowBusy();
            D_002E1E08 = 9;
            break;
        }
        ShowSpace(2, 0x6E2);
        if (func_0C6150() == 2) {
            CloseDialog();
            if (func_0AAE20() == 0x29) {
                ClearName();
                func_018C18(0, 1);
            } else {
                func_0ABF08(0x27);
            }
        }
        break;
    case 1:
        D_001B92E8 = 1;
        if (!func_11F450() && !func_10FC58(1)) {
            D_001B92E8 = 0;
            D_002E1E08 = 13;
            break;
        }
        if (func_1100A8(0x14, D_001A1AB4.current->device)) {
            ShowBusy();
            D_002E1E08 = 2;
        } else if (func_10FAF8()) {
            D_001B92E8 = 0;
            func_0C6648(3, func_10F330(0x6E7), func_10F330(0x712), func_10F330(0x218));
            D_002E1E08 = 7;
        } else if (!func_10FC58(0)) {
            D_001B92E8 = 0;
            ShowSpace(1, 0x6E2);
            D_002E1E08 = 0;
        }
        break;
    case 2:
        D_001B92E8 = 1;
        if (func_10FA78(1))
            ShowBusy();
        else
            func_10FB28();
        break;
    case 8: {
        int answer;

        if (!func_10FC58(0)) {
            ShowSpace(2, 0x6E2);
            D_002E1E08 = 0;
            break;
        }
        func_0C6648(3, func_10F330(0x6E9), func_10F330(0x712), func_10F330(0x218));
        answer = func_0C6150();
        if (answer == 1) {
            D_001B92E8 = 1;
            func_0C6648(0, func_10F330(0x6E4), 0, 0);
            D_002E1E08 = 1;
        } else if (answer == 2) {
            CloseDialog();
            ClearName();
            if (func_0AAE20() == 0x29)
                func_0ABF08(0x27);
            else
                D_002E1E08 = 9;
        }
        break;
    }
    case 7: {
        int answer;

        if (!func_10FC58(0)) {
            ShowSpace(2, 0x6E2);
            D_002E1E08 = 0;
            break;
        }
        func_0C6648(3, func_10F330(0x6E7), func_10F330(0x712), func_10F330(0x218));
        answer = func_0C6150();
        if (answer == 1) {
            D_001B92E8 = 1;
            func_0C6648(0, func_10F330(0x6E4), 0, 0);
            D_002E1E08 = 1;
        } else if (answer == 2) {
            CloseDialog();
            if (func_0AAE20() == 0x29) {
                ClearName();
                func_018C18(0, 1);
            } else {
                D_002E1E08 = 9;
            }
        }
        break;
    }
    case 13:
        ShowSpace(2, 0x6E3);
        if (func_0C6150() == 2) {
            func_0C6428(0);
            if (func_0AAE20() == 0x29) {
                ClearName();
                func_0ABF08(0x27);
            } else {
                func_0ABF08(0x27);
            }
        }
        break;
    case 15:
        func_0C6648(2, D_002E18C0.text, func_10F330(0x218), 0);
        if (func_0C6150() == 2) {
            func_0C6428(0);
            D_002E1E08 = 9;
        }
        break;
    case 9:
        if (!func_11F450()) {
            D_002E1E08 = 13;
        } else if (buttons & 0x8000) {
            if (func_0AAE20() == 0x29) {
                if (D_001BBB88 >= 0 && D_001A1AB8.table->list[D_001BBB88].name[0] == 0 && func_11FB88(D_001BBB80) && !func_11FA90(D_002E1E10)) {
                    D_001E00A8.current->profile = D_001BBB88;
                    memset(CurrentProfile(), 0, sizeof(struct Profile));
                    strcpy(D_001A1AB8.table->list[D_001E00A8.current->profile].name, D_002E1E10);
                    strcpy(D_001A1AB8.table->list[D_001E00A8.current->profile].clan, D_002E1E28);
                    StoreSettings();
                    func_11F490();
                    func_121B90(&D_001A1AB8.table->list[D_001E00A8.current->profile]);
                    func_0C6648(0, func_10F330(0x6E1), 0, 0);
                    D_002E1E08 = 12;
                    func_0A50B0(1);
                } else {
                    int result;

                    func_0A50B0(11);
                    result = func_11FA90(D_002E1E10);
                    if (result == 1)
                        D_002E18C0.text = func_10F330(0x7B6);
                    else if (result == 2)
                        D_002E18C0.text = func_10F330(0xA04);
                    else if (!func_11FB88(D_001BBB80))
                        D_002E18C0.text = func_10F330(0x6C4);
                    func_0C6648(2, D_002E18C0.text, func_10F330(0x218), 0);
                    D_002E1E08 = 15;
                }
            } else if (!func_11FB88(D_001BBB80)) {
                func_0A50B0(11);
                D_002E18C0.text = func_10F330(0x6C4);
                func_0C6648(2, D_002E18C0.text, func_10F330(0x218), 0);
                D_002E1E08 = 15;
            } else {
                StoreSettings();
                D_002E1E08 = 12;
                func_0A50B0(1);
            }
        } else if (buttons & 0x1000) {
            if (func_0C6160()) {
                func_0C6428(0);
            } else {
                func_0A50B0(0);
                func_0A50B0(6);
                if (func_0AAE20() == 0x29) {
                    ClearName();
                    func_0ABF08(0x27);
                } else {
                    func_0ABF08(0x2C);
                }
                break;
            }
        } else if (buttons & 0x40A0) {
            item = func_0A9458(&D_001BBF58);
            if (item != 0) {
                CloseDialog();
                if (buttons & 0x4000) {
                    switch (item->id) {
                    case 0x33D:
                        D_001B92E8 = 1;
                        func_0A50B0(1);
                        ShowBusy();
                        D_002E1E08 = 10;
                        break;
                    case 0x340:
                        func_0A50B0(1);
                        func_0A50B0(6);
                        func_0ABF08(0x31);
                        break;
                    }
                } else if ((buttons & 0x80) && item->id == 0x340) {
                    if (D_001BBB84 == 0.0f) {
                        CloseDialog();
                        func_0A50B0(11);
                        func_121468();
                    }
                } else if ((buttons & 0x20) && item->id == 0x340) {
                    if (D_001BBB84 == 0.0f) {
                        CloseDialog();
                        func_0A50B0(11);
                        func_121330();
                    }
                }
            }
        } else {
            func_0A86F8(&D_001BBF58, buttons);
        }
        D_001BBF58.color = func_0A1420(&D_001AAAB0);
        break;
    case 10:
        D_001B92E8 = 1;
        ShowBusy();
        break;
    case 11:
        D_001B92E8 = 1;
        if (func_0951D0(3)) {
            D_001B92E8 = 0;
            D_002E1E08 = 9;
        }
        break;
    case 14:
        break;
    }
}
