/* RAC5 role
 * Symbol: func_0C2FE8
 * Name: UpdateUnlockMenu
 * Kind: descriptive
 * Subsystem: Frontend / Unlock menu
 * Confidence: medium
 * Behavior: Per-frame update of a fourteen-entry menu. It counts the set
 *   bits in bytes 0x77 to 0x7C of the block at 0x8C0 of the save data, stores
 *   the count in D_001C73BC, shows the help line of the selected entry when
 *   its requirement is met (0xD otherwise) and then handles the pad buttons:
 *   two buttons leave to state 4, one activates the entry's item with sound
 *   0xB or refuses with sound 0xC, and any other input moves the selection. It
 *   returns early while func_0CD898 is nonzero.
 * Evidence: func_07DEE0 returns the filtered pad word, func_0ACDE8 plays the
 *   menu sound, func_019338 changes the screen state and func_0B0440 navigates
 *   the menu D_002FD458; the table D_001E7218 holds label, requirement, help
 *   and item per entry. What the counted flags represent in the game is still
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0C2FE8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0C2FE8 */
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

extern unsigned char *D_001C73AC;
extern unsigned int D_001C73BC;
extern Menu D_002FD458;
extern UnlockEntry D_001E7218[];

extern unsigned int func_07DEE0(int mask);
extern int func_0B11A0(Menu *menu);
extern int func_1257E8(unsigned int index, unsigned int value);
extern unsigned int func_0CD898(void);
extern int func_0B0440(Menu *menu, int pad);
extern int func_026008(void);
extern int func_0ACDE8(int sound);
extern void func_027F18(unsigned int bit);
extern int func_0B38C0(void);
extern void func_019338(int state, int arg);
extern void func_0C3650(void);

static __inline__ unsigned int CountUnlocked(void)
{
    unsigned int count = 0;
    unsigned char *flags = D_001C73AC + 0x8C0;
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

void func_0C2FE8(void)
{
    unsigned int pad;
    int ready;
    int unlocked;
    UnlockEntry *entry;

    pad = func_07DEE0(0x6B10);
    entry = &D_001E7218[D_002FD458.selected];
    D_001C73BC = CountUnlocked();
    unlocked = D_001C73BC >= entry->required;
    ready = func_0B11A0(&D_002FD458);
    if (unlocked) {
        func_1257E8(0, entry->help);
    } else {
        func_1257E8(0, 0xD);
    }
    if (func_0CD898() != 0) {
        return;
    }
    if ((pad & 8) != 0) {
        func_0ACDE8(0);
        func_019338(4, 0);
    } else if ((pad & 0x1000) != 0) {
        func_0ACDE8(0);
        if (func_0B38C0() == 0) {
            func_019338(4, 0);
        }
    } else if ((pad & 0x4000) != 0) {
        if (ready != 0) {
            if (unlocked && (func_026008() == 0 || entry->item != 0xE)) {
                func_0ACDE8(0xB);
                func_027F18(entry->item);
            } else {
                func_0ACDE8(0xC);
            }
        }
    } else {
        func_0B0440(&D_002FD458, pad);
    }
    func_0C3650();
}
