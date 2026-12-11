/* LEVEL_22:0x0B2F58 -- copy of the LEVEL_01_0C4AA8.c source, with this module's local names: handle menu input (close, confirm, two-way page toggle, otherwise pass the buttons on), then show the current entry's slot. */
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

extern struct Menu D_0027F0A0;
extern struct MenuSlot *D_0027F1A0[];
extern unsigned int D_00170600[];
extern int D_0015FE88;
extern unsigned int func_079438(int);
extern int func_0A4570(int);
extern int func_0AAFD0(void);
extern void func_016E40(int, int);
extern int func_0A7B50(struct Menu *, int);
extern struct MenuEntry *func_0A88B0(struct Menu *);
extern int func_10B540(unsigned int, unsigned int);

void func_0C4AA8(void)
{
    unsigned int buttons = func_079438(0x6b10);
    struct MenuEntry *entry;
    struct MenuSlot *slot;

    if (buttons & 8) {
        func_0A4570(0);
        func_016E40(4, 0);
    } else if (buttons & 0x1000) {
        func_0A4570(0);
        if (!func_0AAFD0()) {
            func_0A4570(7);
            func_016E40(4, 0);
        }
    } else if (buttons & 0x100) {
        int next = D_0015FE88 - 1;
        D_0015FE88 = next;
        if ((unsigned int)next >= 2)
            D_0015FE88 = 1;
    } else if (buttons & 0x200) {
        int next = D_0015FE88 + 1;
        D_0015FE88 = next;
        if ((unsigned int)next >= 2)
            D_0015FE88 = 1;
    } else {
        func_0A7B50(&D_0027F0A0, buttons);
    }

    entry = func_0A88B0(&D_0027F0A0);
    if (entry) {
        slot = D_0027F1A0[entry->slot];
        if (slot->value) {
            func_10B540(0, D_00170600[slot->selected - 1]);
            func_10B540(1, slot->value);
        }
    }
}
