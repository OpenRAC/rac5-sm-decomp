/* RAC5 role
 * Symbol: func_0D2B40
 * Name: UpdateUnlockMenu
 * Kind: descriptive
 * Subsystem: Frontend / Unlock menu
 * Confidence: medium
 * Behavior: Per-frame update of a fourteen-entry menu. It counts the set
 *   bits in bytes 0x77 to 0x7C of the block at 0x8C0 of the save data, stores
 *   the count in D_00208C3C, shows the help line of the selected entry when
 *   its requirement is met (0xD otherwise) and then handles the pad buttons:
 *   two buttons leave to state 4, one activates the entry's item with sound
 *   0xB or refuses with sound 0xC, and any other input moves the selection. It
 *   returns early while func_0DD3F8 is nonzero.
 * Evidence: func_08E950 returns the filtered pad word, func_0BC930 plays the
 *   menu sound, func_01B188 changes the screen state and func_0BFFB8 navigates
 *   the menu D_00343518; the table D_00229018 holds label, requirement, help
 *   and item per entry. What the counted flags represent in the game is still
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0D2B40; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0D2B40 */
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

extern unsigned char *D_00208C2C;
extern unsigned int D_00208C3C;
extern Menu D_00343518;
extern UnlockEntry D_00229018[];

extern unsigned int func_08E950(int mask);
extern int func_0C0D18(Menu *menu);
extern int func_13A420(unsigned int index, unsigned int value);
extern unsigned int func_0DD3F8(void);
extern int func_0BFFB8(Menu *menu, int pad);
extern int func_028AC0(void);
extern int func_0BC930(int sound);
extern void func_02AB70(unsigned int bit);
extern int func_0C3430(void);
extern void func_01B188(int state, int arg);
extern void func_0D31A8(void);

static __inline__ unsigned int CountUnlocked(void)
{
    unsigned int count = 0;
    unsigned char *flags = D_00208C2C + 0x8C0;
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

void func_0D2B40(void)
{
    unsigned int pad;
    int ready;
    int unlocked;
    UnlockEntry *entry;

    pad = func_08E950(0x6B10);
    entry = &D_00229018[D_00343518.selected];
    D_00208C3C = CountUnlocked();
    unlocked = D_00208C3C >= entry->required;
    ready = func_0C0D18(&D_00343518);
    if (unlocked) {
        func_13A420(0, entry->help);
    } else {
        func_13A420(0, 0xD);
    }
    if (func_0DD3F8() != 0) {
        return;
    }
    if ((pad & 8) != 0) {
        func_0BC930(0);
        func_01B188(4, 0);
    } else if ((pad & 0x1000) != 0) {
        func_0BC930(0);
        if (func_0C3430() == 0) {
            func_01B188(4, 0);
        }
    } else if ((pad & 0x4000) != 0) {
        if (ready != 0) {
            if (unlocked && (func_028AC0() == 0 || entry->item != 0xE)) {
                func_0BC930(0xB);
                func_02AB70(entry->item);
            } else {
                func_0BC930(0xC);
            }
        }
    } else {
        func_0BFFB8(&D_00343518, pad);
    }
    func_0D31A8();
}
