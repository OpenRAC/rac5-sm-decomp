/* LEVEL_17:0x0B34F8 -- copy of the LEVEL_01_0C4AA8.c source, with this module's local names: handle menu input (close, confirm, two-way page toggle, otherwise pass the buttons on), then show the current entry's slot. */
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

extern struct Menu D_00268720;
extern struct MenuSlot *D_00268820[];
extern unsigned int D_001BB340[];
extern int D_001A2180;
extern unsigned int func_07A030(int);
extern int func_0A4590(int);
extern int func_0AB4E8(void);
extern void func_018518(int, int);
extern int func_0A7C38(struct Menu *, int);
extern struct MenuEntry *func_0A8998(struct Menu *);
extern int func_110358(unsigned int, unsigned int);

void func_0C4AA8(void)
{
    unsigned int buttons = func_07A030(0x6b10);
    struct MenuEntry *entry;
    struct MenuSlot *slot;

    if (buttons & 8) {
        func_0A4590(0);
        func_018518(4, 0);
    } else if (buttons & 0x1000) {
        func_0A4590(0);
        if (!func_0AB4E8()) {
            func_0A4590(7);
            func_018518(4, 0);
        }
    } else if (buttons & 0x100) {
        int next = D_001A2180 - 1;
        D_001A2180 = next;
        if ((unsigned int)next >= 2)
            D_001A2180 = 1;
    } else if (buttons & 0x200) {
        int next = D_001A2180 + 1;
        D_001A2180 = next;
        if ((unsigned int)next >= 2)
            D_001A2180 = 1;
    } else {
        func_0A7C38(&D_00268720, buttons);
    }

    entry = func_0A8998(&D_00268720);
    if (entry) {
        slot = D_00268820[entry->slot];
        if (slot->value) {
            func_110358(0, D_001BB340[slot->selected - 1]);
            func_110358(1, slot->value);
        }
    }
}
