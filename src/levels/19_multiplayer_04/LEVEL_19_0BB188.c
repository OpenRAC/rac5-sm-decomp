/* RAC5 role
 * Symbol: func_0BB188
 * Name: UpdateUnlockMenu
 * Kind: descriptive
 * Subsystem: Frontend / Unlock menu
 * Confidence: medium
 * Behavior: Per-frame update of a fourteen-entry menu. It counts the set
 *   bits in bytes 0x77 to 0x7C of the block at 0x8C0 of the save data, stores
 *   the count in D_001A2C68, shows the help line of the selected entry when
 *   its requirement is met (0xD otherwise) and then handles the pad buttons:
 *   two buttons leave to state 4, one activates the entry's item with sound
 *   0xB or refuses with sound 0xC, and any other input moves the selection. It
 *   returns early while func_0C5A38 is nonzero.
 * Evidence: func_079AA0 returns the filtered pad word, func_0A4928 plays the
 *   menu sound, func_018898 changes the screen state and func_0A7FD0 navigates
 *   the menu D_0027A1E8; the table D_001CA158 holds label, requirement, help
 *   and item per entry. What the counted flags represent in the game is still
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0BB188; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0BB188 */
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

extern unsigned char *D_001A2C34;
extern unsigned int D_001A2C68;
extern Menu D_0027A1E8;
extern UnlockEntry D_001CA158[];

extern unsigned int func_079AA0(int mask);
extern int func_0A8D30(Menu *menu);
extern int func_111480(unsigned int index, unsigned int value);
extern unsigned int func_0C5A38(void);
extern int func_0A7FD0(Menu *menu, int pad);
extern int func_025A50(void);
extern int func_0A4928(int sound);
extern void func_027998(unsigned int bit);
extern int func_0AB880(void);
extern void func_018898(int state, int arg);
extern void func_0BB7F0(void);

static __inline__ unsigned int CountUnlocked(void)
{
    unsigned int count = 0;
    unsigned char *flags = D_001A2C34 + 0x8C0;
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

void func_0BB188(void)
{
    unsigned int pad;
    int ready;
    int unlocked;
    UnlockEntry *entry;

    pad = func_079AA0(0x6B10);
    entry = &D_001CA158[D_0027A1E8.selected];
    D_001A2C68 = CountUnlocked();
    unlocked = D_001A2C68 >= entry->required;
    ready = func_0A8D30(&D_0027A1E8);
    if (unlocked) {
        func_111480(0, entry->help);
    } else {
        func_111480(0, 0xD);
    }
    if (func_0C5A38() != 0) {
        return;
    }
    if ((pad & 8) != 0) {
        func_0A4928(0);
        func_018898(4, 0);
    } else if ((pad & 0x1000) != 0) {
        func_0A4928(0);
        if (func_0AB880() == 0) {
            func_018898(4, 0);
        }
    } else if ((pad & 0x4000) != 0) {
        if (ready != 0) {
            if (unlocked && (func_025A50() == 0 || entry->item != 0xE)) {
                func_0A4928(0xB);
                func_027998(entry->item);
            } else {
                func_0A4928(0xC);
            }
        }
    } else {
        func_0A7FD0(&D_0027A1E8, pad);
    }
    func_0BB7F0();
}
