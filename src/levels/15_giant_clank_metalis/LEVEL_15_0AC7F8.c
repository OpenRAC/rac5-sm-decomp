/* RAC5 role
 * Symbol: func_0AC7F8
 * Name: UpdateUnlockMenu
 * Kind: descriptive
 * Subsystem: Frontend / Unlock menu
 * Confidence: medium
 * Behavior: Per-frame update of a fourteen-entry menu. It counts the set
 *   bits in bytes 0x77 to 0x7C of the block at 0x8C0 of the save data, stores
 *   the count in D_00148C3C, shows the help line of the selected entry when
 *   its requirement is met (0xD otherwise) and then handles the pad buttons:
 *   two buttons leave to state 4, one activates the entry's item with sound
 *   0xB or refuses with sound 0xC, and any other input moves the selection. It
 *   returns early while func_0B70A8 is nonzero.
 * Evidence: func_06C700 returns the filtered pad word, func_096530 plays the
 *   menu sound, func_016A10 changes the screen state and func_099CF0 navigates
 *   the menu D_00243858; the table D_00168818 holds label, requirement, help
 *   and item per entry. What the counted flags represent in the game is still
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0AC7F8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x0AC7F8 */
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

extern unsigned char *D_00148C2C;
extern unsigned int D_00148C3C;
extern Menu D_00243858;
extern UnlockEntry D_00168818[];

extern unsigned int func_06C700(int mask);
extern int func_09AA50(Menu *menu);
extern int func_0F2F38(unsigned int index, unsigned int value);
extern unsigned int func_0B70A8(void);
extern int func_099CF0(Menu *menu, int pad);
extern int func_022190(void);
extern int func_096530(int sound);
extern void func_023B80(unsigned int bit);
extern int func_09D168(void);
extern void func_016A10(int state, int arg);
extern void func_0ACE60(void);

static __inline__ unsigned int CountUnlocked(void)
{
    unsigned int count = 0;
    unsigned char *flags = D_00148C2C + 0x8C0;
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

void func_0AC7F8(void)
{
    unsigned int pad;
    int ready;
    int unlocked;
    UnlockEntry *entry;

    pad = func_06C700(0x6B10);
    entry = &D_00168818[D_00243858.selected];
    D_00148C3C = CountUnlocked();
    unlocked = D_00148C3C >= entry->required;
    ready = func_09AA50(&D_00243858);
    if (unlocked) {
        func_0F2F38(0, entry->help);
    } else {
        func_0F2F38(0, 0xD);
    }
    if (func_0B70A8() != 0) {
        return;
    }
    if ((pad & 8) != 0) {
        func_096530(0);
        func_016A10(4, 0);
    } else if ((pad & 0x1000) != 0) {
        func_096530(0);
        if (func_09D168() == 0) {
            func_016A10(4, 0);
        }
    } else if ((pad & 0x4000) != 0) {
        if (ready != 0) {
            if (unlocked && (func_022190() == 0 || entry->item != 0xE)) {
                func_096530(0xB);
                func_023B80(entry->item);
            } else {
                func_096530(0xC);
            }
        }
    } else {
        func_099CF0(&D_00243858, pad);
    }
    func_0ACE60();
}
