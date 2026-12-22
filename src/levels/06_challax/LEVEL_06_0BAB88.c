/* RAC5 role
 * Symbol: func_0BAB88
 * Name: UpdateOptionsPage
 * Kind: inferred
 * Subsystem: Menu / Options
 * Confidence: medium
 * Behavior: Updates an options page: leaves it, moves between its two
 *   columns or changes the selected option.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0BAB88; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0BAB88 */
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

extern struct Page D_001ED920;
extern unsigned char D_001ED29C;
extern int D_001ED9C8;
extern struct {
    struct Settings *settings;
} D_001E2EAC;
extern char D_001EB930[];
extern unsigned int func_080E98(int value);
extern int func_0B0848(int sound);
extern void func_019028(int state, int arg);
extern int func_0B7380(int mode);
extern int func_0B3FA8(struct Page *page, int buttons);
extern unsigned int func_0AD2F8(void *blend);
extern void func_0BB070(void);
extern void func_0262C0(void);
extern void func_025FA0(void);
extern void func_026358(void);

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

void func_0BAB88(void)
{
    unsigned int buttons = func_080E98(0x6B10);
    int changed;

    if (buttons & 8) {
        func_0B0848(0);
        func_0B0848(7);
        func_019028(4, 0);
    } else if (buttons & 0x1000) {
        func_0B0848(0);
        func_0B0848(7);
        func_0B7380(6);
    } else if (D_001ED920.option == 0 && (buttons & 0x40A0)) {
        {
            D_001ED29C = 1;
            if (buttons & 0x80) {
                func_0B0848(11);
                Decrease(&D_001ED9C8, 1);
                D_001ED29C = 1;
            } else if (buttons & 0x4020) {
                func_0B0848(11);
                Increase(&D_001ED9C8, 1);
                D_001ED29C = 1;
            }
        }
    } else if (D_001ED920.option != 0 && (buttons & 0x40A0)) {
        D_001ED29C = 1;
        changed = 1;
        switch (D_001ED920.option) {
        case 2:
            if (D_001ED9C8 == 0) {
                D_001E2EAC.settings->signs28[1] = -D_001E2EAC.settings->signs28[1];
            } else {
                D_001E2EAC.settings->signs30[1] = -D_001E2EAC.settings->signs30[1];
            }
            break;
        case 1:
            if (D_001ED9C8 == 0) {
                D_001E2EAC.settings->signs28[0] = -D_001E2EAC.settings->signs28[0];
            } else {
                D_001E2EAC.settings->signs30[0] = -D_001E2EAC.settings->signs30[0];
            }
            break;
        case 4:
            D_001E2EAC.settings->flag38 = 1 - D_001E2EAC.settings->flag38;
            break;
        case 3:
            if (buttons & 0x4020) {
                D_001E2EAC.settings->choice24++;
                if (D_001E2EAC.settings->choice24 > 2) {
                    D_001E2EAC.settings->choice24 = 0;
                }
            } else if (buttons & 0x80) {
                D_001E2EAC.settings->choice24--;
                if (D_001E2EAC.settings->choice24 < 0) {
                    D_001E2EAC.settings->choice24 = 2;
                }
            }
            break;
        case 5:
            D_001E2EAC.settings->flag08 ^= 1;
            break;
        case 6:
            if (D_001E2EAC.settings->flag44 != 0) {
                D_001E2EAC.settings->flag44 = 0;
            } else {
                D_001E2EAC.settings->flag44 = 1;
            }
            break;
        default:
            changed = 0;
            break;
        }
        if (changed) {
            func_0B0848(11);
        }
    } else {
        func_0B3FA8(&D_001ED920, buttons);
    }
    D_001ED920.blend = func_0AD2F8(D_001EB930);
    func_0BB070();
    func_0262C0();
    func_025FA0();
    func_026358();
}
