/* RAC5 role
 * Symbol: func_0CA758
 * Name: UpdateUnlockMenu
 * Kind: descriptive
 * Subsystem: Frontend / Unlock menu
 * Confidence: medium
 * Behavior: Per-frame update of a fourteen-entry menu. It counts the set
 *   bits in bytes 0x77 to 0x7C of the block at 0x8C0 of the save data, stores
 *   the count in D_001E333C, shows the help line of the selected entry when
 *   its requirement is met (0xD otherwise) and then handles the pad buttons:
 *   two buttons leave to state 4, one activates the entry's item with sound
 *   0xB or refuses with sound 0xC, and any other input moves the selection. It
 *   returns early while func_0D5010 is nonzero.
 * Evidence: func_085978 returns the filtered pad word, func_0B45C8 plays the
 *   menu sound, func_019DC0 changes the screen state and func_0B7C50 navigates
 *   the menu D_00317ED8; the table D_00202F98 holds label, requirement, help
 *   and item per entry. What the counted flags represent in the game is still
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0CA758; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0CA758 */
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

extern unsigned char *D_001E332C;
extern unsigned int D_001E333C;
extern Menu D_00317ED8;
extern UnlockEntry D_00202F98[];

extern unsigned int func_085978(int mask);
extern int func_0B89B0(Menu *menu);
extern int func_12F9E8(unsigned int index, unsigned int value);
extern unsigned int func_0D5010(void);
extern int func_0B7C50(Menu *menu, int pad);
extern int func_0270F0(void);
extern int func_0B45C8(int sound);
extern void func_029020(unsigned int bit);
extern int func_0BB0C8(void);
extern void func_019DC0(int state, int arg);
extern void func_0CADC0(void);

static __inline__ unsigned int CountUnlocked(void)
{
    unsigned int count = 0;
    unsigned char *flags = D_001E332C + 0x8C0;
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

void func_0CA758(void)
{
    unsigned int pad;
    int ready;
    int unlocked;
    UnlockEntry *entry;

    pad = func_085978(0x6B10);
    entry = &D_00202F98[D_00317ED8.selected];
    D_001E333C = CountUnlocked();
    unlocked = D_001E333C >= entry->required;
    ready = func_0B89B0(&D_00317ED8);
    if (unlocked) {
        func_12F9E8(0, entry->help);
    } else {
        func_12F9E8(0, 0xD);
    }
    if (func_0D5010() != 0) {
        return;
    }
    if ((pad & 8) != 0) {
        func_0B45C8(0);
        func_019DC0(4, 0);
    } else if ((pad & 0x1000) != 0) {
        func_0B45C8(0);
        if (func_0BB0C8() == 0) {
            func_019DC0(4, 0);
        }
    } else if ((pad & 0x4000) != 0) {
        if (ready != 0) {
            if (unlocked && (func_0270F0() == 0 || entry->item != 0xE)) {
                func_0B45C8(0xB);
                func_029020(entry->item);
            } else {
                func_0B45C8(0xC);
            }
        }
    } else {
        func_0B7C50(&D_00317ED8, pad);
    }
    func_0CADC0();
}
