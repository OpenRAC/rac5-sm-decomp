/* RAC5 role
 * Symbol: func_0C5AF8
 * Name: UpdateUnlockMenu
 * Kind: descriptive
 * Subsystem: Frontend / Unlock menu
 * Confidence: medium
 * Behavior: Per-frame update of a fourteen-entry menu. It counts the set
 *   bits in bytes 0x77 to 0x7C of the block at 0x8C0 of the save data, stores
 *   the count in D_001C4C3C, shows the help line of the selected entry when
 *   its requirement is met (0xD otherwise) and then handles the pad buttons:
 *   two buttons leave to state 4, one activates the entry's item with sound
 *   0xB or refuses with sound 0xC, and any other input moves the selection. It
 *   returns early while func_0D03C0 is nonzero.
 * Evidence: func_0812C0 returns the filtered pad word, func_0AF8B0 plays the
 *   menu sound, func_018E18 changes the screen state and func_0B2F38 navigates
 *   the menu D_002F7ED8; the table D_001E4E18 holds label, requirement, help
 *   and item per entry. What the counted flags represent in the game is still
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0C5AF8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0C5AF8 */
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

extern unsigned char *D_001C4C2C;
extern unsigned int D_001C4C3C;
extern Menu D_002F7ED8;
extern UnlockEntry D_001E4E18[];

extern unsigned int func_0812C0(int mask);
extern int func_0B3C98(Menu *menu);
extern int func_129B70(unsigned int index, unsigned int value);
extern unsigned int func_0D03C0(void);
extern int func_0B2F38(Menu *menu, int pad);
extern int func_025B10(void);
extern int func_0AF8B0(int sound);
extern void func_0278E8(unsigned int bit);
extern int func_0B63E8(void);
extern void func_018E18(int state, int arg);
extern void func_0C6160(void);

static __inline__ unsigned int CountUnlocked(void)
{
    unsigned int count = 0;
    unsigned char *flags = D_001C4C2C + 0x8C0;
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

void func_0C5AF8(void)
{
    unsigned int pad;
    int ready;
    int unlocked;
    UnlockEntry *entry;

    pad = func_0812C0(0x6B10);
    entry = &D_001E4E18[D_002F7ED8.selected];
    D_001C4C3C = CountUnlocked();
    unlocked = D_001C4C3C >= entry->required;
    ready = func_0B3C98(&D_002F7ED8);
    if (unlocked) {
        func_129B70(0, entry->help);
    } else {
        func_129B70(0, 0xD);
    }
    if (func_0D03C0() != 0) {
        return;
    }
    if ((pad & 8) != 0) {
        func_0AF8B0(0);
        func_018E18(4, 0);
    } else if ((pad & 0x1000) != 0) {
        func_0AF8B0(0);
        if (func_0B63E8() == 0) {
            func_018E18(4, 0);
        }
    } else if ((pad & 0x4000) != 0) {
        if (ready != 0) {
            if (unlocked && (func_025B10() == 0 || entry->item != 0xE)) {
                func_0AF8B0(0xB);
                func_0278E8(entry->item);
            } else {
                func_0AF8B0(0xC);
            }
        }
    } else {
        func_0B2F38(&D_002F7ED8, pad);
    }
    func_0C6160();
}
