/* LEVEL_16:0x14AF78 -- finds the slot holding the given key or claims the first free slot (storing the actor, configuration, two floats, target getter and optional transition) and returns its index, or 0xFF when full. */
typedef struct RegistrarOwner RegistrarOwner;
typedef struct RegistrarTarget RegistrarTarget;
typedef RegistrarTarget *(*RegistrarGetTarget)(void *actor);
typedef void (*RegistrarTransition)(void *actor);

typedef struct Key { char pad00[0x64]; unsigned int w64; } Key;
typedef struct Slot { Key *key; void *config; int pad8[2]; float f10; float f14; int pad18; } Slot;
typedef struct Rec3 { Key *key; int pad4; int w8; int padC; RegistrarTransition transition; } Rec3;
typedef struct Blk { Slot s[12]; RegistrarGetTarget get_target[12]; Rec3 r[12]; } Blk;
struct RegistrarOwner { char pad00[0x58]; Blk *registry; };

int func_14AF78(RegistrarOwner *owner, void *actor, void *config,
                RegistrarGetTarget get_target, RegistrarTransition transition,
                float first, float second)
{
    Key *k = actor;
    Blk *b = owner->registry;
    unsigned int i;
    unsigned int j;
    for (i = 0; i < 12; i++) {
        if (k == b->s[i].key) return i;
    }
    for (j = 0; j < 12; j++) {
        if (b->s[j].key == 0) {
            b->s[j].f14 = second;
            b->s[j].config = config;
            b->s[j].f10 = first;
            b->s[j].key = k;
            k->w64 |= 0x10;
            b->get_target[j] = get_target;
            if (transition != 0) {
                b->r[j].key = k;
                b->r[j].transition = transition;
                b->r[j].w8 = 0;
            }
            return j;
        }
    }
    return 0xFF;
}
