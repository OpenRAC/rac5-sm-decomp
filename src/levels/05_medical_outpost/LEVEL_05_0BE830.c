/* RAC5 role
 * Symbol: func_0BE830
 * Name: UpdateOptionsPage
 * Kind: inferred
 * Subsystem: Menu / Options
 * Confidence: medium
 * Behavior: Updates an options page: leaves it, moves between its two
 *   columns or changes the selected option.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0BE830; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0BE830 */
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

extern struct Page D_001EDDA0;
extern unsigned char D_001ED71C;
extern int D_001EDE48;
extern struct {
    struct Settings *settings;
} D_001E332C;
extern char D_001EBDB0[];
extern unsigned int func_085978(int value);
extern int func_0B45C8(int sound);
extern void func_019DC0(int state, int arg);
extern int func_0BB028(int mode);
extern int func_0B7C50(struct Page *page, int buttons);
extern unsigned int func_0B1078(void *blend);
extern void func_0BED18(void);
extern void func_026B50(void);
extern void func_026830(void);
extern void func_026BE8(void);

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

void func_0BE830(void)
{
    unsigned int buttons = func_085978(0x6B10);
    int changed;

    if (buttons & 8) {
        func_0B45C8(0);
        func_0B45C8(7);
        func_019DC0(4, 0);
    } else if (buttons & 0x1000) {
        func_0B45C8(0);
        func_0B45C8(7);
        func_0BB028(6);
    } else if (D_001EDDA0.option == 0 && (buttons & 0x40A0)) {
        {
            D_001ED71C = 1;
            if (buttons & 0x80) {
                func_0B45C8(11);
                Decrease(&D_001EDE48, 1);
                D_001ED71C = 1;
            } else if (buttons & 0x4020) {
                func_0B45C8(11);
                Increase(&D_001EDE48, 1);
                D_001ED71C = 1;
            }
        }
    } else if (D_001EDDA0.option != 0 && (buttons & 0x40A0)) {
        D_001ED71C = 1;
        changed = 1;
        switch (D_001EDDA0.option) {
        case 2:
            if (D_001EDE48 == 0) {
                D_001E332C.settings->signs28[1] = -D_001E332C.settings->signs28[1];
            } else {
                D_001E332C.settings->signs30[1] = -D_001E332C.settings->signs30[1];
            }
            break;
        case 1:
            if (D_001EDE48 == 0) {
                D_001E332C.settings->signs28[0] = -D_001E332C.settings->signs28[0];
            } else {
                D_001E332C.settings->signs30[0] = -D_001E332C.settings->signs30[0];
            }
            break;
        case 4:
            D_001E332C.settings->flag38 = 1 - D_001E332C.settings->flag38;
            break;
        case 3:
            if (buttons & 0x4020) {
                D_001E332C.settings->choice24++;
                if (D_001E332C.settings->choice24 > 2) {
                    D_001E332C.settings->choice24 = 0;
                }
            } else if (buttons & 0x80) {
                D_001E332C.settings->choice24--;
                if (D_001E332C.settings->choice24 < 0) {
                    D_001E332C.settings->choice24 = 2;
                }
            }
            break;
        case 5:
            D_001E332C.settings->flag08 ^= 1;
            break;
        case 6:
            if (D_001E332C.settings->flag44 != 0) {
                D_001E332C.settings->flag44 = 0;
            } else {
                D_001E332C.settings->flag44 = 1;
            }
            break;
        default:
            changed = 0;
            break;
        }
        if (changed) {
            func_0B45C8(11);
        }
    } else {
        func_0B7C50(&D_001EDDA0, buttons);
    }
    D_001EDDA0.blend = func_0B1078(D_001EBDB0);
    func_0BED18();
    func_026B50();
    func_026830();
    func_026BE8();
}
