/* LEVEL_24:0x0BE370 -- copy of the LEVEL_01_0C4AA8.c source, with this module's local names: handle menu input (close, confirm, two-way page toggle, otherwise pass the buttons on), then show the current entry's slot. */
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

extern struct Menu D_002F53A0;
extern struct MenuSlot *D_002F54A0[];
extern unsigned int D_001E3F00[];
extern int D_001D1788;
extern unsigned int func_0812C0(int);
extern int func_0AF8B0(int);
extern int func_0B63E8(void);
extern void func_018E18(int, int);
extern int func_0B2F38(struct Menu *, int);
extern struct MenuEntry *func_0B3C98(struct Menu *);
extern int func_129B70(unsigned int, unsigned int);

void func_0C4AA8(void)
{
    unsigned int buttons = func_0812C0(0x6b10);
    struct MenuEntry *entry;
    struct MenuSlot *slot;

    if (buttons & 8) {
        func_0AF8B0(0);
        func_018E18(4, 0);
    } else if (buttons & 0x1000) {
        func_0AF8B0(0);
        if (!func_0B63E8()) {
            func_0AF8B0(7);
            func_018E18(4, 0);
        }
    } else if (buttons & 0x100) {
        int next = D_001D1788 - 1;
        D_001D1788 = next;
        if ((unsigned int)next >= 2)
            D_001D1788 = 1;
    } else if (buttons & 0x200) {
        int next = D_001D1788 + 1;
        D_001D1788 = next;
        if ((unsigned int)next >= 2)
            D_001D1788 = 1;
    } else {
        func_0B2F38(&D_002F53A0, buttons);
    }

    entry = func_0B3C98(&D_002F53A0);
    if (entry) {
        slot = D_002F54A0[entry->slot];
        if (slot->value) {
            func_129B70(0, D_001E3F00[slot->selected - 1]);
            func_129B70(1, slot->value);
        }
    }
}
