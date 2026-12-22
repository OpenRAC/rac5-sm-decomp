/* RAC5 role
 * Symbol: func_0A5DE0
 * Name: UpdateUnlockMenu
 * Kind: descriptive
 * Subsystem: Frontend / Unlock menu
 * Confidence: medium
 * Behavior: Per-frame update of a fourteen-entry menu. It counts the set
 *   bits in bytes 0x77 to 0x7C of the block at 0x8C0 of the save data, stores
 *   the count in D_001041C8, shows the help line of the selected entry when
 *   its requirement is met (0xD otherwise) and then handles the pad buttons:
 *   two buttons leave to state 4, one activates the entry's item with sound
 *   0xB or refuses with sound 0xC, and any other input moves the selection. It
 *   returns early while func_0B0690 is nonzero.
 * Evidence: func_067228 returns the filtered pad word, func_08F6B0 plays the
 *   menu sound, func_016950 changes the screen state and func_092C28 navigates
 *   the menu D_0019D8A8; the table D_00129FD8 holds label, requirement, help
 *   and item per entry. What the counted flags represent in the game is still
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0A5DE0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0A5DE0 */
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

extern unsigned char *D_00104194;
extern unsigned int D_001041C8;
extern Menu D_0019D8A8;
extern UnlockEntry D_00129FD8[];

extern unsigned int func_067228(int mask);
extern int func_093988(Menu *menu);
extern int func_0E3BC8(unsigned int index, unsigned int value);
extern unsigned int func_0B0690(void);
extern int func_092C28(Menu *menu, int pad);
extern int func_0229C8(void);
extern int func_08F6B0(int sound);
extern void func_0248F8(unsigned int bit);
extern int func_0964D8(void);
extern void func_016950(int state, int arg);
extern void func_0A6448(void);

static __inline__ unsigned int CountUnlocked(void)
{
    unsigned int count = 0;
    unsigned char *flags = D_00104194 + 0x8C0;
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

void func_0A5DE0(void)
{
    unsigned int pad;
    int ready;
    int unlocked;
    UnlockEntry *entry;

    pad = func_067228(0x6B10);
    entry = &D_00129FD8[D_0019D8A8.selected];
    D_001041C8 = CountUnlocked();
    unlocked = D_001041C8 >= entry->required;
    ready = func_093988(&D_0019D8A8);
    if (unlocked) {
        func_0E3BC8(0, entry->help);
    } else {
        func_0E3BC8(0, 0xD);
    }
    if (func_0B0690() != 0) {
        return;
    }
    if ((pad & 8) != 0) {
        func_08F6B0(0);
        func_016950(4, 0);
    } else if ((pad & 0x1000) != 0) {
        func_08F6B0(0);
        if (func_0964D8() == 0) {
            func_016950(4, 0);
        }
    } else if ((pad & 0x4000) != 0) {
        if (ready != 0) {
            if (unlocked && (func_0229C8() == 0 || entry->item != 0xE)) {
                func_08F6B0(0xB);
                func_0248F8(entry->item);
            } else {
                func_08F6B0(0xC);
            }
        }
    } else {
        func_092C28(&D_0019D8A8, pad);
    }
    func_0A6448();
}
