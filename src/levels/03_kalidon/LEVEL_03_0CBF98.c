/* RAC5 role
 * Symbol: func_0CBF98
 * Name: UpdateUnlockMenu
 * Kind: descriptive
 * Subsystem: Frontend / Unlock menu
 * Confidence: medium
 * Behavior: Per-frame update of a fourteen-entry menu. It counts the set
 *   bits in bytes 0x77 to 0x7C of the block at 0x8C0 of the save data, stores
 *   the count in D_0020C63C, shows the help line of the selected entry when
 *   its requirement is met (0xD otherwise) and then handles the pad buttons:
 *   two buttons leave to state 4, one activates the entry's item with sound
 *   0xB or refuses with sound 0xC, and any other input moves the selection. It
 *   returns early while func_0D6850 is nonzero.
 * Evidence: func_087E78 returns the filtered pad word, func_0B5E08 plays the
 *   menu sound, func_01A590 changes the screen state and func_0B9490 navigates
 *   the menu D_00346E98; the table D_0022CF98 holds label, requirement, help
 *   and item per entry. What the counted flags represent in the game is still
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0CBF98; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0CBF98 */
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

extern unsigned char *D_0020C62C;
extern unsigned int D_0020C63C;
extern Menu D_00346E98;
extern UnlockEntry D_0022CF98[];

extern unsigned int func_087E78(int mask);
extern int func_0BA1F0(Menu *menu);
extern int func_132438(unsigned int index, unsigned int value);
extern unsigned int func_0D6850(void);
extern int func_0B9490(Menu *menu, int pad);
extern int func_0281B8(void);
extern int func_0B5E08(int sound);
extern void func_02A1A0(unsigned int bit);
extern int func_0BC908(void);
extern void func_01A590(int state, int arg);
extern void func_0CC600(void);

static __inline__ unsigned int CountUnlocked(void)
{
    unsigned int count = 0;
    unsigned char *flags = D_0020C62C + 0x8C0;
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

void func_0CBF98(void)
{
    unsigned int pad;
    int ready;
    int unlocked;
    UnlockEntry *entry;

    pad = func_087E78(0x6B10);
    entry = &D_0022CF98[D_00346E98.selected];
    D_0020C63C = CountUnlocked();
    unlocked = D_0020C63C >= entry->required;
    ready = func_0BA1F0(&D_00346E98);
    if (unlocked) {
        func_132438(0, entry->help);
    } else {
        func_132438(0, 0xD);
    }
    if (func_0D6850() != 0) {
        return;
    }
    if ((pad & 8) != 0) {
        func_0B5E08(0);
        func_01A590(4, 0);
    } else if ((pad & 0x1000) != 0) {
        func_0B5E08(0);
        if (func_0BC908() == 0) {
            func_01A590(4, 0);
        }
    } else if ((pad & 0x4000) != 0) {
        if (ready != 0) {
            if (unlocked && (func_0281B8() == 0 || entry->item != 0xE)) {
                func_0B5E08(0xB);
                func_02A1A0(entry->item);
            } else {
                func_0B5E08(0xC);
            }
        }
    } else {
        func_0B9490(&D_00346E98, pad);
    }
    func_0CC600();
}
