/* RAC5 role
 * Symbol: func_0DC7E0
 * Name: UpdateSelectedItemRequest
 * Kind: inferred
 * Subsystem: Menu / Item selection
 * Confidence: medium
 * Behavior: Stores the word that the selected item holds for the current
 *   mode, and records whether the global word at +0x1C68 covers it. Then reads
 *   two words for the value 0x6B10: one bit group sets the state to 3, a
 *   confirmed and covered request plays a sound and sets the mode to 1, and
 *   anything else goes to func_0E4768.
 * Evidence: The comparison resembles a price check against a balance, but
 *   the meaning of +0x1C68 is not confirmed. func_0C0F10 plays a global sound
 *   by index. The accepted caller passes the selected record, which this
 *   function does not read.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0DC7E0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0DC7E0 */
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

extern State0D1838 D_0037BD98;
extern Cfg0D1838 *D_0023CB2C;
extern unsigned int D_0024D4A4;
extern unsigned char D_0024D4A0;
extern unsigned char D_0024D4A8;
extern int D_0024D49C;
extern int D_0024D5BC;

int func_0E41F0(int *set);
char *func_024EF0(unsigned int a0, int a1);
unsigned int func_090070(int value);
int func_090018(int a0);
int func_0E5638(char *object);
int func_0C0F10(int index);
void func_0E4768(State0D1838 *s, int x, int flags);

void func_0DC7E0(void *unused)
{
    Item0D1838 *it;
    int flags;
    int x;
    int r;

    it = (Item0D1838 *)func_0E41F0((int *)&D_0037BD98);
    if (it != 0) {
        if (func_024EF0(it->w_24, -1) != 0) {
            switch ((unsigned int)D_0037BD98.w_14) {
            case 0:
                D_0024D4A4 = it->w_34;
                break;
            case 1:
                D_0024D4A4 = it->w_38;
                break;
            case 2:
                D_0024D4A4 = it->w_3C;
                break;
            default:
                D_0024D4A4 = 0;
                break;
            }
        }
    }
    if (D_0023CB2C->w_1C68 >= D_0024D4A4 && D_0024D4A8 != 0) {
        D_0024D4A0 = 1;
    } else {
        D_0024D4A0 = 0;
    }
    flags = func_090070(0x6B10);
    x = func_090018(0x6B10);
    if (flags & 0x1008) {
        D_0024D49C = 3;
        return;
    }
    r = func_0E5638((char *)&D_0037BD98);
    if (r == 1 && (flags & 0x4000) && D_0024D4A0 != 0) {
        func_0C0F10(1);
        D_0024D5BC = r;
        return;
    }
    func_0E4768(&D_0037BD98, x, flags);
}
