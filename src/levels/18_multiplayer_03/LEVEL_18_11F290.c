/* RAC5 role
 * Symbol: func_11F290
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
 * Evidence: The profiles are entries of 0x5F8 bytes in the table D_001A2F38,
 *   func_11EB48 checks the entered name, func_10DFE0 returns the menu texts
 *   and func_0C5620 opens a dialog whose answer func_0C5128 reports. The
 *   meaning of the single state numbers and of the copied settings is
 *   inferred.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x11F290; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x11F290 */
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

extern struct SettingsRef D_001A2F34;
extern struct ProfileRef D_001A2F38;
extern struct Blend D_001ABF30;
extern unsigned char D_001BA768;
extern unsigned int D_001BD000;
extern float D_001BD004;
extern int D_001BD008;
extern struct Menu D_001BD3D8;
extern struct LevelRef D_001E0428;
extern char D_002E1810[];
extern struct { const char *text; } D_002E1C40;
extern int D_002E2188;
extern char D_002E2190[];
extern char D_002E21A8[];

extern int sprintf(char *out, const char *format, ...);
extern void *memset(void *out, int value, unsigned int size);
extern char *strcpy(char *out, const char *in);
extern int func_018260(int state, int keep);
extern unsigned int func_078F38(int mask);
extern void func_094178(int index, unsigned int color, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_0941E0(int index);
extern unsigned int func_0A0430(const struct Blend *blend);
extern int func_0A40A8(int sound);
extern int func_0A76D0(struct Menu *menu, unsigned int buttons);
extern struct MenuItem *func_0A8430(struct Menu *menu);
extern unsigned int func_0A9DF8(void);
extern int func_0AAEE0(int mode);
extern unsigned int func_0C5128(void);
extern unsigned int func_0C5138(void);
extern void func_0C5400(int keep);
extern void func_0C5620(int mode, const char *text, const char *first, const char *second);
extern char *func_10DFE0(int key);
extern int func_10E728(int unused);
extern int func_10E7A8(void);
extern int func_10E7D8(void);
extern int func_10E908(int unused);
extern int func_10ED58(int id, int device);
extern int func_10F110(void);
extern int func_10F138(void);
extern int func_10F148(void);
extern int func_10F1D0(int device);
extern int func_11E508(void);
extern int func_11E548(void);
extern int func_11EB48(char *name);
extern int func_11EC40(unsigned int skin);
extern void func_1203E8(void);
extern void func_120520(void);
extern void func_120C48(void *profile);

static inline void CloseDialog(void)
{
    if (func_0C5138())
        func_0C5400(0);
}

static inline void ShowBusy(void)
{
    func_094178(3, 0xE0000000, 0x20, 0x20, 3, 0);
}

static inline void ShowSpace(int mode, int key)
{
    int size = func_10F138();

    sprintf(D_002E1810, func_10DFE0(key), size);
    func_0C5620(mode, D_002E1810, func_10DFE0(0x218), 0);
}

static inline struct Profile *CurrentProfile(void)
{
    return &D_001A2F38.table->list[D_001E0428.current->profile];
}

static inline void ClearName(void)
{
    D_001A2F38.table->list[D_001BD008].name[0] = 0;
}

static inline void StoreSettings(void)
{
    D_001A2F38.table->list[D_001E0428.current->profile].skin = D_001BD000;
    D_001A2F38.table->list[D_001E0428.current->profile].volume = D_001A2F34.current->volume;
    D_001A2F38.table->list[D_001E0428.current->profile].field_3C = D_001A2F34.current->field_24;
    D_001A2F38.table->list[D_001E0428.current->profile].field_40 = D_001A2F34.current->field_40;
    D_001A2F38.table->list[D_001E0428.current->profile].field_44 = D_001A2F34.current->field_18;
    D_001A2F38.table->list[D_001E0428.current->profile].field_48 = D_001A2F34.current->field_1C;
}

void func_11F290(void)
{
    unsigned int buttons = func_078F38(0x6B10);
    struct MenuItem *item;

    switch (D_002E2188) {
    case 12:
        if (!func_0C5138()) {
            D_001BA768 = 1;
            D_002E2188 = 1;
        }
        break;
    case 4:
        D_001BA768 = 1;
        if (func_10E728(1)) {
            ShowBusy();
        } else if (func_10E908(0)) {
            D_002E2188 = 1;
        } else {
            D_001BA768 = 0;
            D_002E2188 = 0;
        }
        break;
    case 3: {
        int size;
        int answer;

        D_001BA768 = 1;
        if (!func_10E908(0)) {
            D_001BA768 = 0;
            D_002E2188 = 0;
            break;
        }
        size = func_10F110();
        sprintf(D_002E1810, func_10DFE0(0x6E6), size);
        func_0C5620(3, D_002E1810, func_10DFE0(0x217), func_10DFE0(0x218));
        answer = func_0C5128();
        if (answer == 1) {
            func_10F1D0(D_001A2F34.current->device);
            D_002E2188 = 4;
        } else if (answer == 2) {
            D_001BA768 = 0;
            D_002E2188 = 5;
        }
        break;
    }
    case 5:
        if (!func_10E908(0)) {
            D_002E2188 = 0;
            break;
        }
        ShowSpace(2, 0x6E2);
        if (func_0C5128() == 2) {
            CloseDialog();
            if (func_0A9DF8() == 0x29) {
                ClearName();
                func_018260(0, 1);
            } else {
                func_0AAEE0(0x2C);
            }
        }
        break;
    case 6:
        if (!func_10E908(0)) {
            D_002E2188 = 0;
            break;
        }
        if (func_10E728(1)) {
            func_0C5620(0, func_10DFE0(0x6E5), 0, 0);
        } else if (func_10F148()) {
            D_002E2188 = 1;
        } else {
            D_001BA768 = 1;
            D_002E2188 = 3;
        }
        break;
    case 0:
        if (func_10E908(0)) {
            ShowBusy();
            D_002E2188 = 9;
            break;
        }
        ShowSpace(2, 0x6E2);
        if (func_0C5128() == 2) {
            CloseDialog();
            if (func_0A9DF8() == 0x29) {
                ClearName();
                func_018260(0, 1);
            } else {
                func_0AAEE0(0x27);
            }
        }
        break;
    case 1:
        D_001BA768 = 1;
        if (!func_11E508() && !func_10E908(1)) {
            D_001BA768 = 0;
            D_002E2188 = 13;
            break;
        }
        if (func_10ED58(0x14, D_001A2F34.current->device)) {
            ShowBusy();
            D_002E2188 = 2;
        } else if (func_10E7A8()) {
            D_001BA768 = 0;
            func_0C5620(3, func_10DFE0(0x6E7), func_10DFE0(0x712), func_10DFE0(0x218));
            D_002E2188 = 7;
        } else if (!func_10E908(0)) {
            D_001BA768 = 0;
            ShowSpace(1, 0x6E2);
            D_002E2188 = 0;
        }
        break;
    case 2:
        D_001BA768 = 1;
        if (func_10E728(1))
            ShowBusy();
        else
            func_10E7D8();
        break;
    case 8: {
        int answer;

        if (!func_10E908(0)) {
            ShowSpace(2, 0x6E2);
            D_002E2188 = 0;
            break;
        }
        func_0C5620(3, func_10DFE0(0x6E9), func_10DFE0(0x712), func_10DFE0(0x218));
        answer = func_0C5128();
        if (answer == 1) {
            D_001BA768 = 1;
            func_0C5620(0, func_10DFE0(0x6E4), 0, 0);
            D_002E2188 = 1;
        } else if (answer == 2) {
            CloseDialog();
            ClearName();
            if (func_0A9DF8() == 0x29)
                func_0AAEE0(0x27);
            else
                D_002E2188 = 9;
        }
        break;
    }
    case 7: {
        int answer;

        if (!func_10E908(0)) {
            ShowSpace(2, 0x6E2);
            D_002E2188 = 0;
            break;
        }
        func_0C5620(3, func_10DFE0(0x6E7), func_10DFE0(0x712), func_10DFE0(0x218));
        answer = func_0C5128();
        if (answer == 1) {
            D_001BA768 = 1;
            func_0C5620(0, func_10DFE0(0x6E4), 0, 0);
            D_002E2188 = 1;
        } else if (answer == 2) {
            CloseDialog();
            if (func_0A9DF8() == 0x29) {
                ClearName();
                func_018260(0, 1);
            } else {
                D_002E2188 = 9;
            }
        }
        break;
    }
    case 13:
        ShowSpace(2, 0x6E3);
        if (func_0C5128() == 2) {
            func_0C5400(0);
            if (func_0A9DF8() == 0x29) {
                ClearName();
                func_0AAEE0(0x27);
            } else {
                func_0AAEE0(0x27);
            }
        }
        break;
    case 15:
        func_0C5620(2, D_002E1C40.text, func_10DFE0(0x218), 0);
        if (func_0C5128() == 2) {
            func_0C5400(0);
            D_002E2188 = 9;
        }
        break;
    case 9:
        if (!func_11E508()) {
            D_002E2188 = 13;
        } else if (buttons & 0x8000) {
            if (func_0A9DF8() == 0x29) {
                if (D_001BD008 >= 0 && D_001A2F38.table->list[D_001BD008].name[0] == 0 && func_11EC40(D_001BD000) && !func_11EB48(D_002E2190)) {
                    D_001E0428.current->profile = D_001BD008;
                    memset(CurrentProfile(), 0, sizeof(struct Profile));
                    strcpy(D_001A2F38.table->list[D_001E0428.current->profile].name, D_002E2190);
                    strcpy(D_001A2F38.table->list[D_001E0428.current->profile].clan, D_002E21A8);
                    StoreSettings();
                    func_11E548();
                    func_120C48(&D_001A2F38.table->list[D_001E0428.current->profile]);
                    func_0C5620(0, func_10DFE0(0x6E1), 0, 0);
                    D_002E2188 = 12;
                    func_0A40A8(1);
                } else {
                    int result;

                    func_0A40A8(11);
                    result = func_11EB48(D_002E2190);
                    if (result == 1)
                        D_002E1C40.text = func_10DFE0(0x7B6);
                    else if (result == 2)
                        D_002E1C40.text = func_10DFE0(0xA04);
                    else if (!func_11EC40(D_001BD000))
                        D_002E1C40.text = func_10DFE0(0x6C4);
                    func_0C5620(2, D_002E1C40.text, func_10DFE0(0x218), 0);
                    D_002E2188 = 15;
                }
            } else if (!func_11EC40(D_001BD000)) {
                func_0A40A8(11);
                D_002E1C40.text = func_10DFE0(0x6C4);
                func_0C5620(2, D_002E1C40.text, func_10DFE0(0x218), 0);
                D_002E2188 = 15;
            } else {
                StoreSettings();
                D_002E2188 = 12;
                func_0A40A8(1);
            }
        } else if (buttons & 0x1000) {
            if (func_0C5138()) {
                func_0C5400(0);
            } else {
                func_0A40A8(0);
                func_0A40A8(6);
                if (func_0A9DF8() == 0x29) {
                    ClearName();
                    func_0AAEE0(0x27);
                } else {
                    func_0AAEE0(0x2C);
                }
                break;
            }
        } else if (buttons & 0x40A0) {
            item = func_0A8430(&D_001BD3D8);
            if (item != 0) {
                CloseDialog();
                if (buttons & 0x4000) {
                    switch (item->id) {
                    case 0x33D:
                        D_001BA768 = 1;
                        func_0A40A8(1);
                        ShowBusy();
                        D_002E2188 = 10;
                        break;
                    case 0x340:
                        func_0A40A8(1);
                        func_0A40A8(6);
                        func_0AAEE0(0x31);
                        break;
                    }
                } else if ((buttons & 0x80) && item->id == 0x340) {
                    if (D_001BD004 == 0.0f) {
                        CloseDialog();
                        func_0A40A8(11);
                        func_120520();
                    }
                } else if ((buttons & 0x20) && item->id == 0x340) {
                    if (D_001BD004 == 0.0f) {
                        CloseDialog();
                        func_0A40A8(11);
                        func_1203E8();
                    }
                }
            }
        } else {
            func_0A76D0(&D_001BD3D8, buttons);
        }
        D_001BD3D8.color = func_0A0430(&D_001ABF30);
        break;
    case 10:
        D_001BA768 = 1;
        ShowBusy();
        break;
    case 11:
        D_001BA768 = 1;
        if (func_0941E0(3)) {
            D_001BA768 = 0;
            D_002E2188 = 9;
        }
        break;
    case 14:
        break;
    }
}
