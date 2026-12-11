/* LEVEL_18:0x0B2F90 -- copy of the LEVEL_01_0C4AA8.c source, with this module's local names: handle menu input (close, confirm, two-way page toggle, otherwise pass the buttons on), then show the current entry's slot. */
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

extern struct Menu D_002777A0;
extern struct MenuSlot *D_002778A0[];
extern unsigned int D_001C9440[];
extern int D_001B0000;
extern unsigned int func_078F38(int);
extern int func_0A40A8(int);
extern int func_0AAF80(void);
extern void func_0181E0(int, int);
extern int func_0A76D0(struct Menu *, int);
extern struct MenuEntry *func_0A8430(struct Menu *);
extern int func_10FA90(unsigned int, unsigned int);

void func_0C4AA8(void)
{
    unsigned int buttons = func_078F38(0x6b10);
    struct MenuEntry *entry;
    struct MenuSlot *slot;

    if (buttons & 8) {
        func_0A40A8(0);
        func_0181E0(4, 0);
    } else if (buttons & 0x1000) {
        func_0A40A8(0);
        if (!func_0AAF80()) {
            func_0A40A8(7);
            func_0181E0(4, 0);
        }
    } else if (buttons & 0x100) {
        int next = D_001B0000 - 1;
        D_001B0000 = next;
        if ((unsigned int)next >= 2)
            D_001B0000 = 1;
    } else if (buttons & 0x200) {
        int next = D_001B0000 + 1;
        D_001B0000 = next;
        if ((unsigned int)next >= 2)
            D_001B0000 = 1;
    } else {
        func_0A76D0(&D_002777A0, buttons);
    }

    entry = func_0A8430(&D_002777A0);
    if (entry) {
        slot = D_002778A0[entry->slot];
        if (slot->value) {
            func_10FA90(0, D_001C9440[slot->selected - 1]);
            func_10FA90(1, slot->value);
        }
    }
}
