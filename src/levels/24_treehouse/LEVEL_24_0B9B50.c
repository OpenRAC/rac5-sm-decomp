/* RAC5 role
 * Symbol: func_0B9B50
 * Name: UpdateOptionsPage
 * Kind: inferred
 * Subsystem: Menu / Options
 * Confidence: medium
 * Behavior: Updates an options page: leaves it, moves between its two
 *   columns or changes the selected option.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0B9B50; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0B9B50 */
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

extern struct Page D_001CF6A0;
extern unsigned char D_001CF01C;
extern int D_001CF748;
extern struct {
    struct Settings *settings;
} D_001C4C2C;
extern char D_001CD6B0[];
extern unsigned int func_0812C0(int value);
extern int func_0AF8B0(int sound);
extern void func_018E18(int state, int arg);
extern int func_0B6348(int mode);
extern int func_0B2F38(struct Page *page, int buttons);
extern unsigned int func_0AC330(void *blend);
extern void func_0BA038(void);
extern void func_025640(void);
extern void func_025320(void);
extern void func_0256D8(void);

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

void func_0B9B50(void)
{
    unsigned int buttons = func_0812C0(0x6B10);
    int changed;

    if (buttons & 8) {
        func_0AF8B0(0);
        func_0AF8B0(7);
        func_018E18(4, 0);
    } else if (buttons & 0x1000) {
        func_0AF8B0(0);
        func_0AF8B0(7);
        func_0B6348(6);
    } else if (D_001CF6A0.option == 0 && (buttons & 0x40A0)) {
        {
            D_001CF01C = 1;
            if (buttons & 0x80) {
                func_0AF8B0(11);
                Decrease(&D_001CF748, 1);
                D_001CF01C = 1;
            } else if (buttons & 0x4020) {
                func_0AF8B0(11);
                Increase(&D_001CF748, 1);
                D_001CF01C = 1;
            }
        }
    } else if (D_001CF6A0.option != 0 && (buttons & 0x40A0)) {
        D_001CF01C = 1;
        changed = 1;
        switch (D_001CF6A0.option) {
        case 2:
            if (D_001CF748 == 0) {
                D_001C4C2C.settings->signs28[1] = -D_001C4C2C.settings->signs28[1];
            } else {
                D_001C4C2C.settings->signs30[1] = -D_001C4C2C.settings->signs30[1];
            }
            break;
        case 1:
            if (D_001CF748 == 0) {
                D_001C4C2C.settings->signs28[0] = -D_001C4C2C.settings->signs28[0];
            } else {
                D_001C4C2C.settings->signs30[0] = -D_001C4C2C.settings->signs30[0];
            }
            break;
        case 4:
            D_001C4C2C.settings->flag38 = 1 - D_001C4C2C.settings->flag38;
            break;
        case 3:
            if (buttons & 0x4020) {
                D_001C4C2C.settings->choice24++;
                if (D_001C4C2C.settings->choice24 > 2) {
                    D_001C4C2C.settings->choice24 = 0;
                }
            } else if (buttons & 0x80) {
                D_001C4C2C.settings->choice24--;
                if (D_001C4C2C.settings->choice24 < 0) {
                    D_001C4C2C.settings->choice24 = 2;
                }
            }
            break;
        case 5:
            D_001C4C2C.settings->flag08 ^= 1;
            break;
        case 6:
            if (D_001C4C2C.settings->flag44 != 0) {
                D_001C4C2C.settings->flag44 = 0;
            } else {
                D_001C4C2C.settings->flag44 = 1;
            }
            break;
        default:
            changed = 0;
            break;
        }
        if (changed) {
            func_0AF8B0(11);
        }
    } else {
        func_0B2F38(&D_001CF6A0, buttons);
    }
    D_001CF6A0.blend = func_0AC330(D_001CD6B0);
    func_0BA038();
    func_025640();
    func_025320();
    func_0256D8();
}
