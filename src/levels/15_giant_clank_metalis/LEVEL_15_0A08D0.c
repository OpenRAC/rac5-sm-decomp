/* RAC5 role
 * Symbol: func_0A08D0
 * Name: UpdateOptionsPage
 * Kind: inferred
 * Subsystem: Menu / Options
 * Confidence: medium
 * Behavior: Updates an options page: leaves it, moves between its two
 *   columns or changes the selected option.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0A08D0, LEVEL_21.REL + 0x0A08D0; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0A08D0 */
struct Page {
    char pad00[8];
    int option;
    char pad0C[0x10];
    unsigned int blend;
};

struct Settings {
    char pad00[8];
    int flag08;
    char pad0C[0x18];
    int choice24;
    float signs28[2];
    float signs30[2];
    int flag38;
    char pad3C[8];
    int flag44;
};

extern struct Page D_001536A0;
extern unsigned char D_0015301C;
extern int D_00153748;
extern struct {
    struct Settings *settings;
} D_00148C2C;
extern char D_001516B0[];
extern unsigned int func_06C700(int value);
extern int func_096530(int sound);
extern void func_016A10(int state, int arg);
extern int func_09D0C8(int mode);
extern int func_099CF0(struct Page *page, int buttons);
extern unsigned int func_093380(void *blend);
extern void func_0A0DB8(void);
extern void func_021CC0(void);
extern void func_0219A0(void);
extern void func_021D58(void);

static inline void Decrease(int *value, int highest)
{
    --*value;
    if (*value < 0) {
        *value = highest;
    }
}

static inline void Increase(int *value, int highest)
{
    ++*value;
    if (*value > highest) {
        *value = 0;
    }
}

void func_0A08D0(void)
{
    unsigned int buttons = func_06C700(0x6B10);
    int changed;

    if (buttons & 8) {
        func_096530(0);
        func_096530(7);
        func_016A10(4, 0);
    } else if (buttons & 0x1000) {
        func_096530(0);
        func_096530(7);
        func_09D0C8(6);
    } else if (D_001536A0.option == 0 && (buttons & 0x40A0)) {
        {
            D_0015301C = 1;
            if (buttons & 0x80) {
                func_096530(11);
                Decrease(&D_00153748, 1);
                D_0015301C = 1;
            } else if (buttons & 0x4020) {
                func_096530(11);
                Increase(&D_00153748, 1);
                D_0015301C = 1;
            }
        }
    } else if (D_001536A0.option != 0 && (buttons & 0x40A0)) {
        D_0015301C = 1;
        changed = 1;
        switch (D_001536A0.option) {
        case 2:
            if (D_00153748 == 0) {
                D_00148C2C.settings->signs28[1] = -D_00148C2C.settings->signs28[1];
            } else {
                D_00148C2C.settings->signs30[1] = -D_00148C2C.settings->signs30[1];
            }
            break;
        case 1:
            if (D_00153748 == 0) {
                D_00148C2C.settings->signs28[0] = -D_00148C2C.settings->signs28[0];
            } else {
                D_00148C2C.settings->signs30[0] = -D_00148C2C.settings->signs30[0];
            }
            break;
        case 4:
            D_00148C2C.settings->flag38 = 1 - D_00148C2C.settings->flag38;
            break;
        case 3:
            if (buttons & 0x4020) {
                D_00148C2C.settings->choice24++;
                if (D_00148C2C.settings->choice24 > 2) {
                    D_00148C2C.settings->choice24 = 0;
                }
            } else if (buttons & 0x80) {
                D_00148C2C.settings->choice24--;
                if (D_00148C2C.settings->choice24 < 0) {
                    D_00148C2C.settings->choice24 = 2;
                }
            }
            break;
        case 5:
            D_00148C2C.settings->flag08 ^= 1;
            break;
        case 6:
            if (D_00148C2C.settings->flag44 != 0) {
                D_00148C2C.settings->flag44 = 0;
            } else {
                D_00148C2C.settings->flag44 = 1;
            }
            break;
        default:
            changed = 0;
            break;
        }
        if (changed) {
            func_096530(11);
        }
    } else {
        func_099CF0(&D_001536A0, buttons);
    }
    D_001536A0.blend = func_093380(D_001516B0);
    func_0A0DB8();
    func_021CC0();
    func_0219A0();
    func_021D58();
}
