/* RAC5 role
 * Symbol: func_0B1E78
 * Name: UpdateSelectedItemRequest
 * Kind: inferred
 * Subsystem: Menu / Item selection
 * Confidence: medium
 * Behavior: Stores the word that the selected item holds for the current
 *   mode, and records whether the global word at +0x1C68 covers it. Then reads
 *   two words for the value 0x6B10: one bit group sets the state to 3, a
 *   confirmed and covered request plays a sound and sets the mode to 1, and
 *   anything else goes to func_0B9DD8.
 * Evidence: The comparison resembles a price check against a balance, but
 *   the meaning of +0x1C68 is not confirmed. func_096530 plays a global sound
 *   by index. The accepted caller passes the selected record, which this
 *   function does not read.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x0B1E78; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x0B1E78 */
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

extern State0D1838 D_00244358;
extern Cfg0D1838 *D_00148C2C;
extern unsigned int D_00159264;
extern unsigned char D_00159260;
extern unsigned char D_00159268;
extern int D_0015925C;
extern int D_0015937C;

int func_0B9860(int *set);
char *func_01E9D8(unsigned int a0, int a1);
unsigned int func_06C700(int value);
int func_06C6A8(int a0);
int func_0BACA8(char *object);
int func_096530(int index);
void func_0B9DD8(State0D1838 *s, int x, int flags);

void func_0B1E78(void *unused)
{
    Item0D1838 *it;
    int flags;
    int x;
    int r;

    it = (Item0D1838 *)func_0B9860((int *)&D_00244358);
    if (it != 0) {
        if (func_01E9D8(it->w_24, -1) != 0) {
            switch ((unsigned int)D_00244358.w_14) {
            case 0:
                D_00159264 = it->w_34;
                break;
            case 1:
                D_00159264 = it->w_38;
                break;
            case 2:
                D_00159264 = it->w_3C;
                break;
            default:
                D_00159264 = 0;
                break;
            }
        }
    }
    if (D_00148C2C->w_1C68 >= D_00159264 && D_00159268 != 0) {
        D_00159260 = 1;
    } else {
        D_00159260 = 0;
    }
    flags = func_06C700(0x6B10);
    x = func_06C6A8(0x6B10);
    if (flags & 0x1008) {
        D_0015925C = 3;
        return;
    }
    r = func_0BACA8((char *)&D_00244358);
    if (r == 1 && (flags & 0x4000) && D_00159260 != 0) {
        func_096530(1);
        D_0015937C = r;
        return;
    }
    func_0B9DD8(&D_00244358, x, flags);
}
