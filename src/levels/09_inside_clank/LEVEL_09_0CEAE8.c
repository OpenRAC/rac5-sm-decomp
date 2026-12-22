/* RAC5 role
 * Symbol: func_0CEAE8
 * Name: UpdateSelectedItemRequest
 * Kind: inferred
 * Subsystem: Menu / Item selection
 * Confidence: medium
 * Behavior: Stores the word that the selected item holds for the current
 *   mode, and records whether the global word at +0x1C68 covers it. Then reads
 *   two words for the value 0x6B10: one bit group sets the state to 3, a
 *   confirmed and covered request plays a sound and sets the mode to 1, and
 *   anything else goes to func_0D6A48.
 * Evidence: The comparison resembles a price check against a balance, but
 *   the meaning of +0x1C68 is not confirmed. func_0B32D0 plays a global sound
 *   by index. The accepted caller passes the selected record, which this
 *   function does not read.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0CEAE8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0CEAE8 */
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

extern State0D1838 D_00314298;
extern Cfg0D1838 *D_001DDDAC;
extern unsigned int D_001EE3E4;
extern unsigned char D_001EE3E0;
extern unsigned char D_001EE3E8;
extern int D_001EE3DC;
extern int D_001EE4FC;

int func_0D64D0(int *set);
char *func_023968(unsigned int a0, int a1);
unsigned int func_0849D8(int value);
int func_084980(int a0);
int func_0D7918(char *object);
int func_0B32D0(int index);
void func_0D6A48(State0D1838 *s, int x, int flags);

void func_0CEAE8(void *unused)
{
    Item0D1838 *it;
    int flags;
    int x;
    int r;

    it = (Item0D1838 *)func_0D64D0((int *)&D_00314298);
    if (it != 0) {
        if (func_023968(it->w_24, -1) != 0) {
            switch ((unsigned int)D_00314298.w_14) {
            case 0:
                D_001EE3E4 = it->w_34;
                break;
            case 1:
                D_001EE3E4 = it->w_38;
                break;
            case 2:
                D_001EE3E4 = it->w_3C;
                break;
            default:
                D_001EE3E4 = 0;
                break;
            }
        }
    }
    if (D_001DDDAC->w_1C68 >= D_001EE3E4 && D_001EE3E8 != 0) {
        D_001EE3E0 = 1;
    } else {
        D_001EE3E0 = 0;
    }
    flags = func_0849D8(0x6B10);
    x = func_084980(0x6B10);
    if (flags & 0x1008) {
        D_001EE3DC = 3;
        return;
    }
    r = func_0D7918((char *)&D_00314298);
    if (r == 1 && (flags & 0x4000) && D_001EE3E0 != 0) {
        func_0B32D0(1);
        D_001EE4FC = r;
        return;
    }
    func_0D6A48(&D_00314298, x, flags);
}
