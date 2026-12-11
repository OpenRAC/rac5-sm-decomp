/* LEVEL_06:0x0BF3A8 -- copy of the LEVEL_01_0C4AA8.c source, with this module's local names: handle menu input (close, confirm, two-way page toggle, otherwise pass the buttons on), then show the current entry's slot. */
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

extern struct Menu D_00316260;
extern struct MenuSlot *D_00316360[];
extern unsigned int D_00202000[];
extern int D_001EFA08;
extern unsigned int func_080E98(int);
extern int func_0B0848(int);
extern int func_0B7420(void);
extern void func_019028(int, int);
extern int func_0B3FA8(struct Menu *, int);
extern struct MenuEntry *func_0B4D08(struct Menu *);
extern int func_12A740(unsigned int, unsigned int);

void func_0C4AA8(void)
{
    unsigned int buttons = func_080E98(0x6b10);
    struct MenuEntry *entry;
    struct MenuSlot *slot;

    if (buttons & 8) {
        func_0B0848(0);
        func_019028(4, 0);
    } else if (buttons & 0x1000) {
        func_0B0848(0);
        if (!func_0B7420()) {
            func_0B0848(7);
            func_019028(4, 0);
        }
    } else if (buttons & 0x100) {
        int next = D_001EFA08 - 1;
        D_001EFA08 = next;
        if ((unsigned int)next >= 2)
            D_001EFA08 = 1;
    } else if (buttons & 0x200) {
        int next = D_001EFA08 + 1;
        D_001EFA08 = next;
        if ((unsigned int)next >= 2)
            D_001EFA08 = 1;
    } else {
        func_0B3FA8(&D_00316260, buttons);
    }

    entry = func_0B4D08(&D_00316260);
    if (entry) {
        slot = D_00316360[entry->slot];
        if (slot->value) {
            func_12A740(0, D_00202000[slot->selected - 1]);
            func_12A740(1, slot->value);
        }
    }
}
