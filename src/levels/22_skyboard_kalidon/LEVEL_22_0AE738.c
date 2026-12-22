/* RAC5 role
 * Symbol: func_0AE738
 * Name: UpdateOptionsPage
 * Kind: inferred
 * Subsystem: Menu / Options
 * Confidence: medium
 * Behavior: Updates an options page: leaves it, moves between its two
 *   columns or changes the selected option.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0AE738; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0AE738 */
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

extern struct Page D_0015DDA0;
extern unsigned char D_0015D71C;
extern int D_0015DE48;
extern struct {
    struct Settings *settings;
} D_0015332C;
extern char D_0015BDB0[];
extern unsigned int func_079438(int value);
extern int func_0A4570(int sound);
extern void func_016E40(int state, int arg);
extern int func_0AAF30(int mode);
extern int func_0A7B50(struct Page *page, int buttons);
extern unsigned int func_0A1138(void *blend);
extern void func_0AEC20(void);
extern void func_0226A0(void);
extern void func_022380(void);
extern void func_022738(void);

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

void func_0AE738(void)
{
    unsigned int buttons = func_079438(0x6B10);
    int changed;

    if (buttons & 8) {
        func_0A4570(0);
        func_0A4570(7);
        func_016E40(4, 0);
    } else if (buttons & 0x1000) {
        func_0A4570(0);
        func_0A4570(7);
        func_0AAF30(6);
    } else if (D_0015DDA0.option == 0 && (buttons & 0x40A0)) {
        {
            D_0015D71C = 1;
            if (buttons & 0x80) {
                func_0A4570(11);
                Decrease(&D_0015DE48, 1);
                D_0015D71C = 1;
            } else if (buttons & 0x4020) {
                func_0A4570(11);
                Increase(&D_0015DE48, 1);
                D_0015D71C = 1;
            }
        }
    } else if (D_0015DDA0.option != 0 && (buttons & 0x40A0)) {
        D_0015D71C = 1;
        changed = 1;
        switch (D_0015DDA0.option) {
        case 2:
            if (D_0015DE48 == 0) {
                D_0015332C.settings->signs28[1] = -D_0015332C.settings->signs28[1];
            } else {
                D_0015332C.settings->signs30[1] = -D_0015332C.settings->signs30[1];
            }
            break;
        case 1:
            if (D_0015DE48 == 0) {
                D_0015332C.settings->signs28[0] = -D_0015332C.settings->signs28[0];
            } else {
                D_0015332C.settings->signs30[0] = -D_0015332C.settings->signs30[0];
            }
            break;
        case 4:
            D_0015332C.settings->flag38 = 1 - D_0015332C.settings->flag38;
            break;
        case 3:
            if (buttons & 0x4020) {
                D_0015332C.settings->choice24++;
                if (D_0015332C.settings->choice24 > 2) {
                    D_0015332C.settings->choice24 = 0;
                }
            } else if (buttons & 0x80) {
                D_0015332C.settings->choice24--;
                if (D_0015332C.settings->choice24 < 0) {
                    D_0015332C.settings->choice24 = 2;
                }
            }
            break;
        case 5:
            D_0015332C.settings->flag08 ^= 1;
            break;
        case 6:
            if (D_0015332C.settings->flag44 != 0) {
                D_0015332C.settings->flag44 = 0;
            } else {
                D_0015332C.settings->flag44 = 1;
            }
            break;
        default:
            changed = 0;
            break;
        }
        if (changed) {
            func_0A4570(11);
        }
    } else {
        func_0A7B50(&D_0015DDA0, buttons);
    }
    D_0015DDA0.blend = func_0A1138(D_0015BDB0);
    func_0AEC20();
    func_0226A0();
    func_022380();
    func_022738();
}
