/* RAC5 role
 * Symbol: func_0BFF08
 * Name: UpdateSelectedItemRequest
 * Kind: inferred
 * Subsystem: Menu / Item selection
 * Confidence: medium
 * Behavior: Stores the word that the selected item holds for the current
 *   mode, and records whether the global word at +0x1C68 covers it. Then reads
 *   two words for the value 0x6B10: one bit group sets the state to 3, a
 *   confirmed and covered request plays a sound and sets the mode to 1, and
 *   anything else goes to func_0C7E68.
 * Evidence: The comparison resembles a price check against a balance, but
 *   the meaning of +0x1C68 is not confirmed. func_0A40A8 plays a global sound
 *   by index. The accepted caller passes the selected record, which this
 *   function does not read.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0BFF08; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0BFF08 */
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

extern State0D1838 D_0027AF18;
extern Cfg0D1838 *D_001A2F34;
extern unsigned int D_001B3914;
extern unsigned char D_001B3910;
extern unsigned char D_001B3918;
extern int D_001B390C;
extern int D_001B3A2C;

int func_0C78F0(int *set);
char *func_021758(unsigned int a0, int a1);
unsigned int func_078F38(int value);
int func_078E88(int a0);
int func_0C8D38(char *object);
int func_0A40A8(int index);
void func_0C7E68(State0D1838 *s, int x, int flags);

void func_0BFF08(void *unused)
{
    Item0D1838 *it;
    int flags;
    int x;
    int r;

    it = (Item0D1838 *)func_0C78F0((int *)&D_0027AF18);
    if (it != 0) {
        if (func_021758(it->w_24, -1) != 0) {
            switch ((unsigned int)D_0027AF18.w_14) {
            case 0:
                D_001B3914 = it->w_34;
                break;
            case 1:
                D_001B3914 = it->w_38;
                break;
            case 2:
                D_001B3914 = it->w_3C;
                break;
            default:
                D_001B3914 = 0;
                break;
            }
        }
    }
    if (D_001A2F34->w_1C68 >= D_001B3914 && D_001B3918 != 0) {
        D_001B3910 = 1;
    } else {
        D_001B3910 = 0;
    }
    flags = func_078F38(0x6B10);
    x = func_078E88(0x6B10);
    if (flags & 0x1008) {
        D_001B390C = 3;
        return;
    }
    r = func_0C8D38((char *)&D_0027AF18);
    if (r == 1 && (flags & 0x4000) && D_001B3910 != 0) {
        func_0A40A8(1);
        D_001B3A2C = r;
        return;
    }
    func_0C7E68(&D_0027AF18, x, flags);
}
