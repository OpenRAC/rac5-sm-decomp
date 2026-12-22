/* RAC5 role
 * Symbol: func_0BA888
 * Name: UpdateUnlockMenu
 * Kind: descriptive
 * Subsystem: Frontend / Unlock menu
 * Confidence: medium
 * Behavior: Per-frame update of a fourteen-entry menu. It counts the set
 *   bits in bytes 0x77 to 0x7C of the block at 0x8C0 of the save data, stores
 *   the count in D_001A2F68, shows the help line of the selected entry when
 *   its requirement is met (0xD otherwise) and then handles the pad buttons:
 *   two buttons leave to state 4, one activates the entry's item with sound
 *   0xB or refuses with sound 0xC, and any other input moves the selection. It
 *   returns early while func_0C5138 is nonzero.
 * Evidence: func_078F38 returns the filtered pad word, func_0A40A8 plays the
 *   menu sound, func_0181E0 changes the screen state and func_0A76D0 navigates
 *   the menu D_0027A3E8; the table D_001CA4D8 holds label, requirement, help
 *   and item per entry. What the counted flags represent in the game is still
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0BA888; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0BA888 */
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

extern unsigned char *D_001A2F34;
extern unsigned int D_001A2F68;
extern Menu D_0027A3E8;
extern UnlockEntry D_001CA4D8[];

extern unsigned int func_078F38(int mask);
extern int func_0A8430(Menu *menu);
extern int func_10FA90(unsigned int index, unsigned int value);
extern unsigned int func_0C5138(void);
extern int func_0A76D0(Menu *menu, int pad);
extern int func_025458(void);
extern int func_0A40A8(int sound);
extern void func_0273A0(unsigned int bit);
extern int func_0AAF80(void);
extern void func_0181E0(int state, int arg);
extern void func_0BAEF0(void);

static __inline__ unsigned int CountUnlocked(void)
{
    unsigned int count = 0;
    unsigned char *flags = D_001A2F34 + 0x8C0;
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

void func_0BA888(void)
{
    unsigned int pad;
    int ready;
    int unlocked;
    UnlockEntry *entry;

    pad = func_078F38(0x6B10);
    entry = &D_001CA4D8[D_0027A3E8.selected];
    D_001A2F68 = CountUnlocked();
    unlocked = D_001A2F68 >= entry->required;
    ready = func_0A8430(&D_0027A3E8);
    if (unlocked) {
        func_10FA90(0, entry->help);
    } else {
        func_10FA90(0, 0xD);
    }
    if (func_0C5138() != 0) {
        return;
    }
    if ((pad & 8) != 0) {
        func_0A40A8(0);
        func_0181E0(4, 0);
    } else if ((pad & 0x1000) != 0) {
        func_0A40A8(0);
        if (func_0AAF80() == 0) {
            func_0181E0(4, 0);
        }
    } else if ((pad & 0x4000) != 0) {
        if (ready != 0) {
            if (unlocked && (func_025458() == 0 || entry->item != 0xE)) {
                func_0A40A8(0xB);
                func_0273A0(entry->item);
            } else {
                func_0A40A8(0xC);
            }
        }
    } else {
        func_0A76D0(&D_0027A3E8, pad);
    }
    func_0BAEF0();
}
