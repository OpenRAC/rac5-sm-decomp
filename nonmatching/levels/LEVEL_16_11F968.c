/* LEVEL_16:0x11F968 -- initializes a name field in the effect record for an occupied player slot. */
struct PlayerSlot {
    unsigned char header[4];
    char name[0x5F4];
};

struct TextState {
    unsigned char pad_00[0x30];
    int field_30;
    unsigned char pad_34[4];
    int field_38;
    unsigned char field_3C;
};

struct Effect {
    unsigned char pad_00[0x2C];
    struct TextState *text_state;
};

extern struct PlayerSlot *D_001A1AB8;
extern unsigned char D_002E17C0[][32];

extern int func_0A8AC8(unsigned char *, unsigned char, unsigned char);
extern int func_09F658(unsigned short *, unsigned char *, int, unsigned int);
extern void func_11F920(int value);
extern int func_0A9290(int, int, int, int, int, int, int, int, int);

int func_11F968(int slot, void *effect)
{
    unsigned short empty[256];
    struct TextState *state;
    unsigned char *name;

    if (slot >= 2) {
        return 0;
    }
    if (D_001A1AB8[slot].name[0] == '\0') {
        return 0;
    }
    func_0A8AC8(effect, 1, 1);
    state = ((struct Effect *)effect)->text_state;
    name = D_002E17C0[slot];
    empty[0] = 0;
    func_09F658(empty, name, 512, 32);
    func_0A9290((int)effect, (int)name, (int)func_11F920, slot, 0, 0, 1, 0, -1);
    state->field_38 = 0x104;
    state->field_30 = 0x6EA;
    state->field_3C = 0;
    return 1;
}


/*
 * USA LEVEL_16 body [0x11F968, 0x11FA58). Pinned GCC -O2 -G0 and
 * gnu-ee-trial assembler link 236 of 240 bytes with 51 differing words.
 * The first differing word at +0x20 is the signed slot guard's branch.
 * A compound guard and separate early returns emit the same object.
 * Revisit the success and failure join after reconciling the text builder's
 * address parameters and final word with its accepted forwarding copies.
 * Sharing also needs a placement binding for the code pointer passed to it.
 */
