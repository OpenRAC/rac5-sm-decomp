/* RAC5 role
 * Symbol: func_0C0288
 * Name: UpdateOptionsPage
 * Kind: inferred
 * Subsystem: Menu / Options
 * Confidence: medium
 * Behavior: Updates an options page: leaves it, moves between its two
 *   columns or changes the selected option.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0C0288; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0C0288 */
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

extern struct Page D_001FEA20;
extern unsigned char D_001FE39C;
extern int D_001FEAC8;
extern struct {
    struct Settings *settings;
} D_001F3FAC;
extern char D_001FCA30[];
extern unsigned int func_088020(int value);
extern int func_0B6020(int sound);
extern void func_01A828(int state, int arg);
extern int func_0BCA80(int mode);
extern int func_0B96A8(struct Page *page, int buttons);
extern unsigned int func_0B2AB8(void *blend);
extern void func_0C0770(void);
extern void func_027D10(void);
extern void func_0279F0(void);
extern void func_027DA8(void);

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

void func_0C0288(void)
{
    unsigned int buttons = func_088020(0x6B10);
    int changed;

    if (buttons & 8) {
        func_0B6020(0);
        func_0B6020(7);
        func_01A828(4, 0);
    } else if (buttons & 0x1000) {
        func_0B6020(0);
        func_0B6020(7);
        func_0BCA80(6);
    } else if (D_001FEA20.option == 0 && (buttons & 0x40A0)) {
        {
            D_001FE39C = 1;
            if (buttons & 0x80) {
                func_0B6020(11);
                Decrease(&D_001FEAC8, 1);
                D_001FE39C = 1;
            } else if (buttons & 0x4020) {
                func_0B6020(11);
                Increase(&D_001FEAC8, 1);
                D_001FE39C = 1;
            }
        }
    } else if (D_001FEA20.option != 0 && (buttons & 0x40A0)) {
        D_001FE39C = 1;
        changed = 1;
        switch (D_001FEA20.option) {
        case 2:
            if (D_001FEAC8 == 0) {
                D_001F3FAC.settings->signs28[1] = -D_001F3FAC.settings->signs28[1];
            } else {
                D_001F3FAC.settings->signs30[1] = -D_001F3FAC.settings->signs30[1];
            }
            break;
        case 1:
            if (D_001FEAC8 == 0) {
                D_001F3FAC.settings->signs28[0] = -D_001F3FAC.settings->signs28[0];
            } else {
                D_001F3FAC.settings->signs30[0] = -D_001F3FAC.settings->signs30[0];
            }
            break;
        case 4:
            D_001F3FAC.settings->flag38 = 1 - D_001F3FAC.settings->flag38;
            break;
        case 3:
            if (buttons & 0x4020) {
                D_001F3FAC.settings->choice24++;
                if (D_001F3FAC.settings->choice24 > 2) {
                    D_001F3FAC.settings->choice24 = 0;
                }
            } else if (buttons & 0x80) {
                D_001F3FAC.settings->choice24--;
                if (D_001F3FAC.settings->choice24 < 0) {
                    D_001F3FAC.settings->choice24 = 2;
                }
            }
            break;
        case 5:
            D_001F3FAC.settings->flag08 ^= 1;
            break;
        case 6:
            if (D_001F3FAC.settings->flag44 != 0) {
                D_001F3FAC.settings->flag44 = 0;
            } else {
                D_001F3FAC.settings->flag44 = 1;
            }
            break;
        default:
            changed = 0;
            break;
        }
        if (changed) {
            func_0B6020(11);
        }
    } else {
        func_0B96A8(&D_001FEA20, buttons);
    }
    D_001FEA20.blend = func_0B2AB8(D_001FCA30);
    func_0C0770();
    func_027D10();
    func_0279F0();
    func_027DA8();
}
