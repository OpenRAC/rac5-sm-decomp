/* RAC5 role
 * Symbol: func_0BADF0
 * Name: UpdateUnlockMenu
 * Kind: descriptive
 * Subsystem: Frontend / Unlock menu
 * Confidence: medium
 * Behavior: Per-frame update of a fourteen-entry menu. It counts the set
 *   bits in bytes 0x77 to 0x7C of the block at 0x8C0 of the save data, stores
 *   the count in D_001950E8, shows the help line of the selected entry when
 *   its requirement is met (0xD otherwise) and then handles the pad buttons:
 *   two buttons leave to state 4, one activates the entry's item with sound
 *   0xB or refuses with sound 0xC, and any other input moves the selection. It
 *   returns early while func_0C56A0 is nonzero.
 * Evidence: func_07A030 returns the filtered pad word, func_0A4590 plays the
 *   menu sound, func_018518 changes the screen state and func_0A7C38 navigates
 *   the menu D_0026B368; the table D_001BC3D8 holds label, requirement, help
 *   and item per entry. What the counted flags represent in the game is still
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0BADF0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0BADF0 */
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

extern unsigned char *D_001950B4;
extern unsigned int D_001950E8;
extern Menu D_0026B368;
extern UnlockEntry D_001BC3D8[];

extern unsigned int func_07A030(int mask);
extern int func_0A8998(Menu *menu);
extern int func_110358(unsigned int index, unsigned int value);
extern unsigned int func_0C56A0(void);
extern int func_0A7C38(Menu *menu, int pad);
extern int func_025828(void);
extern int func_0A4590(int sound);
extern void func_027770(unsigned int bit);
extern int func_0AB4E8(void);
extern void func_018518(int state, int arg);
extern void func_0BB458(void);

static __inline__ unsigned int CountUnlocked(void)
{
    unsigned int count = 0;
    unsigned char *flags = D_001950B4 + 0x8C0;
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

void func_0BADF0(void)
{
    unsigned int pad;
    int ready;
    int unlocked;
    UnlockEntry *entry;

    pad = func_07A030(0x6B10);
    entry = &D_001BC3D8[D_0026B368.selected];
    D_001950E8 = CountUnlocked();
    unlocked = D_001950E8 >= entry->required;
    ready = func_0A8998(&D_0026B368);
    if (unlocked) {
        func_110358(0, entry->help);
    } else {
        func_110358(0, 0xD);
    }
    if (func_0C56A0() != 0) {
        return;
    }
    if ((pad & 8) != 0) {
        func_0A4590(0);
        func_018518(4, 0);
    } else if ((pad & 0x1000) != 0) {
        func_0A4590(0);
        if (func_0AB4E8() == 0) {
            func_018518(4, 0);
        }
    } else if ((pad & 0x4000) != 0) {
        if (ready != 0) {
            if (unlocked && (func_025828() == 0 || entry->item != 0xE)) {
                func_0A4590(0xB);
                func_027770(entry->item);
            } else {
                func_0A4590(0xC);
            }
        }
    } else {
        func_0A7C38(&D_0026B368, pad);
    }
    func_0BB458();
}
