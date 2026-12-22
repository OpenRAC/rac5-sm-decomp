/* RAC5 role
 * Symbol: func_0C5AA0
 * Name: UpdateOptionsPage
 * Kind: inferred
 * Subsystem: Menu / Options
 * Confidence: medium
 * Behavior: Updates an options page: leaves it, moves between its two
 *   columns or changes the selected option.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0C5AA0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0C5AA0 */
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

extern struct Page D_00217EE0;
extern unsigned char D_0021785C;
extern int D_00217F88;
extern struct {
    struct Settings *settings;
} D_0020D12C;
extern char D_00215EF0[];
extern unsigned int func_08B2B8(int value);
extern int func_0BB828(int sound);
extern void func_01A4A8(int state, int arg);
extern int func_0C2298(int mode);
extern int func_0BEE88(struct Page *page, int buttons);
extern unsigned int func_0B8068(void *blend);
extern void func_0C5F88(void);
extern void func_0279A0(void);
extern void func_027680(void);
extern void func_027A38(void);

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

void func_0C5AA0(void)
{
    unsigned int buttons = func_08B2B8(0x6B10);
    int changed;

    if (buttons & 8) {
        func_0BB828(0);
        func_0BB828(7);
        func_01A4A8(4, 0);
    } else if (buttons & 0x1000) {
        func_0BB828(0);
        func_0BB828(7);
        func_0C2298(6);
    } else if (D_00217EE0.option == 0 && (buttons & 0x40A0)) {
        {
            D_0021785C = 1;
            if (buttons & 0x80) {
                func_0BB828(11);
                Decrease(&D_00217F88, 1);
                D_0021785C = 1;
            } else if (buttons & 0x4020) {
                func_0BB828(11);
                Increase(&D_00217F88, 1);
                D_0021785C = 1;
            }
        }
    } else if (D_00217EE0.option != 0 && (buttons & 0x40A0)) {
        D_0021785C = 1;
        changed = 1;
        switch (D_00217EE0.option) {
        case 2:
            if (D_00217F88 == 0) {
                D_0020D12C.settings->signs28[1] = -D_0020D12C.settings->signs28[1];
            } else {
                D_0020D12C.settings->signs30[1] = -D_0020D12C.settings->signs30[1];
            }
            break;
        case 1:
            if (D_00217F88 == 0) {
                D_0020D12C.settings->signs28[0] = -D_0020D12C.settings->signs28[0];
            } else {
                D_0020D12C.settings->signs30[0] = -D_0020D12C.settings->signs30[0];
            }
            break;
        case 4:
            D_0020D12C.settings->flag38 = 1 - D_0020D12C.settings->flag38;
            break;
        case 3:
            if (buttons & 0x4020) {
                D_0020D12C.settings->choice24++;
                if (D_0020D12C.settings->choice24 > 2) {
                    D_0020D12C.settings->choice24 = 0;
                }
            } else if (buttons & 0x80) {
                D_0020D12C.settings->choice24--;
                if (D_0020D12C.settings->choice24 < 0) {
                    D_0020D12C.settings->choice24 = 2;
                }
            }
            break;
        case 5:
            D_0020D12C.settings->flag08 ^= 1;
            break;
        case 6:
            if (D_0020D12C.settings->flag44 != 0) {
                D_0020D12C.settings->flag44 = 0;
            } else {
                D_0020D12C.settings->flag44 = 1;
            }
            break;
        default:
            changed = 0;
            break;
        }
        if (changed) {
            func_0BB828(11);
        }
    } else {
        func_0BEE88(&D_00217EE0, buttons);
    }
    D_00217EE0.blend = func_0B8068(D_00215EF0);
    func_0C5F88();
    func_0279A0();
    func_027680();
    func_027A38();
}
