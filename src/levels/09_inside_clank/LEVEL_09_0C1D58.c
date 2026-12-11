/* LEVEL_09:0x0C1D58 -- copy of the LEVEL_01_0C4AA8.c source, with this module's local names: handle menu input (close, confirm, two-way page toggle, otherwise pass the buttons on), then show the current entry's slot. */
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

extern struct Menu D_00310C60;
extern struct MenuSlot *D_00310D60[];
extern unsigned int D_001FCD80[];
extern int D_001EA908;
extern unsigned int func_0849D8(int);
extern int func_0B32D0(int);
extern int func_0B9DD0(void);
extern void func_019C18(int, int);
extern int func_0B6958(struct Menu *, int);
extern struct MenuEntry *func_0B76B8(struct Menu *);
extern int func_12D008(unsigned int, unsigned int);

void func_0C4AA8(void)
{
    unsigned int buttons = func_0849D8(0x6b10);
    struct MenuEntry *entry;
    struct MenuSlot *slot;

    if (buttons & 8) {
        func_0B32D0(0);
        func_019C18(4, 0);
    } else if (buttons & 0x1000) {
        func_0B32D0(0);
        if (!func_0B9DD0()) {
            func_0B32D0(7);
            func_019C18(4, 0);
        }
    } else if (buttons & 0x100) {
        int next = D_001EA908 - 1;
        D_001EA908 = next;
        if ((unsigned int)next >= 2)
            D_001EA908 = 1;
    } else if (buttons & 0x200) {
        int next = D_001EA908 + 1;
        D_001EA908 = next;
        if ((unsigned int)next >= 2)
            D_001EA908 = 1;
    } else {
        func_0B6958(&D_00310C60, buttons);
    }

    entry = func_0B76B8(&D_00310C60);
    if (entry) {
        slot = D_00310D60[entry->slot];
        if (slot->value) {
            func_12D008(0, D_001FCD80[slot->selected - 1]);
            func_12D008(1, slot->value);
        }
    }
}
