/* RAC5 role
 * Symbol: func_0F22D8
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
 * Evidence: The profiles are entries of 0x5F8 bytes in the table D_00104198,
 *   func_0F1B90 checks the entered name, func_0E2118 returns the menu texts
 *   and func_0B0B78 opens a dialog whose answer func_0B0680 reports. The
 *   meaning of the single state numbers and of the copied settings is
 *   inferred.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0F22D8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0F22D8 */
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

extern struct SettingsRef D_00104194;
extern struct ProfileRef D_00104198;
extern struct Blend D_0010D190;
extern unsigned char D_0011B988;
extern unsigned int D_0011E220;
extern float D_0011E224;
extern int D_0011E228;
extern struct Menu D_0011E5F8;
extern struct LevelRef D_00137A28;
extern char D_002049E8[];
extern struct { const char *text; } D_00204E00;
extern int D_00205348;
extern char D_00205350[];
extern char D_00205368[];

extern int sprintf(char *out, const char *format, ...);
extern void *memset(void *out, int value, unsigned int size);
extern char *strcpy(char *out, const char *in);
extern int func_0169D0(int state, int keep);
extern unsigned int func_067228(int mask);
extern void func_07F860(int index, unsigned int color, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_07F8C8(int index);
extern unsigned int func_08BB18(const struct Blend *blend);
extern int func_08F6B0(int sound);
extern int func_092C28(struct Menu *menu, unsigned int buttons);
extern struct MenuItem *func_093988(struct Menu *menu);
extern unsigned int func_095350(void);
extern int func_096438(int mode);
extern unsigned int func_0B0680(void);
extern unsigned int func_0B0690(void);
extern void func_0B0958(int keep);
extern void func_0B0B78(int mode, const char *text, const char *first, const char *second);
extern char *func_0E2118(int key);
extern int func_0E2860(int unused);
extern int func_0E28E0(void);
extern int func_0E2910(void);
extern int func_0E2A40(int unused);
extern int func_0E2E90(int id, int device);
extern int func_0E3248(void);
extern int func_0E3270(void);
extern int func_0E3280(void);
extern int func_0E3308(int device);
extern int func_0F1550(void);
extern int func_0F1590(void);
extern int func_0F1B90(char *name);
extern int func_0F1C88(unsigned int skin);
extern void func_0F3430(void);
extern void func_0F3568(void);
extern void func_0F3C90(void *profile);

static inline void CloseDialog(void)
{
    if (func_0B0690())
        func_0B0958(0);
}

static inline void ShowBusy(void)
{
    func_07F860(3, 0xE0000000, 0x20, 0x20, 3, 0);
}

static inline void ShowSpace(int mode, int key)
{
    int size = func_0E3270();

    sprintf(D_002049E8, func_0E2118(key), size);
    func_0B0B78(mode, D_002049E8, func_0E2118(0x218), 0);
}

static inline struct Profile *CurrentProfile(void)
{
    return &D_00104198.table->list[D_00137A28.current->profile];
}

static inline void ClearName(void)
{
    D_00104198.table->list[D_0011E228].name[0] = 0;
}

static inline void StoreSettings(void)
{
    D_00104198.table->list[D_00137A28.current->profile].skin = D_0011E220;
    D_00104198.table->list[D_00137A28.current->profile].volume = D_00104194.current->volume;
    D_00104198.table->list[D_00137A28.current->profile].field_3C = D_00104194.current->field_24;
    D_00104198.table->list[D_00137A28.current->profile].field_40 = D_00104194.current->field_40;
    D_00104198.table->list[D_00137A28.current->profile].field_44 = D_00104194.current->field_18;
    D_00104198.table->list[D_00137A28.current->profile].field_48 = D_00104194.current->field_1C;
}

void func_0F22D8(void)
{
    unsigned int buttons = func_067228(0x6B10);
    struct MenuItem *item;

    switch (D_00205348) {
    case 12:
        if (!func_0B0690()) {
            D_0011B988 = 1;
            D_00205348 = 1;
        }
        break;
    case 4:
        D_0011B988 = 1;
        if (func_0E2860(1)) {
            ShowBusy();
        } else if (func_0E2A40(0)) {
            D_00205348 = 1;
        } else {
            D_0011B988 = 0;
            D_00205348 = 0;
        }
        break;
    case 3: {
        int size;
        int answer;

        D_0011B988 = 1;
        if (!func_0E2A40(0)) {
            D_0011B988 = 0;
            D_00205348 = 0;
            break;
        }
        size = func_0E3248();
        sprintf(D_002049E8, func_0E2118(0x6E6), size);
        func_0B0B78(3, D_002049E8, func_0E2118(0x217), func_0E2118(0x218));
        answer = func_0B0680();
        if (answer == 1) {
            func_0E3308(D_00104194.current->device);
            D_00205348 = 4;
        } else if (answer == 2) {
            D_0011B988 = 0;
            D_00205348 = 5;
        }
        break;
    }
    case 5:
        if (!func_0E2A40(0)) {
            D_00205348 = 0;
            break;
        }
        ShowSpace(2, 0x6E2);
        if (func_0B0680() == 2) {
            CloseDialog();
            if (func_095350() == 0x29) {
                ClearName();
                func_0169D0(0, 1);
            } else {
                func_096438(0x2C);
            }
        }
        break;
    case 6:
        if (!func_0E2A40(0)) {
            D_00205348 = 0;
            break;
        }
        if (func_0E2860(1)) {
            func_0B0B78(0, func_0E2118(0x6E5), 0, 0);
        } else if (func_0E3280()) {
            D_00205348 = 1;
        } else {
            D_0011B988 = 1;
            D_00205348 = 3;
        }
        break;
    case 0:
        if (func_0E2A40(0)) {
            ShowBusy();
            D_00205348 = 9;
            break;
        }
        ShowSpace(2, 0x6E2);
        if (func_0B0680() == 2) {
            CloseDialog();
            if (func_095350() == 0x29) {
                ClearName();
                func_0169D0(0, 1);
            } else {
                func_096438(0x27);
            }
        }
        break;
    case 1:
        D_0011B988 = 1;
        if (!func_0F1550() && !func_0E2A40(1)) {
            D_0011B988 = 0;
            D_00205348 = 13;
            break;
        }
        if (func_0E2E90(0x14, D_00104194.current->device)) {
            ShowBusy();
            D_00205348 = 2;
        } else if (func_0E28E0()) {
            D_0011B988 = 0;
            func_0B0B78(3, func_0E2118(0x6E7), func_0E2118(0x712), func_0E2118(0x218));
            D_00205348 = 7;
        } else if (!func_0E2A40(0)) {
            D_0011B988 = 0;
            ShowSpace(1, 0x6E2);
            D_00205348 = 0;
        }
        break;
    case 2:
        D_0011B988 = 1;
        if (func_0E2860(1))
            ShowBusy();
        else
            func_0E2910();
        break;
    case 8: {
        int answer;

        if (!func_0E2A40(0)) {
            ShowSpace(2, 0x6E2);
            D_00205348 = 0;
            break;
        }
        func_0B0B78(3, func_0E2118(0x6E9), func_0E2118(0x712), func_0E2118(0x218));
        answer = func_0B0680();
        if (answer == 1) {
            D_0011B988 = 1;
            func_0B0B78(0, func_0E2118(0x6E4), 0, 0);
            D_00205348 = 1;
        } else if (answer == 2) {
            CloseDialog();
            ClearName();
            if (func_095350() == 0x29)
                func_096438(0x27);
            else
                D_00205348 = 9;
        }
        break;
    }
    case 7: {
        int answer;

        if (!func_0E2A40(0)) {
            ShowSpace(2, 0x6E2);
            D_00205348 = 0;
            break;
        }
        func_0B0B78(3, func_0E2118(0x6E7), func_0E2118(0x712), func_0E2118(0x218));
        answer = func_0B0680();
        if (answer == 1) {
            D_0011B988 = 1;
            func_0B0B78(0, func_0E2118(0x6E4), 0, 0);
            D_00205348 = 1;
        } else if (answer == 2) {
            CloseDialog();
            if (func_095350() == 0x29) {
                ClearName();
                func_0169D0(0, 1);
            } else {
                D_00205348 = 9;
            }
        }
        break;
    }
    case 13:
        ShowSpace(2, 0x6E3);
        if (func_0B0680() == 2) {
            func_0B0958(0);
            if (func_095350() == 0x29) {
                ClearName();
                func_096438(0x27);
            } else {
                func_096438(0x27);
            }
        }
        break;
    case 15:
        func_0B0B78(2, D_00204E00.text, func_0E2118(0x218), 0);
        if (func_0B0680() == 2) {
            func_0B0958(0);
            D_00205348 = 9;
        }
        break;
    case 9:
        if (!func_0F1550()) {
            D_00205348 = 13;
        } else if (buttons & 0x8000) {
            if (func_095350() == 0x29) {
                if (D_0011E228 >= 0 && D_00104198.table->list[D_0011E228].name[0] == 0 && func_0F1C88(D_0011E220) && !func_0F1B90(D_00205350)) {
                    D_00137A28.current->profile = D_0011E228;
                    memset(CurrentProfile(), 0, sizeof(struct Profile));
                    strcpy(D_00104198.table->list[D_00137A28.current->profile].name, D_00205350);
                    strcpy(D_00104198.table->list[D_00137A28.current->profile].clan, D_00205368);
                    StoreSettings();
                    func_0F1590();
                    func_0F3C90(&D_00104198.table->list[D_00137A28.current->profile]);
                    func_0B0B78(0, func_0E2118(0x6E1), 0, 0);
                    D_00205348 = 12;
                    func_08F6B0(1);
                } else {
                    int result;

                    func_08F6B0(11);
                    result = func_0F1B90(D_00205350);
                    if (result == 1)
                        D_00204E00.text = func_0E2118(0x7B6);
                    else if (result == 2)
                        D_00204E00.text = func_0E2118(0xA04);
                    else if (!func_0F1C88(D_0011E220))
                        D_00204E00.text = func_0E2118(0x6C4);
                    func_0B0B78(2, D_00204E00.text, func_0E2118(0x218), 0);
                    D_00205348 = 15;
                }
            } else if (!func_0F1C88(D_0011E220)) {
                func_08F6B0(11);
                D_00204E00.text = func_0E2118(0x6C4);
                func_0B0B78(2, D_00204E00.text, func_0E2118(0x218), 0);
                D_00205348 = 15;
            } else {
                StoreSettings();
                D_00205348 = 12;
                func_08F6B0(1);
            }
        } else if (buttons & 0x1000) {
            if (func_0B0690()) {
                func_0B0958(0);
            } else {
                func_08F6B0(0);
                func_08F6B0(6);
                if (func_095350() == 0x29) {
                    ClearName();
                    func_096438(0x27);
                } else {
                    func_096438(0x2C);
                }
                break;
            }
        } else if (buttons & 0x40A0) {
            item = func_093988(&D_0011E5F8);
            if (item != 0) {
                CloseDialog();
                if (buttons & 0x4000) {
                    switch (item->id) {
                    case 0x33D:
                        D_0011B988 = 1;
                        func_08F6B0(1);
                        ShowBusy();
                        D_00205348 = 10;
                        break;
                    case 0x340:
                        func_08F6B0(1);
                        func_08F6B0(6);
                        func_096438(0x31);
                        break;
                    }
                } else if ((buttons & 0x80) && item->id == 0x340) {
                    if (D_0011E224 == 0.0f) {
                        CloseDialog();
                        func_08F6B0(11);
                        func_0F3568();
                    }
                } else if ((buttons & 0x20) && item->id == 0x340) {
                    if (D_0011E224 == 0.0f) {
                        CloseDialog();
                        func_08F6B0(11);
                        func_0F3430();
                    }
                }
            }
        } else {
            func_092C28(&D_0011E5F8, buttons);
        }
        D_0011E5F8.color = func_08BB18(&D_0010D190);
        break;
    case 10:
        D_0011B988 = 1;
        ShowBusy();
        break;
    case 11:
        D_0011B988 = 1;
        if (func_07F8C8(3)) {
            D_0011B988 = 0;
            D_00205348 = 9;
        }
        break;
    case 14:
        break;
    }
}
