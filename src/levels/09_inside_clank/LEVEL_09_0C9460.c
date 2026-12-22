/* RAC5 role
 * Symbol: func_0C9460
 * Name: UpdateUnlockMenu
 * Kind: descriptive
 * Subsystem: Frontend / Unlock menu
 * Confidence: medium
 * Behavior: Per-frame update of a fourteen-entry menu. It counts the set
 *   bits in bytes 0x77 to 0x7C of the block at 0x8C0 of the save data, stores
 *   the count in D_001DDDBC, shows the help line of the selected entry when
 *   its requirement is met (0xD otherwise) and then handles the pad buttons:
 *   two buttons leave to state 4, one activates the entry's item with sound
 *   0xB or refuses with sound 0xC, and any other input moves the selection. It
 *   returns early while func_0D3D18 is nonzero.
 * Evidence: func_0849D8 returns the filtered pad word, func_0B32D0 plays the
 *   menu sound, func_019C18 changes the screen state and func_0B6958 navigates
 *   the menu D_00313798; the table D_001FDC98 holds label, requirement, help
 *   and item per entry. What the counted flags represent in the game is still
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0C9460; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0C9460 */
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

extern unsigned char *D_001DDDAC;
extern unsigned int D_001DDDBC;
extern Menu D_00313798;
extern UnlockEntry D_001FDC98[];

extern unsigned int func_0849D8(int mask);
extern int func_0B76B8(Menu *menu);
extern int func_12D008(unsigned int index, unsigned int value);
extern unsigned int func_0D3D18(void);
extern int func_0B6958(Menu *menu, int pad);
extern int func_0272E0(void);
extern int func_0B32D0(int sound);
extern void func_029210(unsigned int bit);
extern int func_0B9DD0(void);
extern void func_019C18(int state, int arg);
extern void func_0C9AC8(void);

static __inline__ unsigned int CountUnlocked(void)
{
    unsigned int count = 0;
    unsigned char *flags = D_001DDDAC + 0x8C0;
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

void func_0C9460(void)
{
    unsigned int pad;
    int ready;
    int unlocked;
    UnlockEntry *entry;

    pad = func_0849D8(0x6B10);
    entry = &D_001FDC98[D_00313798.selected];
    D_001DDDBC = CountUnlocked();
    unlocked = D_001DDDBC >= entry->required;
    ready = func_0B76B8(&D_00313798);
    if (unlocked) {
        func_12D008(0, entry->help);
    } else {
        func_12D008(0, 0xD);
    }
    if (func_0D3D18() != 0) {
        return;
    }
    if ((pad & 8) != 0) {
        func_0B32D0(0);
        func_019C18(4, 0);
    } else if ((pad & 0x1000) != 0) {
        func_0B32D0(0);
        if (func_0B9DD0() == 0) {
            func_019C18(4, 0);
        }
    } else if ((pad & 0x4000) != 0) {
        if (ready != 0) {
            if (unlocked && (func_0272E0() == 0 || entry->item != 0xE)) {
                func_0B32D0(0xB);
                func_029210(entry->item);
            } else {
                func_0B32D0(0xC);
            }
        }
    } else {
        func_0B6958(&D_00313798, pad);
    }
    func_0C9AC8();
}
