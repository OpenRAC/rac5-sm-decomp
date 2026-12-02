/* LEVEL_10:0x1CDF10 -- initializes the attack record and installs the owner's update callback. */
struct Actor;

struct OwnerRecord {
    char pad00[0xDC];
    void (*update)(struct Actor *actor);
};

struct Obj {
    char pad00[0x48];
    struct OwnerRecord *owner;
    char pad4C[0xC];
    char *rec;
    char pad5C[0x1B];
    unsigned char b77;
};

extern void func_12D0D8(char *record);
extern void D_001CE328(struct Actor *actor);

int func_1CDF10(struct Obj *o)
{
    func_12D0D8(o->rec);
    o->owner->update = D_001CE328;
    o->b77 = 20;
    return 1;
}
