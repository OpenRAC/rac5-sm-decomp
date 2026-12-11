/* LEVEL_07:0x0C6B08 -- copy of the LEVEL_01_0C4AA8.c source, with this module's local names: handle menu input (close, confirm, two-way page toggle, otherwise pass the buttons on), then show the current entry's slot. */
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

extern struct Menu D_0033EDE0;
extern struct MenuSlot *D_0033EEE0[];
extern unsigned int D_00227E80[];
extern int D_00214E08;
extern unsigned int func_08A0F0(int);
extern int func_0B8080(int);
extern int func_0BEB80(void);
extern void func_01AEE8(int, int);
extern int func_0BB708(struct Menu *, int);
extern struct MenuEntry *func_0BC468(struct Menu *);
extern int func_137070(unsigned int, unsigned int);

void func_0C4AA8(void)
{
    unsigned int buttons = func_08A0F0(0x6b10);
    struct MenuEntry *entry;
    struct MenuSlot *slot;

    if (buttons & 8) {
        func_0B8080(0);
        func_01AEE8(4, 0);
    } else if (buttons & 0x1000) {
        func_0B8080(0);
        if (!func_0BEB80()) {
            func_0B8080(7);
            func_01AEE8(4, 0);
        }
    } else if (buttons & 0x100) {
        int next = D_00214E08 - 1;
        D_00214E08 = next;
        if ((unsigned int)next >= 2)
            D_00214E08 = 1;
    } else if (buttons & 0x200) {
        int next = D_00214E08 + 1;
        D_00214E08 = next;
        if ((unsigned int)next >= 2)
            D_00214E08 = 1;
    } else {
        func_0BB708(&D_0033EDE0, buttons);
    }

    entry = func_0BC468(&D_0033EDE0);
    if (entry) {
        slot = D_0033EEE0[entry->slot];
        if (slot->value) {
            func_137070(0, D_00227E80[slot->selected - 1]);
            func_137070(1, slot->value);
        }
    }
}
