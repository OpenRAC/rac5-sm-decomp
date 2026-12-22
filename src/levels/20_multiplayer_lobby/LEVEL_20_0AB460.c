/* RAC5 role
 * Symbol: func_0AB460
 * Name: UpdateSelectedItemRequest
 * Kind: inferred
 * Subsystem: Menu / Item selection
 * Confidence: medium
 * Behavior: Stores the word that the selected item holds for the current
 *   mode, and records whether the global word at +0x1C68 covers it. Then reads
 *   two words for the value 0x6B10: one bit group sets the state to 3, a
 *   confirmed and covered request plays a sound and sets the mode to 1, and
 *   anything else goes to func_0B33C0.
 * Evidence: The comparison resembles a price check against a balance, but
 *   the meaning of +0x1C68 is not confirmed. func_08F6B0 plays a global sound
 *   by index. The accepted caller passes the selected record, which this
 *   function does not read.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0AB460; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0AB460 */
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

extern State0D1838 D_0019E3D8;
extern Cfg0D1838 *D_00104194;
extern unsigned int D_00114B74;
extern unsigned char D_00114B70;
extern unsigned char D_00114B78;
extern int D_00114B6C;
extern int D_00114C8C;

int func_0B2E48(int *set);
char *func_01EE10(unsigned int a0, int a1);
unsigned int func_067228(int value);
int func_067178(int a0);
int func_0B4290(char *object);
int func_08F6B0(int index);
void func_0B33C0(State0D1838 *s, int x, int flags);

void func_0AB460(void *unused)
{
    Item0D1838 *it;
    int flags;
    int x;
    int r;

    it = (Item0D1838 *)func_0B2E48((int *)&D_0019E3D8);
    if (it != 0) {
        if (func_01EE10(it->w_24, -1) != 0) {
            switch ((unsigned int)D_0019E3D8.w_14) {
            case 0:
                D_00114B74 = it->w_34;
                break;
            case 1:
                D_00114B74 = it->w_38;
                break;
            case 2:
                D_00114B74 = it->w_3C;
                break;
            default:
                D_00114B74 = 0;
                break;
            }
        }
    }
    if (D_00104194->w_1C68 >= D_00114B74 && D_00114B78 != 0) {
        D_00114B70 = 1;
    } else {
        D_00114B70 = 0;
    }
    flags = func_067228(0x6B10);
    x = func_067178(0x6B10);
    if (flags & 0x1008) {
        D_00114B6C = 3;
        return;
    }
    r = func_0B4290((char *)&D_0019E3D8);
    if (r == 1 && (flags & 0x4000) && D_00114B70 != 0) {
        func_08F6B0(1);
        D_00114C8C = r;
        return;
    }
    func_0B33C0(&D_0019E3D8, x, flags);
}
