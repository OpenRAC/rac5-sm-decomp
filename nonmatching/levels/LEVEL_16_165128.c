/* USA LEVEL_16.REL at 0x165128. Selects a setup record and starts a positional effect at the target.
 * Measured with pinned / gnu-ee-trial and the default compiler flags.
 * Isolated link produces 272 of 288 bytes with 68 differing words. First difference at +0x8.
 * Resolve the second live argument at the release call and verify the complete spawn parameter layouts.
 */

typedef struct {
    unsigned char pad[0xFC];
    int index;
} Link;

typedef struct {
    Link *primary;
} State;

typedef struct {
    unsigned char pad[0x30];
    float pos[3];
    unsigned char pad3c[0x1C];
    State *state;
} Item;

typedef struct {
    unsigned char data[0x10];
} Setup;

typedef struct {
    unsigned char data[0x28];
} Effect;

typedef struct {
    float pos[3];
    float a;
    float b;
    float c;
    float d;
    float height;
    Effect *effect;
} Spawn;

extern Setup D_001D64C8[];
extern Effect D_001D6478[];
extern unsigned char D_002E53F0[];
extern void *D_002E5494;
extern unsigned int func_112E00(void);
extern void func_063008(Item *item, void *scratch, Setup *setup);
extern void func_0E9DF0(void *manager, Spawn *spawn, int count, float a, float b);
extern void func_06F940(Item *item);

void func_165128(Item *owner, Item *target)
{
    Link *primary = owner->state->primary;
    int index = 1;
    Spawn spawn;

    if (primary) {
        index = 0;
        if (func_112E00() != 1)
            index = primary->index;
    }

    func_063008(target, D_002E53F0, &D_001D64C8[index]);
    spawn.pos[0] = target->pos[0];
    spawn.effect = &D_001D6478[index];
    spawn.pos[1] = target->pos[1];
    spawn.pos[2] = target->pos[2];
    spawn.b = 0.8f;
    spawn.a = 0.3f;
    spawn.height = target->pos[1];
    spawn.d = 1.0f;
    spawn.c = -1.0f;
    func_0E9DF0(D_002E5494, &spawn, 25, 0.0f, 0.0f);
    func_06F940(owner);
}
