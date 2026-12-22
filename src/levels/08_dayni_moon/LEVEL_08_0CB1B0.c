/* RAC5 role
 * Symbol: func_0CB1B0
 * Name: UpdateOptionsPage
 * Kind: inferred
 * Subsystem: Menu / Options
 * Confidence: medium
 * Behavior: Updates an options page: leaves it, moves between its two
 *   columns or changes the selected option.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0CB1B0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0CB1B0 */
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

extern struct Page D_002478E0;
extern unsigned char D_0024725C;
extern int D_00247988;
extern struct {
    struct Settings *settings;
} D_0023CB2C;
extern char D_002458F0[];
extern unsigned int func_090070(int value);
extern int func_0C0F10(int sound);
extern void func_01B1A0(int state, int arg);
extern int func_0C79A8(int mode);
extern int func_0C4598(struct Page *page, int buttons);
extern unsigned int func_0BD750(void *blend);
extern void func_0CB698(void);
extern void func_028338(void);
extern void func_028018(void);
extern void func_0283D0(void);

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

void func_0CB1B0(void)
{
    unsigned int buttons = func_090070(0x6B10);
    int changed;

    if (buttons & 8) {
        func_0C0F10(0);
        func_0C0F10(7);
        func_01B1A0(4, 0);
    } else if (buttons & 0x1000) {
        func_0C0F10(0);
        func_0C0F10(7);
        func_0C79A8(6);
    } else if (D_002478E0.option == 0 && (buttons & 0x40A0)) {
        {
            D_0024725C = 1;
            if (buttons & 0x80) {
                func_0C0F10(11);
                Decrease(&D_00247988, 1);
                D_0024725C = 1;
            } else if (buttons & 0x4020) {
                func_0C0F10(11);
                Increase(&D_00247988, 1);
                D_0024725C = 1;
            }
        }
    } else if (D_002478E0.option != 0 && (buttons & 0x40A0)) {
        D_0024725C = 1;
        changed = 1;
        switch (D_002478E0.option) {
        case 2:
            if (D_00247988 == 0) {
                D_0023CB2C.settings->signs28[1] = -D_0023CB2C.settings->signs28[1];
            } else {
                D_0023CB2C.settings->signs30[1] = -D_0023CB2C.settings->signs30[1];
            }
            break;
        case 1:
            if (D_00247988 == 0) {
                D_0023CB2C.settings->signs28[0] = -D_0023CB2C.settings->signs28[0];
            } else {
                D_0023CB2C.settings->signs30[0] = -D_0023CB2C.settings->signs30[0];
            }
            break;
        case 4:
            D_0023CB2C.settings->flag38 = 1 - D_0023CB2C.settings->flag38;
            break;
        case 3:
            if (buttons & 0x4020) {
                D_0023CB2C.settings->choice24++;
                if (D_0023CB2C.settings->choice24 > 2) {
                    D_0023CB2C.settings->choice24 = 0;
                }
            } else if (buttons & 0x80) {
                D_0023CB2C.settings->choice24--;
                if (D_0023CB2C.settings->choice24 < 0) {
                    D_0023CB2C.settings->choice24 = 2;
                }
            }
            break;
        case 5:
            D_0023CB2C.settings->flag08 ^= 1;
            break;
        case 6:
            if (D_0023CB2C.settings->flag44 != 0) {
                D_0023CB2C.settings->flag44 = 0;
            } else {
                D_0023CB2C.settings->flag44 = 1;
            }
            break;
        default:
            changed = 0;
            break;
        }
        if (changed) {
            func_0C0F10(11);
        }
    } else {
        func_0C4598(&D_002478E0, buttons);
    }
    D_002478E0.blend = func_0BD750(D_002458F0);
    func_0CB698();
    func_028338();
    func_028018();
    func_0283D0();
}
