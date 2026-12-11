/* LEVEL_01:0x0C4AA8 -- handle menu input (close, confirm, two-way page toggle, otherwise pass the buttons on), then show the current entry's slot. */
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

extern struct Menu D_003294E0;
extern struct MenuSlot *D_003295E0[];
extern unsigned int D_00213180[];
extern int D_00200B08;
extern unsigned int func_088020(int);
extern int func_0B6020(int);
extern int func_0BCB20(void);
extern void func_01A828(int, int);
extern int func_0B96A8(struct Menu *, int);
extern struct MenuEntry *func_0BA408(struct Menu *);
extern int func_134070(unsigned int, unsigned int);

void func_0C4AA8(void)
{
    unsigned int buttons = func_088020(0x6b10);
    struct MenuEntry *entry;
    struct MenuSlot *slot;

    if (buttons & 8) {
        func_0B6020(0);
        func_01A828(4, 0);
    } else if (buttons & 0x1000) {
        func_0B6020(0);
        if (!func_0BCB20()) {
            func_0B6020(7);
            func_01A828(4, 0);
        }
    } else if (buttons & 0x100) {
        int next = D_00200B08 - 1;
        D_00200B08 = next;
        if ((unsigned int)next >= 2)
            D_00200B08 = 1;
    } else if (buttons & 0x200) {
        int next = D_00200B08 + 1;
        D_00200B08 = next;
        if ((unsigned int)next >= 2)
            D_00200B08 = 1;
    } else {
        func_0B96A8(&D_003294E0, buttons);
    }

    entry = func_0BA408(&D_003294E0);
    if (entry) {
        slot = D_003295E0[entry->slot];
        if (slot->value) {
            func_134070(0, D_00213180[slot->selected - 1]);
            func_134070(1, slot->value);
        }
    }
}
