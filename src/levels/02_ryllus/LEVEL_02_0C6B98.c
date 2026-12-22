/* RAC5 role
 * Symbol: func_0C6B98
 * Name: UpdateOptionsPage
 * Kind: inferred
 * Subsystem: Menu / Options
 * Confidence: medium
 * Behavior: Updates an options page: leaves it, moves between its two
 *   columns or changes the selected option.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0C6B98; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0C6B98 */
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

extern struct Page D_002139E0;
extern unsigned char D_0021335C;
extern int D_00213A88;
extern struct {
    struct Settings *settings;
} D_00208C2C;
extern char D_002119F0[];
extern unsigned int func_08E950(int value);
extern int func_0BC930(int sound);
extern void func_01B188(int state, int arg);
extern int func_0C3390(int mode);
extern int func_0BFFB8(struct Page *page, int buttons);
extern unsigned int func_0B93C8(void *blend);
extern void func_0C7080(void);
extern void func_0284F8(void);
extern void func_0281D8(void);
extern void func_028590(void);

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

void func_0C6B98(void)
{
    unsigned int buttons = func_08E950(0x6B10);
    int changed;

    if (buttons & 8) {
        func_0BC930(0);
        func_0BC930(7);
        func_01B188(4, 0);
    } else if (buttons & 0x1000) {
        func_0BC930(0);
        func_0BC930(7);
        func_0C3390(6);
    } else if (D_002139E0.option == 0 && (buttons & 0x40A0)) {
        {
            D_0021335C = 1;
            if (buttons & 0x80) {
                func_0BC930(11);
                Decrease(&D_00213A88, 1);
                D_0021335C = 1;
            } else if (buttons & 0x4020) {
                func_0BC930(11);
                Increase(&D_00213A88, 1);
                D_0021335C = 1;
            }
        }
    } else if (D_002139E0.option != 0 && (buttons & 0x40A0)) {
        D_0021335C = 1;
        changed = 1;
        switch (D_002139E0.option) {
        case 2:
            if (D_00213A88 == 0) {
                D_00208C2C.settings->signs28[1] = -D_00208C2C.settings->signs28[1];
            } else {
                D_00208C2C.settings->signs30[1] = -D_00208C2C.settings->signs30[1];
            }
            break;
        case 1:
            if (D_00213A88 == 0) {
                D_00208C2C.settings->signs28[0] = -D_00208C2C.settings->signs28[0];
            } else {
                D_00208C2C.settings->signs30[0] = -D_00208C2C.settings->signs30[0];
            }
            break;
        case 4:
            D_00208C2C.settings->flag38 = 1 - D_00208C2C.settings->flag38;
            break;
        case 3:
            if (buttons & 0x4020) {
                D_00208C2C.settings->choice24++;
                if (D_00208C2C.settings->choice24 > 2) {
                    D_00208C2C.settings->choice24 = 0;
                }
            } else if (buttons & 0x80) {
                D_00208C2C.settings->choice24--;
                if (D_00208C2C.settings->choice24 < 0) {
                    D_00208C2C.settings->choice24 = 2;
                }
            }
            break;
        case 5:
            D_00208C2C.settings->flag08 ^= 1;
            break;
        case 6:
            if (D_00208C2C.settings->flag44 != 0) {
                D_00208C2C.settings->flag44 = 0;
            } else {
                D_00208C2C.settings->flag44 = 1;
            }
            break;
        default:
            changed = 0;
            break;
        }
        if (changed) {
            func_0BC930(11);
        }
    } else {
        func_0BFFB8(&D_002139E0, buttons);
    }
    D_002139E0.blend = func_0B93C8(D_002119F0);
    func_0C7080();
    func_0284F8();
    func_0281D8();
    func_028590();
}
