/* RAC5 role
 * Symbol: func_0D81C8
 * Name: UpdateSelectedItemRequest
 * Kind: inferred
 * Subsystem: Menu / Item selection
 * Confidence: medium
 * Behavior: Stores the word that the selected item holds for the current
 *   mode, and records whether the global word at +0x1C68 covers it. Then reads
 *   two words for the value 0x6B10: one bit group sets the state to 3, a
 *   confirmed and covered request plays a sound and sets the mode to 1, and
 *   anything else goes to func_0E0128.
 * Evidence: The comparison resembles a price check against a balance, but
 *   the meaning of +0x1C68 is not confirmed. func_0BC930 plays a global sound
 *   by index. The accepted caller passes the selected record, which this
 *   function does not read.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0D81C8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0D81C8 */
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

extern State0D1838 D_00344018;
extern Cfg0D1838 *D_00208C2C;
extern unsigned int D_002195A4;
extern unsigned char D_002195A0;
extern unsigned char D_002195A8;
extern int D_0021959C;
extern int D_002196BC;

int func_0DFBB0(int *set);
char *func_024FD0(unsigned int a0, int a1);
unsigned int func_08E950(int value);
int func_08E8F8(int a0);
int func_0E0FF8(char *object);
int func_0BC930(int index);
void func_0E0128(State0D1838 *s, int x, int flags);

void func_0D81C8(void *unused)
{
    Item0D1838 *it;
    int flags;
    int x;
    int r;

    it = (Item0D1838 *)func_0DFBB0((int *)&D_00344018);
    if (it != 0) {
        if (func_024FD0(it->w_24, -1) != 0) {
            switch ((unsigned int)D_00344018.w_14) {
            case 0:
                D_002195A4 = it->w_34;
                break;
            case 1:
                D_002195A4 = it->w_38;
                break;
            case 2:
                D_002195A4 = it->w_3C;
                break;
            default:
                D_002195A4 = 0;
                break;
            }
        }
    }
    if (D_00208C2C->w_1C68 >= D_002195A4 && D_002195A8 != 0) {
        D_002195A0 = 1;
    } else {
        D_002195A0 = 0;
    }
    flags = func_08E950(0x6B10);
    x = func_08E8F8(0x6B10);
    if (flags & 0x1008) {
        D_0021959C = 3;
        return;
    }
    r = func_0E0FF8((char *)&D_00344018);
    if (r == 1 && (flags & 0x4000) && D_002195A0 != 0) {
        func_0BC930(1);
        D_002196BC = r;
        return;
    }
    func_0E0128(&D_00344018, x, flags);
}
