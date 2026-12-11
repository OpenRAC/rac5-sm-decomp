/* LEVEL_02:0x0CB3B8 -- copy of the LEVEL_01_0C4AA8.c source, with this module's local names: handle menu input (close, confirm, two-way page toggle, otherwise pass the buttons on), then show the current entry's slot. */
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

extern struct Menu D_003409E0;
extern struct MenuSlot *D_00340AE0[];
extern unsigned int D_00228100[];
extern int D_00215AC8;
extern unsigned int func_08E950(int);
extern int func_0BC930(int);
extern int func_0C3430(void);
extern void func_01B188(int, int);
extern int func_0BFFB8(struct Menu *, int);
extern struct MenuEntry *func_0C0D18(struct Menu *);
extern int func_13A420(unsigned int, unsigned int);

void func_0C4AA8(void)
{
    unsigned int buttons = func_08E950(0x6b10);
    struct MenuEntry *entry;
    struct MenuSlot *slot;

    if (buttons & 8) {
        func_0BC930(0);
        func_01B188(4, 0);
    } else if (buttons & 0x1000) {
        func_0BC930(0);
        if (!func_0C3430()) {
            func_0BC930(7);
            func_01B188(4, 0);
        }
    } else if (buttons & 0x100) {
        int next = D_00215AC8 - 1;
        D_00215AC8 = next;
        if ((unsigned int)next >= 2)
            D_00215AC8 = 1;
    } else if (buttons & 0x200) {
        int next = D_00215AC8 + 1;
        D_00215AC8 = next;
        if ((unsigned int)next >= 2)
            D_00215AC8 = 1;
    } else {
        func_0BFFB8(&D_003409E0, buttons);
    }

    entry = func_0C0D18(&D_003409E0);
    if (entry) {
        slot = D_00340AE0[entry->slot];
        if (slot->value) {
            func_13A420(0, D_00228100[slot->selected - 1]);
            func_13A420(1, slot->value);
        }
    }
}
