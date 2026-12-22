/* RAC5 role
 * Symbol: func_0C0070
 * Name: UpdateOptionsPage
 * Kind: inferred
 * Subsystem: Menu / Options
 * Confidence: medium
 * Behavior: Updates an options page: leaves it, moves between its two
 *   columns or changes the selected option.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0C0070; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0C0070 */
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

extern struct Page D_002170A0;
extern unsigned char D_00216A1C;
extern int D_00217148;
extern struct {
    struct Settings *settings;
} D_0020C62C;
extern char D_002150B0[];
extern unsigned int func_087E78(int value);
extern int func_0B5E08(int sound);
extern void func_01A590(int state, int arg);
extern int func_0BC868(int mode);
extern int func_0B9490(struct Page *page, int buttons);
extern unsigned int func_0B28A0(void *blend);
extern void func_0C0558(void);
extern void func_027BF0(void);
extern void func_0278D0(void);
extern void func_027C88(void);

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

void func_0C0070(void)
{
    unsigned int buttons = func_087E78(0x6B10);
    int changed;

    if (buttons & 8) {
        func_0B5E08(0);
        func_0B5E08(7);
        func_01A590(4, 0);
    } else if (buttons & 0x1000) {
        func_0B5E08(0);
        func_0B5E08(7);
        func_0BC868(6);
    } else if (D_002170A0.option == 0 && (buttons & 0x40A0)) {
        {
            D_00216A1C = 1;
            if (buttons & 0x80) {
                func_0B5E08(11);
                Decrease(&D_00217148, 1);
                D_00216A1C = 1;
            } else if (buttons & 0x4020) {
                func_0B5E08(11);
                Increase(&D_00217148, 1);
                D_00216A1C = 1;
            }
        }
    } else if (D_002170A0.option != 0 && (buttons & 0x40A0)) {
        D_00216A1C = 1;
        changed = 1;
        switch (D_002170A0.option) {
        case 2:
            if (D_00217148 == 0) {
                D_0020C62C.settings->signs28[1] = -D_0020C62C.settings->signs28[1];
            } else {
                D_0020C62C.settings->signs30[1] = -D_0020C62C.settings->signs30[1];
            }
            break;
        case 1:
            if (D_00217148 == 0) {
                D_0020C62C.settings->signs28[0] = -D_0020C62C.settings->signs28[0];
            } else {
                D_0020C62C.settings->signs30[0] = -D_0020C62C.settings->signs30[0];
            }
            break;
        case 4:
            D_0020C62C.settings->flag38 = 1 - D_0020C62C.settings->flag38;
            break;
        case 3:
            if (buttons & 0x4020) {
                D_0020C62C.settings->choice24++;
                if (D_0020C62C.settings->choice24 > 2) {
                    D_0020C62C.settings->choice24 = 0;
                }
            } else if (buttons & 0x80) {
                D_0020C62C.settings->choice24--;
                if (D_0020C62C.settings->choice24 < 0) {
                    D_0020C62C.settings->choice24 = 2;
                }
            }
            break;
        case 5:
            D_0020C62C.settings->flag08 ^= 1;
            break;
        case 6:
            if (D_0020C62C.settings->flag44 != 0) {
                D_0020C62C.settings->flag44 = 0;
            } else {
                D_0020C62C.settings->flag44 = 1;
            }
            break;
        default:
            changed = 0;
            break;
        }
        if (changed) {
            func_0B5E08(11);
        }
    } else {
        func_0B9490(&D_002170A0, buttons);
    }
    D_002170A0.blend = func_0B28A0(D_002150B0);
    func_0C0558();
    func_027BF0();
    func_0278D0();
    func_027C88();
}
