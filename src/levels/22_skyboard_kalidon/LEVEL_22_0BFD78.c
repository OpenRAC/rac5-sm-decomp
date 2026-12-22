/* RAC5 role
 * Symbol: func_0BFD78
 * Name: UpdateSelectedItemRequest
 * Kind: inferred
 * Subsystem: Menu / Item selection
 * Confidence: medium
 * Behavior: Stores the word that the selected item holds for the current
 *   mode, and records whether the global word at +0x1C68 covers it. Then reads
 *   two words for the value 0x6B10: one bit group sets the state to 3, a
 *   confirmed and covered request plays a sound and sets the mode to 1, and
 *   anything else goes to func_0C7CD8.
 * Evidence: The comparison resembles a price check against a balance, but
 *   the meaning of +0x1C68 is not confirmed. func_0A4570 plays a global sound
 *   by index. The accepted caller passes the selected record, which this
 *   function does not read.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0BFD78; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0BFD78 */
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

extern State0D1838 D_002826D8;
extern Cfg0D1838 *D_0015332C;
extern unsigned int D_00163964;
extern unsigned char D_00163960;
extern unsigned char D_00163968;
extern int D_0016395C;
extern int D_00163A7C;

int func_0C7760(int *set);
char *func_01F4A8(unsigned int a0, int a1);
unsigned int func_079438(int value);
int func_0793E0(int a0);
int func_0C8BA8(char *object);
int func_0A4570(int index);
void func_0C7CD8(State0D1838 *s, int x, int flags);

void func_0BFD78(void *unused)
{
    Item0D1838 *it;
    int flags;
    int x;
    int r;

    it = (Item0D1838 *)func_0C7760((int *)&D_002826D8);
    if (it != 0) {
        if (func_01F4A8(it->w_24, -1) != 0) {
            switch ((unsigned int)D_002826D8.w_14) {
            case 0:
                D_00163964 = it->w_34;
                break;
            case 1:
                D_00163964 = it->w_38;
                break;
            case 2:
                D_00163964 = it->w_3C;
                break;
            default:
                D_00163964 = 0;
                break;
            }
        }
    }
    if (D_0015332C->w_1C68 >= D_00163964 && D_00163968 != 0) {
        D_00163960 = 1;
    } else {
        D_00163960 = 0;
    }
    flags = func_079438(0x6B10);
    x = func_0793E0(0x6B10);
    if (flags & 0x1008) {
        D_0016395C = 3;
        return;
    }
    r = func_0C8BA8((char *)&D_002826D8);
    if (r == 1 && (flags & 0x4000) && D_00163960 != 0) {
        func_0A4570(1);
        D_00163A7C = r;
        return;
    }
    func_0C7CD8(&D_002826D8, x, flags);
}
