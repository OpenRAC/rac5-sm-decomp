/* LEVEL_16:0x0B3FB8 -- copy of the LEVEL_01_0C4AA8.c source, with this module's local names: handle menu input (close, confirm, two-way page toggle, otherwise pass the buttons on), then show the current entry's slot. */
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

extern struct Menu D_00277420;
extern struct MenuSlot *D_00277520[];
extern unsigned int D_001C7EC0[];
extern int D_001AEB80;
extern unsigned int func_0795B8(int);
extern int func_0A50B0(int);
extern int func_0ABFA8(void);
extern void func_018B98(int, int);
extern int func_0A86F8(struct Menu *, int);
extern struct MenuEntry *func_0A9458(struct Menu *);
extern int func_110DE0(unsigned int, unsigned int);

void func_0C4AA8(void)
{
    unsigned int buttons = func_0795B8(0x6b10);
    struct MenuEntry *entry;
    struct MenuSlot *slot;

    if (buttons & 8) {
        func_0A50B0(0);
        func_018B98(4, 0);
    } else if (buttons & 0x1000) {
        func_0A50B0(0);
        if (!func_0ABFA8()) {
            func_0A50B0(7);
            func_018B98(4, 0);
        }
    } else if (buttons & 0x100) {
        int next = D_001AEB80 - 1;
        D_001AEB80 = next;
        if ((unsigned int)next >= 2)
            D_001AEB80 = 1;
    } else if (buttons & 0x200) {
        int next = D_001AEB80 + 1;
        D_001AEB80 = next;
        if ((unsigned int)next >= 2)
            D_001AEB80 = 1;
    } else {
        func_0A86F8(&D_00277420, buttons);
    }

    entry = func_0A9458(&D_00277420);
    if (entry) {
        slot = D_00277520[entry->slot];
        if (slot->value) {
            func_110DE0(0, D_001C7EC0[slot->selected - 1]);
            func_110DE0(1, slot->value);
        }
    }
}
