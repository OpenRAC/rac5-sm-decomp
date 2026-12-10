/* LEVEL_10:0x0C5E20 -- copy of the LEVEL_01_0C4AA8.c source, with this module's local names: handle menu input (close, confirm, two-way page toggle, otherwise pass the buttons on), then show the current entry's slot. */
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

extern struct Menu D_003328E0;
extern struct MenuSlot *D_003329E0[];
extern unsigned int D_0021C100[];
extern int D_00209B08;
extern unsigned int func_088388(int);
extern int func_0B71F8(int);
extern int func_0BDE70(void);
extern void func_019EA8(int, int);
extern int func_0BA9F0(struct Menu *, int);
extern struct MenuEntry *func_0BB750(struct Menu *);
extern int func_131EF0(unsigned int, unsigned int);

void func_0C4AA8(void)
{
    unsigned int buttons = func_088388(0x6b10);
    struct MenuEntry *entry;
    struct MenuSlot *slot;

    if (buttons & 8) {
        func_0B71F8(0);
        func_019EA8(4, 0);
    } else if (buttons & 0x1000) {
        func_0B71F8(0);
        if (!func_0BDE70()) {
            func_0B71F8(7);
            func_019EA8(4, 0);
        }
    } else if (buttons & 0x100) {
        int next = D_00209B08 - 1;
        D_00209B08 = next;
        if ((unsigned int)next >= 2)
            D_00209B08 = 1;
    } else if (buttons & 0x200) {
        int next = D_00209B08 + 1;
        D_00209B08 = next;
        if ((unsigned int)next >= 2)
            D_00209B08 = 1;
    } else {
        func_0BA9F0(&D_003328E0, buttons);
    }

    entry = func_0BB750(&D_003328E0);
    if (entry) {
        slot = D_003329E0[entry->slot];
        if (slot->value) {
            func_131EF0(0, D_0021C100[slot->selected - 1]);
            func_131EF0(1, slot->value);
        }
    }
}
