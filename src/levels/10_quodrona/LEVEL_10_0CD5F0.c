/* RAC5 role
 * Symbol: func_0CD5F0
 * Name: UpdateUnlockMenu
 * Kind: descriptive
 * Subsystem: Frontend / Unlock menu
 * Confidence: medium
 * Behavior: Per-frame update of a fourteen-entry menu. It counts the set
 *   bits in bytes 0x77 to 0x7C of the block at 0x8C0 of the save data, stores
 *   the count in D_001FCFBC, shows the help line of the selected entry when
 *   its requirement is met (0xD otherwise) and then handles the pad buttons:
 *   two buttons leave to state 4, one activates the entry's item with sound
 *   0xB or refuses with sound 0xC, and any other input moves the selection. It
 *   returns early while func_0D7EA8 is nonzero.
 * Evidence: func_088388 returns the filtered pad word, func_0B71F8 plays the
 *   menu sound, func_019EA8 changes the screen state and func_0BA9F0 navigates
 *   the menu D_00335418; the table D_0021D018 holds label, requirement, help
 *   and item per entry. What the counted flags represent in the game is still
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0CD5F0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0CD5F0 */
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

extern unsigned char *D_001FCFAC;
extern unsigned int D_001FCFBC;
extern Menu D_00335418;
extern UnlockEntry D_0021D018[];

extern unsigned int func_088388(int mask);
extern int func_0BB750(Menu *menu);
extern int func_131EF0(unsigned int index, unsigned int value);
extern unsigned int func_0D7EA8(void);
extern int func_0BA9F0(Menu *menu, int pad);
extern int func_027BE0(void);
extern int func_0B71F8(int sound);
extern void func_02A180(unsigned int bit);
extern int func_0BDE70(void);
extern void func_019EA8(int state, int arg);
extern void func_0CDC58(void);

static __inline__ unsigned int CountUnlocked(void)
{
    unsigned int count = 0;
    unsigned char *flags = D_001FCFAC + 0x8C0;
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

void func_0CD5F0(void)
{
    unsigned int pad;
    int ready;
    int unlocked;
    UnlockEntry *entry;

    pad = func_088388(0x6B10);
    entry = &D_0021D018[D_00335418.selected];
    D_001FCFBC = CountUnlocked();
    unlocked = D_001FCFBC >= entry->required;
    ready = func_0BB750(&D_00335418);
    if (unlocked) {
        func_131EF0(0, entry->help);
    } else {
        func_131EF0(0, 0xD);
    }
    if (func_0D7EA8() != 0) {
        return;
    }
    if ((pad & 8) != 0) {
        func_0B71F8(0);
        func_019EA8(4, 0);
    } else if ((pad & 0x1000) != 0) {
        func_0B71F8(0);
        if (func_0BDE70() == 0) {
            func_019EA8(4, 0);
        }
    } else if ((pad & 0x4000) != 0) {
        if (ready != 0) {
            if (unlocked && (func_027BE0() == 0 || entry->item != 0xE)) {
                func_0B71F8(0xB);
                func_02A180(entry->item);
            } else {
                func_0B71F8(0xC);
            }
        }
    } else {
        func_0BA9F0(&D_00335418, pad);
    }
    func_0CDC58();
}
