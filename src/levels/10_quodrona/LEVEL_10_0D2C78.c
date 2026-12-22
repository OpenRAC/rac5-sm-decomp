/* RAC5 role
 * Symbol: func_0D2C78
 * Name: UpdateSelectedItemRequest
 * Kind: inferred
 * Subsystem: Menu / Item selection
 * Confidence: medium
 * Behavior: Stores the word that the selected item holds for the current
 *   mode, and records whether the global word at +0x1C68 covers it. Then reads
 *   two words for the value 0x6B10: one bit group sets the state to 3, a
 *   confirmed and covered request plays a sound and sets the mode to 1, and
 *   anything else goes to func_0DABD8.
 * Evidence: The comparison resembles a price check against a balance, but
 *   the meaning of +0x1C68 is not confirmed. func_0B71F8 plays a global sound
 *   by index. The accepted caller passes the selected record, which this
 *   function does not read.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0D2C78; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0D2C78 */
typedef struct State0D1838 {
    char pad_00[0x14];
    int w_14;
} State0D1838;

typedef struct Item0D1838 {
    char pad_00[0x24];
    int w_24;
    char pad_28[0x34 - 0x28];
    unsigned int w_34;
    unsigned int w_38;
    unsigned int w_3C;
} Item0D1838;

typedef struct Cfg0D1838 {
    char pad_00[0x1C68];
    unsigned int w_1C68;
} Cfg0D1838;

extern State0D1838 D_00335F18;
extern Cfg0D1838 *D_001FCFAC;
extern unsigned int D_0020D5E4;
extern unsigned char D_0020D5E0;
extern unsigned char D_0020D5E8;
extern int D_0020D5DC;
extern int D_0020D6FC;

int func_0DA660(int *set);
char *func_023FD8(unsigned int a0, int a1);
unsigned int func_088388(int value);
int func_088330(int a0);
int func_0DBAA8(char *object);
int func_0B71F8(int index);
void func_0DABD8(State0D1838 *s, int x, int flags);

void func_0D2C78(void *unused)
{
    Item0D1838 *it;
    int flags;
    int x;
    int r;

    it = (Item0D1838 *)func_0DA660((int *)&D_00335F18);
    if (it != 0) {
        if (func_023FD8(it->w_24, -1) != 0) {
            switch ((unsigned int)D_00335F18.w_14) {
            case 0:
                D_0020D5E4 = it->w_34;
                break;
            case 1:
                D_0020D5E4 = it->w_38;
                break;
            case 2:
                D_0020D5E4 = it->w_3C;
                break;
            default:
                D_0020D5E4 = 0;
                break;
            }
        }
    }
    if (D_001FCFAC->w_1C68 >= D_0020D5E4 && D_0020D5E8 != 0) {
        D_0020D5E0 = 1;
    } else {
        D_0020D5E0 = 0;
    }
    flags = func_088388(0x6B10);
    x = func_088330(0x6B10);
    if (flags & 0x1008) {
        D_0020D5DC = 3;
        return;
    }
    r = func_0DBAA8((char *)&D_00335F18);
    if (r == 1 && (flags & 0x4000) && D_0020D5E0 != 0) {
        func_0B71F8(1);
        D_0020D6FC = r;
        return;
    }
    func_0DABD8(&D_00335F18, x, flags);
}
