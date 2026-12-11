/* LEVEL_15:0x0A50F0 -- copy of the LEVEL_01_0C4AA8.c source, with this module's local names: handle menu input (close, confirm, two-way page toggle, otherwise pass the buttons on), then show the current entry's slot. */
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

extern struct Menu D_00240D20;
extern struct MenuSlot *D_00240E20[];
extern unsigned int D_00167900[];
extern int D_00155788;
extern unsigned int func_06C700(int);
extern int func_096530(int);
extern int func_09D168(void);
extern void func_016A10(int, int);
extern int func_099CF0(struct Menu *, int);
extern struct MenuEntry *func_09AA50(struct Menu *);
extern int func_0F2F38(unsigned int, unsigned int);

void func_0C4AA8(void)
{
    unsigned int buttons = func_06C700(0x6b10);
    struct MenuEntry *entry;
    struct MenuSlot *slot;

    if (buttons & 8) {
        func_096530(0);
        func_016A10(4, 0);
    } else if (buttons & 0x1000) {
        func_096530(0);
        if (!func_09D168()) {
            func_096530(7);
            func_016A10(4, 0);
        }
    } else if (buttons & 0x100) {
        int next = D_00155788 - 1;
        D_00155788 = next;
        if ((unsigned int)next >= 2)
            D_00155788 = 1;
    } else if (buttons & 0x200) {
        int next = D_00155788 + 1;
        D_00155788 = next;
        if ((unsigned int)next >= 2)
            D_00155788 = 1;
    } else {
        func_099CF0(&D_00240D20, buttons);
    }

    entry = func_09AA50(&D_00240D20);
    if (entry) {
        slot = D_00240E20[entry->slot];
        if (slot->value) {
            func_0F2F38(0, D_00167900[slot->selected - 1]);
            func_0F2F38(1, slot->value);
        }
    }
}
