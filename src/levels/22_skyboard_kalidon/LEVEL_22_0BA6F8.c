/* RAC5 role
 * Symbol: func_0BA6F8
 * Name: UpdateUnlockMenu
 * Kind: descriptive
 * Subsystem: Frontend / Unlock menu
 * Confidence: medium
 * Behavior: Per-frame update of a fourteen-entry menu. It counts the set
 *   bits in bytes 0x77 to 0x7C of the block at 0x8C0 of the save data, stores
 *   the count in D_0015333C, shows the help line of the selected entry when
 *   its requirement is met (0xD otherwise) and then handles the pad buttons:
 *   two buttons leave to state 4, one activates the entry's item with sound
 *   0xB or refuses with sound 0xC, and any other input moves the selection. It
 *   returns early while func_0C4FA8 is nonzero.
 * Evidence: func_079438 returns the filtered pad word, func_0A4570 plays the
 *   menu sound, func_016E40 changes the screen state and func_0A7B50 navigates
 *   the menu D_00281BD8; the table D_00171518 holds label, requirement, help
 *   and item per entry. What the counted flags represent in the game is still
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0BA6F8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0BA6F8 */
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

extern unsigned char *D_0015332C;
extern unsigned int D_0015333C;
extern Menu D_00281BD8;
extern UnlockEntry D_00171518[];

extern unsigned int func_079438(int mask);
extern int func_0A88B0(Menu *menu);
extern int func_10B540(unsigned int index, unsigned int value);
extern unsigned int func_0C4FA8(void);
extern int func_0A7B50(Menu *menu, int pad);
extern int func_022B70(void);
extern int func_0A4570(int sound);
extern void func_024940(unsigned int bit);
extern int func_0AAFD0(void);
extern void func_016E40(int state, int arg);
extern void func_0BAD60(void);

static __inline__ unsigned int CountUnlocked(void)
{
    unsigned int count = 0;
    unsigned char *flags = D_0015332C + 0x8C0;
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

void func_0BA6F8(void)
{
    unsigned int pad;
    int ready;
    int unlocked;
    UnlockEntry *entry;

    pad = func_079438(0x6B10);
    entry = &D_00171518[D_00281BD8.selected];
    D_0015333C = CountUnlocked();
    unlocked = D_0015333C >= entry->required;
    ready = func_0A88B0(&D_00281BD8);
    if (unlocked) {
        func_10B540(0, entry->help);
    } else {
        func_10B540(0, 0xD);
    }
    if (func_0C4FA8() != 0) {
        return;
    }
    if ((pad & 8) != 0) {
        func_0A4570(0);
        func_016E40(4, 0);
    } else if ((pad & 0x1000) != 0) {
        func_0A4570(0);
        if (func_0AAFD0() == 0) {
            func_016E40(4, 0);
        }
    } else if ((pad & 0x4000) != 0) {
        if (ready != 0) {
            if (unlocked && (func_022B70() == 0 || entry->item != 0xE)) {
                func_0A4570(0xB);
                func_024940(entry->item);
            } else {
                func_0A4570(0xC);
            }
        }
    } else {
        func_0A7B50(&D_00281BD8, pad);
    }
    func_0BAD60();
}
