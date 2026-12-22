/* RAC5 role
 * Symbol: func_0CB178
 * Name: UpdateSelectedItemRequest
 * Kind: inferred
 * Subsystem: Menu / Item selection
 * Confidence: medium
 * Behavior: Stores the word that the selected item holds for the current
 *   mode, and records whether the global word at +0x1C68 covers it. Then reads
 *   two words for the value 0x6B10: one bit group sets the state to 3, a
 *   confirmed and covered request plays a sound and sets the mode to 1, and
 *   anything else goes to func_0D3100.
 * Evidence: The comparison resembles a price check against a balance, but
 *   the meaning of +0x1C68 is not confirmed. func_0AF8B0 plays a global sound
 *   by index. The accepted caller passes the selected record, which this
 *   function does not read.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0CB178; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0CB178 */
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

extern State0D1838 D_002F89D8;
extern Cfg0D1838 *D_001C4C2C;
extern unsigned int D_001D5264;
extern unsigned char D_001D5260;
extern unsigned char D_001D5268;
extern int D_001D525C;
extern int D_001D537C;

int func_0D2B88(int *set);
char *func_022448(unsigned int a0, int a1);
unsigned int func_0812C0(int value);
int func_081268(int a0);
int func_0D3FD0(char *object);
int func_0AF8B0(int index);
void func_0D3100(State0D1838 *s, int x, int flags);

void func_0CB178(void *unused)
{
    Item0D1838 *it;
    int flags;
    int x;
    int r;

    it = (Item0D1838 *)func_0D2B88((int *)&D_002F89D8);
    if (it != 0) {
        if (func_022448(it->w_24, -1) != 0) {
            switch ((unsigned int)D_002F89D8.w_14) {
            case 0:
                D_001D5264 = it->w_34;
                break;
            case 1:
                D_001D5264 = it->w_38;
                break;
            case 2:
                D_001D5264 = it->w_3C;
                break;
            default:
                D_001D5264 = 0;
                break;
            }
        }
    }
    if (D_001C4C2C->w_1C68 >= D_001D5264 && D_001D5268 != 0) {
        D_001D5260 = 1;
    } else {
        D_001D5260 = 0;
    }
    flags = func_0812C0(0x6B10);
    x = func_081268(0x6B10);
    if (flags & 0x1008) {
        D_001D525C = 3;
        return;
    }
    r = func_0D3FD0((char *)&D_002F89D8);
    if (r == 1 && (flags & 0x4000) && D_001D5260 != 0) {
        func_0AF8B0(1);
        D_001D537C = r;
        return;
    }
    func_0D3100(&D_002F89D8, x, flags);
}
