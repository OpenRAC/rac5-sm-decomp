/* RAC5 role
 * Symbol: func_0D1838
 * Name: UpdateSelectedItemRequest
 * Kind: inferred
 * Subsystem: Menu / Item selection
 * Confidence: medium
 * Behavior: Stores the word that the selected item holds for the current
 *   mode, and records whether the global word at +0x1C68 covers it. Then reads
 *   two words for the value 0x6B10: one bit group sets the state to 3, a
 *   confirmed and covered request plays a sound and sets the mode to 1, and
 *   anything else goes to func_0D9798.
 * Evidence: The comparison resembles a price check against a balance, but
 *   the meaning of +0x1C68 is not confirmed. func_0B6020 plays a global sound
 *   by index. The accepted caller passes the selected record, which this
 *   function does not read.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0D1838; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0D1838 */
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

extern State0D1838 D_0032CB18;
extern Cfg0D1838 *D_001F3FAC;
extern unsigned int D_002045E4;
extern unsigned char D_002045E0;
extern unsigned char D_002045E8;
extern int D_002045DC;
extern int D_002046FC;

int func_0D9220(int *set);
char *func_024670(unsigned int a0, int a1);
unsigned int func_088020(int value);
int func_087FC8(int a0);
int func_0DA668(char *object);
int func_0B6020(int index);
void func_0D9798(State0D1838 *s, int x, int flags);

void func_0D1838(void *unused)
{
    Item0D1838 *it;
    int flags;
    int x;
    int r;

    it = (Item0D1838 *)func_0D9220((int *)&D_0032CB18);
    if (it != 0) {
        if (func_024670(it->w_24, -1) != 0) {
            switch ((unsigned int)D_0032CB18.w_14) {
            case 0:
                D_002045E4 = it->w_34;
                break;
            case 1:
                D_002045E4 = it->w_38;
                break;
            case 2:
                D_002045E4 = it->w_3C;
                break;
            default:
                D_002045E4 = 0;
                break;
            }
        }
    }
    if (D_001F3FAC->w_1C68 >= D_002045E4 && D_002045E8 != 0) {
        D_002045E0 = 1;
    } else {
        D_002045E0 = 0;
    }
    flags = func_088020(0x6B10);
    x = func_087FC8(0x6B10);
    if (flags & 0x1008) {
        D_002045DC = 3;
        return;
    }
    r = func_0DA668((char *)&D_0032CB18);
    if (r == 1 && (flags & 0x4000) && D_002045E0 != 0) {
        func_0B6020(1);
        D_002046FC = r;
        return;
    }
    func_0D9798(&D_0032CB18, x, flags);
}
