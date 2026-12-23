/* RAC5 role
 * Symbol: func_11FC00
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
 * Evidence: The profiles are entries of 0x5F8 bytes in the table D_001950B8,
 *   func_11F4B8 checks the entered name, func_10E8A8 returns the menu texts
 *   and func_0C5B88 opens a dialog whose answer func_0C5690 reports. The
 *   meaning of the single state numbers and of the copied settings is
 *   inferred.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x11FC00; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x11FC00 */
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

extern struct SettingsRef D_001950B4;
extern struct ProfileRef D_001950B8;
extern struct Blend D_0019E0B0;
extern unsigned char D_001AC8E0;
extern unsigned int D_001AF178;
extern float D_001AF17C;
extern int D_001AF180;
extern struct Menu D_001AF550;
extern struct LevelRef D_001D13A8;
extern char D_002D2790[];
extern struct { const char *text; } D_002D2BC0;
extern int D_002D3108;
extern char D_002D3110[];
extern char D_002D3128[];

extern int sprintf(char *out, const char *format, ...);
extern void *memset(void *out, int value, unsigned int size);
extern char *strcpy(char *out, const char *in);
extern int func_018598(int state, int keep);
extern unsigned int func_07A030(int mask);
extern void func_094660(int index, unsigned int color, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_0946C8(int index);
extern unsigned int func_0A0918(const struct Blend *blend);
extern int func_0A4590(int sound);
extern int func_0A7C38(struct Menu *menu, unsigned int buttons);
extern struct MenuItem *func_0A8998(struct Menu *menu);
extern unsigned int func_0AA360(void);
extern int func_0AB448(int mode);
extern unsigned int func_0C5690(void);
extern unsigned int func_0C56A0(void);
extern void func_0C5968(int keep);
extern void func_0C5B88(int mode, const char *text, const char *first, const char *second);
extern char *func_10E8A8(int key);
extern int func_10EFF0(int unused);
extern int func_10F070(void);
extern int func_10F0A0(void);
extern int func_10F1D0(int unused);
extern int func_10F620(int id, int device);
extern int func_10F9D8(void);
extern int func_10FA00(void);
extern int func_10FA10(void);
extern int func_10FA98(int device);
extern int func_11EE78(void);
extern int func_11EEB8(void);
extern int func_11F4B8(char *name);
extern int func_11F5B0(unsigned int skin);
extern void func_120D58(void);
extern void func_120E90(void);
extern void func_1215B8(void *profile);

static inline void CloseDialog(void)
{
    if (func_0C56A0())
        func_0C5968(0);
}

static inline void ShowBusy(void)
{
    func_094660(3, 0xE0000000, 0x20, 0x20, 3, 0);
}

static inline void ShowSpace(int mode, int key)
{
    int size = func_10FA00();

    sprintf(D_002D2790, func_10E8A8(key), size);
    func_0C5B88(mode, D_002D2790, func_10E8A8(0x218), 0);
}

static inline struct Profile *CurrentProfile(void)
{
    return &D_001950B8.table->list[D_001D13A8.current->profile];
}

static inline void ClearName(void)
{
    D_001950B8.table->list[D_001AF180].name[0] = 0;
}

static inline void StoreSettings(void)
{
    D_001950B8.table->list[D_001D13A8.current->profile].skin = D_001AF178;
    D_001950B8.table->list[D_001D13A8.current->profile].volume = D_001950B4.current->volume;
    D_001950B8.table->list[D_001D13A8.current->profile].field_3C = D_001950B4.current->field_24;
    D_001950B8.table->list[D_001D13A8.current->profile].field_40 = D_001950B4.current->field_40;
    D_001950B8.table->list[D_001D13A8.current->profile].field_44 = D_001950B4.current->field_18;
    D_001950B8.table->list[D_001D13A8.current->profile].field_48 = D_001950B4.current->field_1C;
}

void func_11FC00(void)
{
    unsigned int buttons = func_07A030(0x6B10);
    struct MenuItem *item;

    switch (D_002D3108) {
    case 12:
        if (!func_0C56A0()) {
            D_001AC8E0 = 1;
            D_002D3108 = 1;
        }
        break;
    case 4:
        D_001AC8E0 = 1;
        if (func_10EFF0(1)) {
            ShowBusy();
        } else if (func_10F1D0(0)) {
            D_002D3108 = 1;
        } else {
            D_001AC8E0 = 0;
            D_002D3108 = 0;
        }
        break;
    case 3: {
        int size;
        int answer;

        D_001AC8E0 = 1;
        if (!func_10F1D0(0)) {
            D_001AC8E0 = 0;
            D_002D3108 = 0;
            break;
        }
        size = func_10F9D8();
        sprintf(D_002D2790, func_10E8A8(0x6E6), size);
        func_0C5B88(3, D_002D2790, func_10E8A8(0x217), func_10E8A8(0x218));
        answer = func_0C5690();
        if (answer == 1) {
            func_10FA98(D_001950B4.current->device);
            D_002D3108 = 4;
        } else if (answer == 2) {
            D_001AC8E0 = 0;
            D_002D3108 = 5;
        }
        break;
    }
    case 5:
        if (!func_10F1D0(0)) {
            D_002D3108 = 0;
            break;
        }
        ShowSpace(2, 0x6E2);
        if (func_0C5690() == 2) {
            CloseDialog();
            if (func_0AA360() == 0x29) {
                ClearName();
                func_018598(0, 1);
            } else {
                func_0AB448(0x2C);
            }
        }
        break;
    case 6:
        if (!func_10F1D0(0)) {
            D_002D3108 = 0;
            break;
        }
        if (func_10EFF0(1)) {
            func_0C5B88(0, func_10E8A8(0x6E5), 0, 0);
        } else if (func_10FA10()) {
            D_002D3108 = 1;
        } else {
            D_001AC8E0 = 1;
            D_002D3108 = 3;
        }
        break;
    case 0:
        if (func_10F1D0(0)) {
            ShowBusy();
            D_002D3108 = 9;
            break;
        }
        ShowSpace(2, 0x6E2);
        if (func_0C5690() == 2) {
            CloseDialog();
            if (func_0AA360() == 0x29) {
                ClearName();
                func_018598(0, 1);
            } else {
                func_0AB448(0x27);
            }
        }
        break;
    case 1:
        D_001AC8E0 = 1;
        if (!func_11EE78() && !func_10F1D0(1)) {
            D_001AC8E0 = 0;
            D_002D3108 = 13;
            break;
        }
        if (func_10F620(0x14, D_001950B4.current->device)) {
            ShowBusy();
            D_002D3108 = 2;
        } else if (func_10F070()) {
            D_001AC8E0 = 0;
            func_0C5B88(3, func_10E8A8(0x6E7), func_10E8A8(0x712), func_10E8A8(0x218));
            D_002D3108 = 7;
        } else if (!func_10F1D0(0)) {
            D_001AC8E0 = 0;
            ShowSpace(1, 0x6E2);
            D_002D3108 = 0;
        }
        break;
    case 2:
        D_001AC8E0 = 1;
        if (func_10EFF0(1))
            ShowBusy();
        else
            func_10F0A0();
        break;
    case 8: {
        int answer;

        if (!func_10F1D0(0)) {
            ShowSpace(2, 0x6E2);
            D_002D3108 = 0;
            break;
        }
        func_0C5B88(3, func_10E8A8(0x6E9), func_10E8A8(0x712), func_10E8A8(0x218));
        answer = func_0C5690();
        if (answer == 1) {
            D_001AC8E0 = 1;
            func_0C5B88(0, func_10E8A8(0x6E4), 0, 0);
            D_002D3108 = 1;
        } else if (answer == 2) {
            CloseDialog();
            ClearName();
            if (func_0AA360() == 0x29)
                func_0AB448(0x27);
            else
                D_002D3108 = 9;
        }
        break;
    }
    case 7: {
        int answer;

        if (!func_10F1D0(0)) {
            ShowSpace(2, 0x6E2);
            D_002D3108 = 0;
            break;
        }
        func_0C5B88(3, func_10E8A8(0x6E7), func_10E8A8(0x712), func_10E8A8(0x218));
        answer = func_0C5690();
        if (answer == 1) {
            D_001AC8E0 = 1;
            func_0C5B88(0, func_10E8A8(0x6E4), 0, 0);
            D_002D3108 = 1;
        } else if (answer == 2) {
            CloseDialog();
            if (func_0AA360() == 0x29) {
                ClearName();
                func_018598(0, 1);
            } else {
                D_002D3108 = 9;
            }
        }
        break;
    }
    case 13:
        ShowSpace(2, 0x6E3);
        if (func_0C5690() == 2) {
            func_0C5968(0);
            if (func_0AA360() == 0x29) {
                ClearName();
                func_0AB448(0x27);
            } else {
                func_0AB448(0x27);
            }
        }
        break;
    case 15:
        func_0C5B88(2, D_002D2BC0.text, func_10E8A8(0x218), 0);
        if (func_0C5690() == 2) {
            func_0C5968(0);
            D_002D3108 = 9;
        }
        break;
    case 9:
        if (!func_11EE78()) {
            D_002D3108 = 13;
        } else if (buttons & 0x8000) {
            if (func_0AA360() == 0x29) {
                if (D_001AF180 >= 0 && D_001950B8.table->list[D_001AF180].name[0] == 0 && func_11F5B0(D_001AF178) && !func_11F4B8(D_002D3110)) {
                    D_001D13A8.current->profile = D_001AF180;
                    memset(CurrentProfile(), 0, sizeof(struct Profile));
                    strcpy(D_001950B8.table->list[D_001D13A8.current->profile].name, D_002D3110);
                    strcpy(D_001950B8.table->list[D_001D13A8.current->profile].clan, D_002D3128);
                    StoreSettings();
                    func_11EEB8();
                    func_1215B8(&D_001950B8.table->list[D_001D13A8.current->profile]);
                    func_0C5B88(0, func_10E8A8(0x6E1), 0, 0);
                    D_002D3108 = 12;
                    func_0A4590(1);
                } else {
                    int result;

                    func_0A4590(11);
                    result = func_11F4B8(D_002D3110);
                    if (result == 1)
                        D_002D2BC0.text = func_10E8A8(0x7B6);
                    else if (result == 2)
                        D_002D2BC0.text = func_10E8A8(0xA04);
                    else if (!func_11F5B0(D_001AF178))
                        D_002D2BC0.text = func_10E8A8(0x6C4);
                    func_0C5B88(2, D_002D2BC0.text, func_10E8A8(0x218), 0);
                    D_002D3108 = 15;
                }
            } else if (!func_11F5B0(D_001AF178)) {
                func_0A4590(11);
                D_002D2BC0.text = func_10E8A8(0x6C4);
                func_0C5B88(2, D_002D2BC0.text, func_10E8A8(0x218), 0);
                D_002D3108 = 15;
            } else {
                StoreSettings();
                D_002D3108 = 12;
                func_0A4590(1);
            }
        } else if (buttons & 0x1000) {
            if (func_0C56A0()) {
                func_0C5968(0);
            } else {
                func_0A4590(0);
                func_0A4590(6);
                if (func_0AA360() == 0x29) {
                    ClearName();
                    func_0AB448(0x27);
                } else {
                    func_0AB448(0x2C);
                }
                break;
            }
        } else if (buttons & 0x40A0) {
            item = func_0A8998(&D_001AF550);
            if (item != 0) {
                CloseDialog();
                if (buttons & 0x4000) {
                    switch (item->id) {
                    case 0x33D:
                        D_001AC8E0 = 1;
                        func_0A4590(1);
                        ShowBusy();
                        D_002D3108 = 10;
                        break;
                    case 0x340:
                        func_0A4590(1);
                        func_0A4590(6);
                        func_0AB448(0x31);
                        break;
                    }
                } else if ((buttons & 0x80) && item->id == 0x340) {
                    if (D_001AF17C == 0.0f) {
                        CloseDialog();
                        func_0A4590(11);
                        func_120E90();
                    }
                } else if ((buttons & 0x20) && item->id == 0x340) {
                    if (D_001AF17C == 0.0f) {
                        CloseDialog();
                        func_0A4590(11);
                        func_120D58();
                    }
                }
            }
        } else {
            func_0A7C38(&D_001AF550, buttons);
        }
        D_001AF550.color = func_0A0918(&D_0019E0B0);
        break;
    case 10:
        D_001AC8E0 = 1;
        ShowBusy();
        break;
    case 11:
        D_001AC8E0 = 1;
        if (func_0946C8(3)) {
            D_001AC8E0 = 0;
            D_002D3108 = 9;
        }
        break;
    case 14:
        break;
    }
}
