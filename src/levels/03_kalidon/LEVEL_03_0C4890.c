/* LEVEL_03:0x0C4890 -- copy of the LEVEL_01_0C4AA8.c source, with this module's local names: handle menu input (close, confirm, two-way page toggle, otherwise pass the buttons on), then show the current entry's slot. */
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

extern struct Menu D_00344360;
extern struct MenuSlot *D_00344460[];
extern unsigned int D_0022C080[];
extern int D_00219188;
extern unsigned int func_087E78(int);
extern int func_0B5E08(int);
extern int func_0BC908(void);
extern void func_01A590(int, int);
extern int func_0B9490(struct Menu *, int);
extern struct MenuEntry *func_0BA1F0(struct Menu *);
extern int func_132438(unsigned int, unsigned int);

void func_0C4AA8(void)
{
    unsigned int buttons = func_087E78(0x6b10);
    struct MenuEntry *entry;
    struct MenuSlot *slot;

    if (buttons & 8) {
        func_0B5E08(0);
        func_01A590(4, 0);
    } else if (buttons & 0x1000) {
        func_0B5E08(0);
        if (!func_0BC908()) {
            func_0B5E08(7);
            func_01A590(4, 0);
        }
    } else if (buttons & 0x100) {
        int next = D_00219188 - 1;
        D_00219188 = next;
        if ((unsigned int)next >= 2)
            D_00219188 = 1;
    } else if (buttons & 0x200) {
        int next = D_00219188 + 1;
        D_00219188 = next;
        if ((unsigned int)next >= 2)
            D_00219188 = 1;
    } else {
        func_0B9490(&D_00344360, buttons);
    }

    entry = func_0BA1F0(&D_00344360);
    if (entry) {
        slot = D_00344460[entry->slot];
        if (slot->value) {
            func_132438(0, D_0022C080[slot->selected - 1]);
            func_132438(1, slot->value);
        }
    }
}
