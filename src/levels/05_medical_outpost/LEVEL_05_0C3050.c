/* LEVEL_05:0x0C3050 -- copy of the LEVEL_01_0C4AA8.c source, with this module's local names: handle menu input (close, confirm, two-way page toggle, otherwise pass the buttons on), then show the current entry's slot. */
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

extern struct Menu D_003153A0;
extern struct MenuSlot *D_003154A0[];
extern unsigned int D_00202080[];
extern int D_001EFE88;
extern unsigned int func_085978(int);
extern int func_0B45C8(int);
extern int func_0BB0C8(void);
extern void func_019DC0(int, int);
extern int func_0B7C50(struct Menu *, int);
extern struct MenuEntry *func_0B89B0(struct Menu *);
extern int func_12F9E8(unsigned int, unsigned int);

void func_0C4AA8(void)
{
    unsigned int buttons = func_085978(0x6b10);
    struct MenuEntry *entry;
    struct MenuSlot *slot;

    if (buttons & 8) {
        func_0B45C8(0);
        func_019DC0(4, 0);
    } else if (buttons & 0x1000) {
        func_0B45C8(0);
        if (!func_0BB0C8()) {
            func_0B45C8(7);
            func_019DC0(4, 0);
        }
    } else if (buttons & 0x100) {
        int next = D_001EFE88 - 1;
        D_001EFE88 = next;
        if ((unsigned int)next >= 2)
            D_001EFE88 = 1;
    } else if (buttons & 0x200) {
        int next = D_001EFE88 + 1;
        D_001EFE88 = next;
        if ((unsigned int)next >= 2)
            D_001EFE88 = 1;
    } else {
        func_0B7C50(&D_003153A0, buttons);
    }

    entry = func_0B89B0(&D_003153A0);
    if (entry) {
        slot = D_003154A0[entry->slot];
        if (slot->value) {
            func_12F9E8(0, D_00202080[slot->selected - 1]);
            func_12F9E8(1, slot->value);
        }
    }
}
