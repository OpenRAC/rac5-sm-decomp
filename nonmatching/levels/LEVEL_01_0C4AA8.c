/* USA LEVEL_01.REL:0x0C4AA8, 292 bytes. Dispatches menu input, adjusts the selected slot, and applies the two nonzero-slot settings.
 * Pinned GCC -O2 -G0 with GNU EE as and SN ld: 300 linked bytes,
 * 50 differing words by position, first differing byte +0x35.
 * Reopen when the next source hypothesis can be tested. Recover the shared unsigned clamp without merging the two input tests.
 */

struct Menu;
struct MenuEntry {
    char unknown[0xd4];
    int slot;
};
struct MenuSlot {
    char unknown[0x30];
    int selected;
    unsigned int value;
};

extern struct Menu D_003294E0;
extern struct MenuSlot *D_003295E0[];
extern unsigned int D_00213180[];
extern int D_00200B08;
extern unsigned int func_088020(int);
extern int func_0B6020(int);
extern int func_0BCB20(void);
extern void func_01A828(int, int);
extern int func_0B96A8(struct Menu *, int);
extern struct MenuEntry *func_0BA408(struct Menu *);
extern int func_134070(unsigned int, unsigned int);

void func_0C4AA8(void)
{
    unsigned int buttons = func_088020(0x6b10);
    struct MenuEntry *entry;
    struct MenuSlot *slot;

    if (buttons & 8) {
        func_0B6020(0);
        func_01A828(4, 0);
    } else if (buttons & 0x1000) {
        func_0B6020(0);
        if (!func_0BCB20()) {
            func_0B6020(7);
            func_01A828(4, 0);
        }
    } else if (buttons & 0x300) {
        int next = (buttons & 0x100) ? D_00200B08 - 1 : D_00200B08 + 1;
        D_00200B08 = next;
        if ((unsigned int)next >= 2)
            D_00200B08 = 1;
    } else {
        func_0B96A8(&D_003294E0, buttons);
    }

    entry = func_0BA408(&D_003294E0);
    if (entry) {
        slot = D_003295E0[entry->slot];
        if (slot->value) {
            func_134070(0, D_00213180[slot->selected - 1]);
            func_134070(1, slot->value);
        }
    }
}
