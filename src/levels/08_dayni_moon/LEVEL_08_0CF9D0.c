/* LEVEL_08:0x0CF9D0 -- copy of the LEVEL_01_0C4AA8.c source, with this module's local names: handle menu input (close, confirm, two-way page toggle, otherwise pass the buttons on), then show the current entry's slot. */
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

extern struct Menu D_00378760;
extern struct MenuSlot *D_00378860[];
extern unsigned int D_0025CE00[];
extern int D_002499C8;
extern unsigned int func_090070(int);
extern int func_0C0F10(int);
extern int func_0C7A48(void);
extern void func_01B1A0(int, int);
extern int func_0C4598(struct Menu *, int);
extern struct MenuEntry *func_0C52F8(struct Menu *);
extern int func_1455A8(unsigned int, unsigned int);

void func_0C4AA8(void)
{
    unsigned int buttons = func_090070(0x6b10);
    struct MenuEntry *entry;
    struct MenuSlot *slot;

    if (buttons & 8) {
        func_0C0F10(0);
        func_01B1A0(4, 0);
    } else if (buttons & 0x1000) {
        func_0C0F10(0);
        if (!func_0C7A48()) {
            func_0C0F10(7);
            func_01B1A0(4, 0);
        }
    } else if (buttons & 0x100) {
        int next = D_002499C8 - 1;
        D_002499C8 = next;
        if ((unsigned int)next >= 2)
            D_002499C8 = 1;
    } else if (buttons & 0x200) {
        int next = D_002499C8 + 1;
        D_002499C8 = next;
        if ((unsigned int)next >= 2)
            D_002499C8 = 1;
    } else {
        func_0C4598(&D_00378760, buttons);
    }

    entry = func_0C52F8(&D_00378760);
    if (entry) {
        slot = D_00378860[entry->slot];
        if (slot->value) {
            func_1455A8(0, D_0025CE00[slot->selected - 1]);
            func_1455A8(1, slot->value);
        }
    }
}
