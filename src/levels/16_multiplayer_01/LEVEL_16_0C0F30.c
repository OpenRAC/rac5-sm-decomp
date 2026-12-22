/* RAC5 role
 * Symbol: func_0C0F30
 * Name: UpdateSelectedItemRequest
 * Kind: inferred
 * Subsystem: Menu / Item selection
 * Confidence: medium
 * Behavior: Stores the word that the selected item holds for the current
 *   mode, and records whether the global word at +0x1C68 covers it. Then reads
 *   two words for the value 0x6B10: one bit group sets the state to 3, a
 *   confirmed and covered request plays a sound and sets the mode to 1, and
 *   anything else goes to func_0C8E90.
 * Evidence: The comparison resembles a price check against a balance, but
 *   the meaning of +0x1C68 is not confirmed. func_0A50B0 plays a global sound
 *   by index. The accepted caller passes the selected record, which this
 *   function does not read.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0C0F30; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0C0F30 */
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

extern State0D1838 D_0027AB98;
extern Cfg0D1838 *D_001A1AB4;
extern unsigned int D_001B2494;
extern unsigned char D_001B2490;
extern unsigned char D_001B2498;
extern int D_001B248C;
extern int D_001B25AC;

int func_0C8918(int *set);
char *func_022110(unsigned int a0, int a1);
unsigned int func_0795B8(int value);
int func_079508(int a0);
int func_0C9D60(char *object);
int func_0A50B0(int index);
void func_0C8E90(State0D1838 *s, int x, int flags);

void func_0C0F30(void *unused)
{
    Item0D1838 *it;
    int flags;
    int x;
    int r;

    it = (Item0D1838 *)func_0C8918((int *)&D_0027AB98);
    if (it != 0) {
        if (func_022110(it->w_24, -1) != 0) {
            switch ((unsigned int)D_0027AB98.w_14) {
            case 0:
                D_001B2494 = it->w_34;
                break;
            case 1:
                D_001B2494 = it->w_38;
                break;
            case 2:
                D_001B2494 = it->w_3C;
                break;
            default:
                D_001B2494 = 0;
                break;
            }
        }
    }
    if (D_001A1AB4->w_1C68 >= D_001B2494 && D_001B2498 != 0) {
        D_001B2490 = 1;
    } else {
        D_001B2490 = 0;
    }
    flags = func_0795B8(0x6B10);
    x = func_079508(0x6B10);
    if (flags & 0x1008) {
        D_001B248C = 3;
        return;
    }
    r = func_0C9D60((char *)&D_0027AB98);
    if (r == 1 && (flags & 0x4000) && D_001B2490 != 0) {
        func_0A50B0(1);
        D_001B25AC = r;
        return;
    }
    func_0C8E90(&D_0027AB98, x, flags);
}
