/* RAC5 role
 * Symbol: func_0CE210
 * Name: UpdateUnlockMenu
 * Kind: descriptive
 * Subsystem: Frontend / Unlock menu
 * Confidence: medium
 * Behavior: Per-frame update of a fourteen-entry menu. It counts the set
 *   bits in bytes 0x77 to 0x7C of the block at 0x8C0 of the save data, stores
 *   the count in D_002082BC, shows the help line of the selected entry when
 *   its requirement is met (0xD otherwise) and then handles the pad buttons:
 *   two buttons leave to state 4, one activates the entry's item with sound
 *   0xB or refuses with sound 0xC, and any other input moves the selection. It
 *   returns early while func_0D8AC8 is nonzero.
 * Evidence: func_08A0F0 returns the filtered pad word, func_0B8080 plays the
 *   menu sound, func_01AEE8 changes the screen state and func_0BB708 navigates
 *   the menu D_00341918; the table D_00228D98 holds label, requirement, help
 *   and item per entry. What the counted flags represent in the game is still
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0CE210; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0CE210 */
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

extern unsigned char *D_002082AC;
extern unsigned int D_002082BC;
extern Menu D_00341918;
extern UnlockEntry D_00228D98[];

extern unsigned int func_08A0F0(int mask);
extern int func_0BC468(Menu *menu);
extern int func_137070(unsigned int index, unsigned int value);
extern unsigned int func_0D8AC8(void);
extern int func_0BB708(Menu *menu, int pad);
extern int func_028638(void);
extern int func_0B8080(int sound);
extern void func_02A6E8(unsigned int bit);
extern int func_0BEB80(void);
extern void func_01AEE8(int state, int arg);
extern void func_0CE878(void);

static __inline__ unsigned int CountUnlocked(void)
{
    unsigned int count = 0;
    unsigned char *flags = D_002082AC + 0x8C0;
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

void func_0CE210(void)
{
    unsigned int pad;
    int ready;
    int unlocked;
    UnlockEntry *entry;

    pad = func_08A0F0(0x6B10);
    entry = &D_00228D98[D_00341918.selected];
    D_002082BC = CountUnlocked();
    unlocked = D_002082BC >= entry->required;
    ready = func_0BC468(&D_00341918);
    if (unlocked) {
        func_137070(0, entry->help);
    } else {
        func_137070(0, 0xD);
    }
    if (func_0D8AC8() != 0) {
        return;
    }
    if ((pad & 8) != 0) {
        func_0B8080(0);
        func_01AEE8(4, 0);
    } else if ((pad & 0x1000) != 0) {
        func_0B8080(0);
        if (func_0BEB80() == 0) {
            func_01AEE8(4, 0);
        }
    } else if ((pad & 0x4000) != 0) {
        if (ready != 0) {
            if (unlocked && (func_028638() == 0 || entry->item != 0xE)) {
                func_0B8080(0xB);
                func_02A6E8(entry->item);
            } else {
                func_0B8080(0xC);
            }
        }
    } else {
        func_0BB708(&D_00341918, pad);
    }
    func_0CE878();
}
