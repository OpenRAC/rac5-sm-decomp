/* LEVEL_20:0x09E4E8 -- copy of the LEVEL_01_0C4AA8.c source, with this module's local names: handle menu input (close, confirm, two-way page toggle, otherwise pass the buttons on), then show the current entry's slot. */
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

extern struct Menu D_0019AC60;
extern struct MenuSlot *D_0019AD60[];
extern unsigned int D_00128F40[];
extern int D_00111260;
extern unsigned int func_067228(int);
extern int func_08F6B0(int);
extern int func_0964D8(void);
extern void func_016950(int, int);
extern int func_092C28(struct Menu *, int);
extern struct MenuEntry *func_093988(struct Menu *);
extern int func_0E3BC8(unsigned int, unsigned int);

void func_0C4AA8(void)
{
    unsigned int buttons = func_067228(0x6b10);
    struct MenuEntry *entry;
    struct MenuSlot *slot;

    if (buttons & 8) {
        func_08F6B0(0);
        func_016950(4, 0);
    } else if (buttons & 0x1000) {
        func_08F6B0(0);
        if (!func_0964D8()) {
            func_08F6B0(7);
            func_016950(4, 0);
        }
    } else if (buttons & 0x100) {
        int next = D_00111260 - 1;
        D_00111260 = next;
        if ((unsigned int)next >= 2)
            D_00111260 = 1;
    } else if (buttons & 0x200) {
        int next = D_00111260 + 1;
        D_00111260 = next;
        if ((unsigned int)next >= 2)
            D_00111260 = 1;
    } else {
        func_092C28(&D_0019AC60, buttons);
    }

    entry = func_093988(&D_0019AC60);
    if (entry) {
        slot = D_0019AD60[entry->slot];
        if (slot->value) {
            func_0E3BC8(0, D_00128F40[slot->selected - 1]);
            func_0E3BC8(1, slot->value);
        }
    }
}
