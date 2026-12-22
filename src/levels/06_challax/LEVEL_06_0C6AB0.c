/* RAC5 role
 * Symbol: func_0C6AB0
 * Name: UpdateUnlockMenu
 * Kind: descriptive
 * Subsystem: Frontend / Unlock menu
 * Confidence: medium
 * Behavior: Per-frame update of a fourteen-entry menu. It counts the set
 *   bits in bytes 0x77 to 0x7C of the block at 0x8C0 of the save data, stores
 *   the count in D_001E2EBC, shows the help line of the selected entry when
 *   its requirement is met (0xD otherwise) and then handles the pad buttons:
 *   two buttons leave to state 4, one activates the entry's item with sound
 *   0xB or refuses with sound 0xC, and any other input moves the selection. It
 *   returns early while func_0D1368 is nonzero.
 * Evidence: func_080E98 returns the filtered pad word, func_0B0848 plays the
 *   menu sound, func_019028 changes the screen state and func_0B3FA8 navigates
 *   the menu D_00318D98; the table D_00202F18 holds label, requirement, help
 *   and item per entry. What the counted flags represent in the game is still
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0C6AB0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0C6AB0 */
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

extern unsigned char *D_001E2EAC;
extern unsigned int D_001E2EBC;
extern Menu D_00318D98;
extern UnlockEntry D_00202F18[];

extern unsigned int func_080E98(int mask);
extern int func_0B4D08(Menu *menu);
extern int func_12A740(unsigned int index, unsigned int value);
extern unsigned int func_0D1368(void);
extern int func_0B3FA8(Menu *menu, int pad);
extern int func_026888(void);
extern int func_0B0848(int sound);
extern void func_028790(unsigned int bit);
extern int func_0B7420(void);
extern void func_019028(int state, int arg);
extern void func_0C7118(void);

static __inline__ unsigned int CountUnlocked(void)
{
    unsigned int count = 0;
    unsigned char *flags = D_001E2EAC + 0x8C0;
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

void func_0C6AB0(void)
{
    unsigned int pad;
    int ready;
    int unlocked;
    UnlockEntry *entry;

    pad = func_080E98(0x6B10);
    entry = &D_00202F18[D_00318D98.selected];
    D_001E2EBC = CountUnlocked();
    unlocked = D_001E2EBC >= entry->required;
    ready = func_0B4D08(&D_00318D98);
    if (unlocked) {
        func_12A740(0, entry->help);
    } else {
        func_12A740(0, 0xD);
    }
    if (func_0D1368() != 0) {
        return;
    }
    if ((pad & 8) != 0) {
        func_0B0848(0);
        func_019028(4, 0);
    } else if ((pad & 0x1000) != 0) {
        func_0B0848(0);
        if (func_0B7420() == 0) {
            func_019028(4, 0);
        }
    } else if ((pad & 0x4000) != 0) {
        if (ready != 0) {
            if (unlocked && (func_026888() == 0 || entry->item != 0xE)) {
                func_0B0848(0xB);
                func_028790(entry->item);
            } else {
                func_0B0848(0xC);
            }
        }
    } else {
        func_0B3FA8(&D_00318D98, pad);
    }
    func_0C7118();
}
