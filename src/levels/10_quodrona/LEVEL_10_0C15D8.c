/* RAC5 role
 * Symbol: func_0C15D8
 * Name: UpdateOptionsPage
 * Kind: inferred
 * Subsystem: Menu / Options
 * Confidence: medium
 * Behavior: Updates an options page: leaves it, moves between its two
 *   columns or changes the selected option.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0C15D8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0C15D8 */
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

extern struct Page D_00207A20;
extern unsigned char D_0020739C;
extern int D_00207AC8;
extern struct {
    struct Settings *settings;
} D_001FCFAC;
extern char D_00205A30[];
extern unsigned int func_088388(int value);
extern int func_0B71F8(int sound);
extern void func_019EA8(int state, int arg);
extern int func_0BDDD0(int mode);
extern int func_0BA9F0(struct Page *page, int buttons);
extern unsigned int func_0B3C90(void *blend);
extern void func_0C1AC0(void);
extern void func_0275F0(void);
extern void func_0272D0(void);
extern void func_027688(void);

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

void func_0C15D8(void)
{
    unsigned int buttons = func_088388(0x6B10);
    int changed;

    if (buttons & 8) {
        func_0B71F8(0);
        func_0B71F8(7);
        func_019EA8(4, 0);
    } else if (buttons & 0x1000) {
        func_0B71F8(0);
        func_0B71F8(7);
        func_0BDDD0(6);
    } else if (D_00207A20.option == 0 && (buttons & 0x40A0)) {
        {
            D_0020739C = 1;
            if (buttons & 0x80) {
                func_0B71F8(11);
                Decrease(&D_00207AC8, 1);
                D_0020739C = 1;
            } else if (buttons & 0x4020) {
                func_0B71F8(11);
                Increase(&D_00207AC8, 1);
                D_0020739C = 1;
            }
        }
    } else if (D_00207A20.option != 0 && (buttons & 0x40A0)) {
        D_0020739C = 1;
        changed = 1;
        switch (D_00207A20.option) {
        case 2:
            if (D_00207AC8 == 0) {
                D_001FCFAC.settings->signs28[1] = -D_001FCFAC.settings->signs28[1];
            } else {
                D_001FCFAC.settings->signs30[1] = -D_001FCFAC.settings->signs30[1];
            }
            break;
        case 1:
            if (D_00207AC8 == 0) {
                D_001FCFAC.settings->signs28[0] = -D_001FCFAC.settings->signs28[0];
            } else {
                D_001FCFAC.settings->signs30[0] = -D_001FCFAC.settings->signs30[0];
            }
            break;
        case 4:
            D_001FCFAC.settings->flag38 = 1 - D_001FCFAC.settings->flag38;
            break;
        case 3:
            if (buttons & 0x4020) {
                D_001FCFAC.settings->choice24++;
                if (D_001FCFAC.settings->choice24 > 2) {
                    D_001FCFAC.settings->choice24 = 0;
                }
            } else if (buttons & 0x80) {
                D_001FCFAC.settings->choice24--;
                if (D_001FCFAC.settings->choice24 < 0) {
                    D_001FCFAC.settings->choice24 = 2;
                }
            }
            break;
        case 5:
            D_001FCFAC.settings->flag08 ^= 1;
            break;
        case 6:
            if (D_001FCFAC.settings->flag44 != 0) {
                D_001FCFAC.settings->flag44 = 0;
            } else {
                D_001FCFAC.settings->flag44 = 1;
            }
            break;
        default:
            changed = 0;
            break;
        }
        if (changed) {
            func_0B71F8(11);
        }
    } else {
        func_0BA9F0(&D_00207A20, buttons);
    }
    D_00207A20.blend = func_0B3C90(D_00205A30);
    func_0C1AC0();
    func_0275F0();
    func_0272D0();
    func_027688();
}
