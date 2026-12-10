/* LEVEL_19:0x0B3890 -- copy of the LEVEL_01_0C4AA8.c source, with this module's local names: handle menu input (close, confirm, two-way page toggle, otherwise pass the buttons on), then show the current entry's slot. */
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

extern struct Menu D_002775A0;
extern struct MenuSlot *D_002776A0[];
extern unsigned int D_001C90C0[];
extern int D_001AFD00;
extern unsigned int func_079AA0(int);
extern int func_0A4928(int);
extern int func_0AB880(void);
extern void func_018898(int, int);
extern int func_0A7FD0(struct Menu *, int);
extern struct MenuEntry *func_0A8D30(struct Menu *);
extern int func_111480(unsigned int, unsigned int);

void func_0C4AA8(void)
{
    unsigned int buttons = func_079AA0(0x6b10);
    struct MenuEntry *entry;
    struct MenuSlot *slot;

    if (buttons & 8) {
        func_0A4928(0);
        func_018898(4, 0);
    } else if (buttons & 0x1000) {
        func_0A4928(0);
        if (!func_0AB880()) {
            func_0A4928(7);
            func_018898(4, 0);
        }
    } else if (buttons & 0x100) {
        int next = D_001AFD00 - 1;
        D_001AFD00 = next;
        if ((unsigned int)next >= 2)
            D_001AFD00 = 1;
    } else if (buttons & 0x200) {
        int next = D_001AFD00 + 1;
        D_001AFD00 = next;
        if ((unsigned int)next >= 2)
            D_001AFD00 = 1;
    } else {
        func_0A7FD0(&D_002775A0, buttons);
    }

    entry = func_0A8D30(&D_002775A0);
    if (entry) {
        slot = D_002776A0[entry->slot];
        if (slot->value) {
            func_111480(0, D_001C90C0[slot->selected - 1]);
            func_111480(1, slot->value);
        }
    }
}
