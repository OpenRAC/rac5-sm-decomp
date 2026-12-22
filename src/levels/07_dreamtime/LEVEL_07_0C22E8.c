/* RAC5 role
 * Symbol: func_0C22E8
 * Name: UpdateOptionsPage
 * Kind: inferred
 * Subsystem: Menu / Options
 * Confidence: medium
 * Behavior: Updates an options page: leaves it, moves between its two
 *   columns or changes the selected option.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0C22E8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0C22E8 */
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

extern struct Page D_00212D20;
extern unsigned char D_0021269C;
extern int D_00212DC8;
extern struct {
    struct Settings *settings;
} D_002082AC;
extern char D_00210D30[];
extern unsigned int func_08A0F0(int value);
extern int func_0B8080(int sound);
extern void func_01AEE8(int state, int arg);
extern int func_0BEAE0(int mode);
extern int func_0BB708(struct Page *page, int buttons);
extern unsigned int func_0B4B18(void *blend);
extern void func_0C27D0(void);
extern void func_028070(void);
extern void func_027D50(void);
extern void func_028108(void);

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

void func_0C22E8(void)
{
    unsigned int buttons = func_08A0F0(0x6B10);
    int changed;

    if (buttons & 8) {
        func_0B8080(0);
        func_0B8080(7);
        func_01AEE8(4, 0);
    } else if (buttons & 0x1000) {
        func_0B8080(0);
        func_0B8080(7);
        func_0BEAE0(6);
    } else if (D_00212D20.option == 0 && (buttons & 0x40A0)) {
        {
            D_0021269C = 1;
            if (buttons & 0x80) {
                func_0B8080(11);
                Decrease(&D_00212DC8, 1);
                D_0021269C = 1;
            } else if (buttons & 0x4020) {
                func_0B8080(11);
                Increase(&D_00212DC8, 1);
                D_0021269C = 1;
            }
        }
    } else if (D_00212D20.option != 0 && (buttons & 0x40A0)) {
        D_0021269C = 1;
        changed = 1;
        switch (D_00212D20.option) {
        case 2:
            if (D_00212DC8 == 0) {
                D_002082AC.settings->signs28[1] = -D_002082AC.settings->signs28[1];
            } else {
                D_002082AC.settings->signs30[1] = -D_002082AC.settings->signs30[1];
            }
            break;
        case 1:
            if (D_00212DC8 == 0) {
                D_002082AC.settings->signs28[0] = -D_002082AC.settings->signs28[0];
            } else {
                D_002082AC.settings->signs30[0] = -D_002082AC.settings->signs30[0];
            }
            break;
        case 4:
            D_002082AC.settings->flag38 = 1 - D_002082AC.settings->flag38;
            break;
        case 3:
            if (buttons & 0x4020) {
                D_002082AC.settings->choice24++;
                if (D_002082AC.settings->choice24 > 2) {
                    D_002082AC.settings->choice24 = 0;
                }
            } else if (buttons & 0x80) {
                D_002082AC.settings->choice24--;
                if (D_002082AC.settings->choice24 < 0) {
                    D_002082AC.settings->choice24 = 2;
                }
            }
            break;
        case 5:
            D_002082AC.settings->flag08 ^= 1;
            break;
        case 6:
            if (D_002082AC.settings->flag44 != 0) {
                D_002082AC.settings->flag44 = 0;
            } else {
                D_002082AC.settings->flag44 = 1;
            }
            break;
        default:
            changed = 0;
            break;
        }
        if (changed) {
            func_0B8080(11);
        }
    } else {
        func_0BB708(&D_00212D20, buttons);
    }
    D_00212D20.blend = func_0B4B18(D_00210D30);
    func_0C27D0();
    func_028070();
    func_027D50();
    func_028108();
}
