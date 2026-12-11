/* LEVEL_23:0x0BB848 -- copy of the LEVEL_01_0C4AA8.c source, with this module's local names: handle menu input (close, confirm, two-way page toggle, otherwise pass the buttons on), then show the current entry's slot. */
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

extern struct Menu D_002FA920;
extern struct MenuSlot *D_002FAA20[];
extern unsigned int D_001E6300[];
extern int D_001D3F08;
extern unsigned int func_07DEE0(int);
extern int func_0ACDE8(int);
extern int func_0B38C0(void);
extern void func_019338(int, int);
extern int func_0B0440(struct Menu *, int);
extern struct MenuEntry *func_0B11A0(struct Menu *);
extern int func_1257E8(unsigned int, unsigned int);

void func_0C4AA8(void)
{
    unsigned int buttons = func_07DEE0(0x6b10);
    struct MenuEntry *entry;
    struct MenuSlot *slot;

    if (buttons & 8) {
        func_0ACDE8(0);
        func_019338(4, 0);
    } else if (buttons & 0x1000) {
        func_0ACDE8(0);
        if (!func_0B38C0()) {
            func_0ACDE8(7);
            func_019338(4, 0);
        }
    } else if (buttons & 0x100) {
        int next = D_001D3F08 - 1;
        D_001D3F08 = next;
        if ((unsigned int)next >= 2)
            D_001D3F08 = 1;
    } else if (buttons & 0x200) {
        int next = D_001D3F08 + 1;
        D_001D3F08 = next;
        if ((unsigned int)next >= 2)
            D_001D3F08 = 1;
    } else {
        func_0B0440(&D_002FA920, buttons);
    }

    entry = func_0B11A0(&D_002FA920);
    if (entry) {
        slot = D_002FAA20[entry->slot];
        if (slot->value) {
            func_1257E8(0, D_001E6300[slot->selected - 1]);
            func_1257E8(1, slot->value);
        }
    }
}
