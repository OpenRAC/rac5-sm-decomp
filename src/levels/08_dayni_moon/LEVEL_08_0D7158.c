/* RAC5 role
 * Symbol: func_0D7158
 * Name: UpdateUnlockMenu
 * Kind: descriptive
 * Subsystem: Frontend / Unlock menu
 * Confidence: medium
 * Behavior: Per-frame update of a fourteen-entry menu. It counts the set
 *   bits in bytes 0x77 to 0x7C of the block at 0x8C0 of the save data, stores
 *   the count in D_0023CB3C, shows the help line of the selected entry when
 *   its requirement is met (0xD otherwise) and then handles the pad buttons:
 *   two buttons leave to state 4, one activates the entry's item with sound
 *   0xB or refuses with sound 0xC, and any other input moves the selection. It
 *   returns early while func_0E1A28 is nonzero.
 * Evidence: func_090070 returns the filtered pad word, func_0C0F10 plays the
 *   menu sound, func_01B1A0 changes the screen state and func_0C4598 navigates
 *   the menu D_0037B298; the table D_0025DD18 holds label, requirement, help
 *   and item per entry. What the counted flags represent in the game is still
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0D7158; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0D7158 */
typedef struct UnlockEntry {
    int label;
    unsigned int required;
    int help;
    int item;
} UnlockEntry;

typedef struct Menu {
    int w0;
    int w4;
    int selected;
} Menu;

extern unsigned char *D_0023CB2C;
extern unsigned int D_0023CB3C;
extern Menu D_0037B298;
extern UnlockEntry D_0025DD18[];

extern unsigned int func_090070(int mask);
extern int func_0C52F8(Menu *menu);
extern int func_1455A8(unsigned int index, unsigned int value);
extern unsigned int func_0E1A28(void);
extern int func_0C4598(Menu *menu, int pad);
extern int func_028900(void);
extern int func_0C0F10(int sound);
extern void func_02A920(unsigned int bit);
extern int func_0C7A48(void);
extern void func_01B1A0(int state, int arg);
extern void func_0D77C0(void);

static __inline__ unsigned int CountUnlocked(void)
{
    unsigned int count = 0;
    unsigned char *flags = D_0023CB2C + 0x8C0;
    unsigned int i = 0x77;
    unsigned int next;
    unsigned char bit;

    do {
        bit = 1;
        next = i + 1;
        do {
            if (flags[i] & bit) {
                count++;
            }
            bit <<= 1;
        } while (bit != 0);
        i = next;
    } while (i < 0x7D);
    return count;
}

void func_0D7158(void)
{
    unsigned int pad;
    int ready;
    int unlocked;
    UnlockEntry *entry;

    pad = func_090070(0x6B10);
    entry = &D_0025DD18[D_0037B298.selected];
    D_0023CB3C = CountUnlocked();
    unlocked = D_0023CB3C >= entry->required;
    ready = func_0C52F8(&D_0037B298);
    if (unlocked) {
        func_1455A8(0, entry->help);
    } else {
        func_1455A8(0, 0xD);
    }
    if (func_0E1A28() != 0) {
        return;
    }
    if ((pad & 8) != 0) {
        func_0C0F10(0);
        func_01B1A0(4, 0);
    } else if ((pad & 0x1000) != 0) {
        func_0C0F10(0);
        if (func_0C7A48() == 0) {
            func_01B1A0(4, 0);
        }
    } else if ((pad & 0x4000) != 0) {
        if (ready != 0) {
            if (unlocked && (func_028900() == 0 || entry->item != 0xE)) {
                func_0C0F10(0xB);
                func_02A920(entry->item);
            } else {
                func_0C0F10(0xC);
            }
        }
    } else {
        func_0C4598(&D_0037B298, pad);
    }
    func_0D77C0();
}
