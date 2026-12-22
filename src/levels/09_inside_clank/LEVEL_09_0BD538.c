/* RAC5 role
 * Symbol: func_0BD538
 * Name: UpdateOptionsPage
 * Kind: inferred
 * Subsystem: Menu / Options
 * Confidence: medium
 * Behavior: Updates an options page: leaves it, moves between its two
 *   columns or changes the selected option.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0BD538; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0BD538 */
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

extern struct Page D_001E8820;
extern unsigned char D_001E819C;
extern int D_001E88C8;
extern struct {
    struct Settings *settings;
} D_001DDDAC;
extern char D_001E6830[];
extern unsigned int func_0849D8(int value);
extern int func_0B32D0(int sound);
extern void func_019C18(int state, int arg);
extern int func_0B9D30(int mode);
extern int func_0B6958(struct Page *page, int buttons);
extern unsigned int func_0AFD68(void *blend);
extern void func_0BDA20(void);
extern void func_026D18(void);
extern void func_0269F8(void);
extern void func_026DB0(void);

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

void func_0BD538(void)
{
    unsigned int buttons = func_0849D8(0x6B10);
    int changed;

    if (buttons & 8) {
        func_0B32D0(0);
        func_0B32D0(7);
        func_019C18(4, 0);
    } else if (buttons & 0x1000) {
        func_0B32D0(0);
        func_0B32D0(7);
        func_0B9D30(6);
    } else if (D_001E8820.option == 0 && (buttons & 0x40A0)) {
        {
            D_001E819C = 1;
            if (buttons & 0x80) {
                func_0B32D0(11);
                Decrease(&D_001E88C8, 1);
                D_001E819C = 1;
            } else if (buttons & 0x4020) {
                func_0B32D0(11);
                Increase(&D_001E88C8, 1);
                D_001E819C = 1;
            }
        }
    } else if (D_001E8820.option != 0 && (buttons & 0x40A0)) {
        D_001E819C = 1;
        changed = 1;
        switch (D_001E8820.option) {
        case 2:
            if (D_001E88C8 == 0) {
                D_001DDDAC.settings->signs28[1] = -D_001DDDAC.settings->signs28[1];
            } else {
                D_001DDDAC.settings->signs30[1] = -D_001DDDAC.settings->signs30[1];
            }
            break;
        case 1:
            if (D_001E88C8 == 0) {
                D_001DDDAC.settings->signs28[0] = -D_001DDDAC.settings->signs28[0];
            } else {
                D_001DDDAC.settings->signs30[0] = -D_001DDDAC.settings->signs30[0];
            }
            break;
        case 4:
            D_001DDDAC.settings->flag38 = 1 - D_001DDDAC.settings->flag38;
            break;
        case 3:
            if (buttons & 0x4020) {
                D_001DDDAC.settings->choice24++;
                if (D_001DDDAC.settings->choice24 > 2) {
                    D_001DDDAC.settings->choice24 = 0;
                }
            } else if (buttons & 0x80) {
                D_001DDDAC.settings->choice24--;
                if (D_001DDDAC.settings->choice24 < 0) {
                    D_001DDDAC.settings->choice24 = 2;
                }
            }
            break;
        case 5:
            D_001DDDAC.settings->flag08 ^= 1;
            break;
        case 6:
            if (D_001DDDAC.settings->flag44 != 0) {
                D_001DDDAC.settings->flag44 = 0;
            } else {
                D_001DDDAC.settings->flag44 = 1;
            }
            break;
        default:
            changed = 0;
            break;
        }
        if (changed) {
            func_0B32D0(11);
        }
    } else {
        func_0B6958(&D_001E8820, buttons);
    }
    D_001E8820.blend = func_0AFD68(D_001E6830);
    func_0BDA20();
    func_026D18();
    func_0269F8();
    func_026DB0();
}
