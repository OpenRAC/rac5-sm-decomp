/* RAC5 role
 * Symbol: func_0CFDE0
 * Name: UpdateSelectedItemRequest
 * Kind: inferred
 * Subsystem: Menu / Item selection
 * Confidence: medium
 * Behavior: Stores the word that the selected item holds for the current
 *   mode, and records whether the global word at +0x1C68 covers it. Then reads
 *   two words for the value 0x6B10: one bit group sets the state to 3, a
 *   confirmed and covered request plays a sound and sets the mode to 1, and
 *   anything else goes to func_0D7D40.
 * Evidence: The comparison resembles a price check against a balance, but
 *   the meaning of +0x1C68 is not confirmed. func_0B45C8 plays a global sound
 *   by index. The accepted caller passes the selected record, which this
 *   function does not read.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0CFDE0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0CFDE0 */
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

extern State0D1838 D_003189D8;
extern Cfg0D1838 *D_001E332C;
extern unsigned int D_001F3964;
extern unsigned char D_001F3960;
extern unsigned char D_001F3968;
extern int D_001F395C;
extern int D_001F3A7C;

int func_0D77C8(int *set);
char *func_023608(unsigned int a0, int a1);
unsigned int func_085978(int value);
int func_085920(int a0);
int func_0D8C10(char *object);
int func_0B45C8(int index);
void func_0D7D40(State0D1838 *s, int x, int flags);

void func_0CFDE0(void *unused)
{
    Item0D1838 *it;
    int flags;
    int x;
    int r;

    it = (Item0D1838 *)func_0D77C8((int *)&D_003189D8);
    if (it != 0) {
        if (func_023608(it->w_24, -1) != 0) {
            switch ((unsigned int)D_003189D8.w_14) {
            case 0:
                D_001F3964 = it->w_34;
                break;
            case 1:
                D_001F3964 = it->w_38;
                break;
            case 2:
                D_001F3964 = it->w_3C;
                break;
            default:
                D_001F3964 = 0;
                break;
            }
        }
    }
    if (D_001E332C->w_1C68 >= D_001F3964 && D_001F3968 != 0) {
        D_001F3960 = 1;
    } else {
        D_001F3960 = 0;
    }
    flags = func_085978(0x6B10);
    x = func_085920(0x6B10);
    if (flags & 0x1008) {
        D_001F395C = 3;
        return;
    }
    r = func_0D8C10((char *)&D_003189D8);
    if (r == 1 && (flags & 0x4000) && D_001F3960 != 0) {
        func_0B45C8(1);
        D_001F3A7C = r;
        return;
    }
    func_0D7D40(&D_003189D8, x, flags);
}
