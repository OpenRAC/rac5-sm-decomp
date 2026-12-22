/* RAC5 role
 * Symbol: func_0CC1B0
 * Name: UpdateUnlockMenu
 * Kind: descriptive
 * Subsystem: Frontend / Unlock menu
 * Confidence: medium
 * Behavior: Per-frame update of a fourteen-entry menu. It counts the set
 *   bits in bytes 0x77 to 0x7C of the block at 0x8C0 of the save data, stores
 *   the count in D_001F3FBC, shows the help line of the selected entry when
 *   its requirement is met (0xD otherwise) and then handles the pad buttons:
 *   two buttons leave to state 4, one activates the entry's item with sound
 *   0xB or refuses with sound 0xC, and any other input moves the selection. It
 *   returns early while func_0D6A68 is nonzero.
 * Evidence: func_088020 returns the filtered pad word, func_0B6020 plays the
 *   menu sound, func_01A828 changes the screen state and func_0B96A8 navigates
 *   the menu D_0032C018; the table D_00214098 holds label, requirement, help
 *   and item per entry. What the counted flags represent in the game is still
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0CC1B0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0CC1B0 */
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

extern unsigned char *D_001F3FAC;
extern unsigned int D_001F3FBC;
extern Menu D_0032C018;
extern UnlockEntry D_00214098[];

extern unsigned int func_088020(int mask);
extern int func_0BA408(Menu *menu);
extern int func_134070(unsigned int index, unsigned int value);
extern unsigned int func_0D6A68(void);
extern int func_0B96A8(Menu *menu, int pad);
extern int func_0282D8(void);
extern int func_0B6020(int sound);
extern void func_02A3A8(unsigned int bit);
extern int func_0BCB20(void);
extern void func_01A828(int state, int arg);
extern void func_0CC818(void);

static __inline__ unsigned int CountUnlocked(void)
{
    unsigned int count = 0;
    unsigned char *flags = D_001F3FAC + 0x8C0;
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

void func_0CC1B0(void)
{
    unsigned int pad;
    int ready;
    int unlocked;
    UnlockEntry *entry;

    pad = func_088020(0x6B10);
    entry = &D_00214098[D_0032C018.selected];
    D_001F3FBC = CountUnlocked();
    unlocked = D_001F3FBC >= entry->required;
    ready = func_0BA408(&D_0032C018);
    if (unlocked) {
        func_134070(0, entry->help);
    } else {
        func_134070(0, 0xD);
    }
    if (func_0D6A68() != 0) {
        return;
    }
    if ((pad & 8) != 0) {
        func_0B6020(0);
        func_01A828(4, 0);
    } else if ((pad & 0x1000) != 0) {
        func_0B6020(0);
        if (func_0BCB20() == 0) {
            func_01A828(4, 0);
        }
    } else if ((pad & 0x4000) != 0) {
        if (ready != 0) {
            if (unlocked && (func_0282D8() == 0 || entry->item != 0xE)) {
                func_0B6020(0xB);
                func_02A3A8(entry->item);
            } else {
                func_0B6020(0xC);
            }
        }
    } else {
        func_0B96A8(&D_0032C018, pad);
    }
    func_0CC818();
}
