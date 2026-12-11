/* LEVEL_04:0x0CA2C0 -- copy of the LEVEL_01_0C4AA8.c source, with this module's local names: handle menu input (close, confirm, two-way page toggle, otherwise pass the buttons on), then show the current entry's slot. */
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

extern struct Menu D_00343CE0;
extern struct MenuSlot *D_00343DE0[];
extern unsigned int D_0022CB00[];
extern int D_00219FC8;
extern unsigned int func_08B2B8(int);
extern int func_0BB828(int);
extern int func_0C2338(void);
extern void func_01A4A8(int, int);
extern int func_0BEE88(struct Menu *, int);
extern struct MenuEntry *func_0BFBE8(struct Menu *);
extern int func_1404F0(unsigned int, unsigned int);

void func_0C4AA8(void)
{
    unsigned int buttons = func_08B2B8(0x6b10);
    struct MenuEntry *entry;
    struct MenuSlot *slot;

    if (buttons & 8) {
        func_0BB828(0);
        func_01A4A8(4, 0);
    } else if (buttons & 0x1000) {
        func_0BB828(0);
        if (!func_0C2338()) {
            func_0BB828(7);
            func_01A4A8(4, 0);
        }
    } else if (buttons & 0x100) {
        int next = D_00219FC8 - 1;
        D_00219FC8 = next;
        if ((unsigned int)next >= 2)
            D_00219FC8 = 1;
    } else if (buttons & 0x200) {
        int next = D_00219FC8 + 1;
        D_00219FC8 = next;
        if ((unsigned int)next >= 2)
            D_00219FC8 = 1;
    } else {
        func_0BEE88(&D_00343CE0, buttons);
    }

    entry = func_0BFBE8(&D_00343CE0);
    if (entry) {
        slot = D_00343DE0[entry->slot];
        if (slot->value) {
            func_1404F0(0, D_0022CB00[slot->selected - 1]);
            func_1404F0(1, slot->value);
        }
    }
}
