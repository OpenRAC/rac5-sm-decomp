/* RAC5 role
 * Symbol: func_0D1A48
 * Name: UpdateUnlockMenu
 * Kind: descriptive
 * Subsystem: Frontend / Unlock menu
 * Confidence: medium
 * Behavior: Per-frame update of a fourteen-entry menu. It counts the set
 *   bits in bytes 0x77 to 0x7C of the block at 0x8C0 of the save data, stores
 *   the count in D_0020D13C, shows the help line of the selected entry when
 *   its requirement is met (0xD otherwise) and then handles the pad buttons:
 *   two buttons leave to state 4, one activates the entry's item with sound
 *   0xB or refuses with sound 0xC, and any other input moves the selection. It
 *   returns early while func_0DC318 is nonzero.
 * Evidence: func_08B2B8 returns the filtered pad word, func_0BB828 plays the
 *   menu sound, func_01A4A8 changes the screen state and func_0BEE88 navigates
 *   the menu D_00346818; the table D_0022DA18 holds label, requirement, help
 *   and item per entry. What the counted flags represent in the game is still
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0D1A48; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0D1A48 */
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

extern unsigned char *D_0020D12C;
extern unsigned int D_0020D13C;
extern Menu D_00346818;
extern UnlockEntry D_0022DA18[];

extern unsigned int func_08B2B8(int mask);
extern int func_0BFBE8(Menu *menu);
extern int func_1404F0(unsigned int index, unsigned int value);
extern unsigned int func_0DC318(void);
extern int func_0BEE88(Menu *menu, int pad);
extern int func_027F40(void);
extern int func_0BB828(int sound);
extern void func_029E50(unsigned int bit);
extern int func_0C2338(void);
extern void func_01A4A8(int state, int arg);
extern void func_0D20B0(void);

static __inline__ unsigned int CountUnlocked(void)
{
    unsigned int count = 0;
    unsigned char *flags = D_0020D12C + 0x8C0;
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

void func_0D1A48(void)
{
    unsigned int pad;
    int ready;
    int unlocked;
    UnlockEntry *entry;

    pad = func_08B2B8(0x6B10);
    entry = &D_0022DA18[D_00346818.selected];
    D_0020D13C = CountUnlocked();
    unlocked = D_0020D13C >= entry->required;
    ready = func_0BFBE8(&D_00346818);
    if (unlocked) {
        func_1404F0(0, entry->help);
    } else {
        func_1404F0(0, 0xD);
    }
    if (func_0DC318() != 0) {
        return;
    }
    if ((pad & 8) != 0) {
        func_0BB828(0);
        func_01A4A8(4, 0);
    } else if ((pad & 0x1000) != 0) {
        func_0BB828(0);
        if (func_0C2338() == 0) {
            func_01A4A8(4, 0);
        }
    } else if ((pad & 0x4000) != 0) {
        if (ready != 0) {
            if (unlocked && (func_027F40() == 0 || entry->item != 0xE)) {
                func_0BB828(0xB);
                func_029E50(entry->item);
            } else {
                func_0BB828(0xC);
            }
        }
    } else {
        func_0BEE88(&D_00346818, pad);
    }
    func_0D20B0();
}
