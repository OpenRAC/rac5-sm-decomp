/* RAC5 role
 * Symbol: func_0B7028
 * Name: UpdateOptionsPage
 * Kind: inferred
 * Subsystem: Menu / Options
 * Confidence: medium
 * Behavior: Updates an options page: leaves it, moves between its two
 *   columns or changes the selected option.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0B7028; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0B7028 */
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

extern struct Page D_001D1E20;
extern unsigned char D_001D179C;
extern int D_001D1EC8;
extern struct {
    struct Settings *settings;
} D_001C73AC;
extern char D_001CFE30[];
extern unsigned int func_07DEE0(int value);
extern int func_0ACDE8(int sound);
extern void func_019338(int state, int arg);
extern int func_0B3820(int mode);
extern int func_0B0440(struct Page *page, int buttons);
extern unsigned int func_0A9898(void *blend);
extern void func_0B7510(void);
extern void func_025A68(void);
extern void func_025748(void);
extern void func_025B00(void);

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

void func_0B7028(void)
{
    unsigned int buttons = func_07DEE0(0x6B10);
    int changed;

    if (buttons & 8) {
        func_0ACDE8(0);
        func_0ACDE8(7);
        func_019338(4, 0);
    } else if (buttons & 0x1000) {
        func_0ACDE8(0);
        func_0ACDE8(7);
        func_0B3820(6);
    } else if (D_001D1E20.option == 0 && (buttons & 0x40A0)) {
        {
            D_001D179C = 1;
            if (buttons & 0x80) {
                func_0ACDE8(11);
                Decrease(&D_001D1EC8, 1);
                D_001D179C = 1;
            } else if (buttons & 0x4020) {
                func_0ACDE8(11);
                Increase(&D_001D1EC8, 1);
                D_001D179C = 1;
            }
        }
    } else if (D_001D1E20.option != 0 && (buttons & 0x40A0)) {
        D_001D179C = 1;
        changed = 1;
        switch (D_001D1E20.option) {
        case 2:
            if (D_001D1EC8 == 0) {
                D_001C73AC.settings->signs28[1] = -D_001C73AC.settings->signs28[1];
            } else {
                D_001C73AC.settings->signs30[1] = -D_001C73AC.settings->signs30[1];
            }
            break;
        case 1:
            if (D_001D1EC8 == 0) {
                D_001C73AC.settings->signs28[0] = -D_001C73AC.settings->signs28[0];
            } else {
                D_001C73AC.settings->signs30[0] = -D_001C73AC.settings->signs30[0];
            }
            break;
        case 4:
            D_001C73AC.settings->flag38 = 1 - D_001C73AC.settings->flag38;
            break;
        case 3:
            if (buttons & 0x4020) {
                D_001C73AC.settings->choice24++;
                if (D_001C73AC.settings->choice24 > 2) {
                    D_001C73AC.settings->choice24 = 0;
                }
            } else if (buttons & 0x80) {
                D_001C73AC.settings->choice24--;
                if (D_001C73AC.settings->choice24 < 0) {
                    D_001C73AC.settings->choice24 = 2;
                }
            }
            break;
        case 5:
            D_001C73AC.settings->flag08 ^= 1;
            break;
        case 6:
            if (D_001C73AC.settings->flag44 != 0) {
                D_001C73AC.settings->flag44 = 0;
            } else {
                D_001C73AC.settings->flag44 = 1;
            }
            break;
        default:
            changed = 0;
            break;
        }
        if (changed) {
            func_0ACDE8(11);
        }
    } else {
        func_0B0440(&D_001D1E20, buttons);
    }
    D_001D1E20.blend = func_0A9898(D_001CFE30);
    func_0B7510();
    func_025A68();
    func_025748();
    func_025B00();
}
