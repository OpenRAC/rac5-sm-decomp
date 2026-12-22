/* RAC5 role
 * Symbol: func_185C50
 * Name: IsUnclaimedEligibleObject
 * Kind: inferred
 * Subsystem: Object query / Target selection
 * Confidence: medium
 * Behavior: Returns 1 when an object is active, passes several flag tests,
 *   has an allowed model key and is not already the target of a listed slot.
 *   Returns 0 otherwise.
 * Evidence: Five model keys are rejected and one key bypasses the selection
 *   byte. The loop compares the object with the target of every slot between
 *   D_001F2584 and D_001F2588. The action that uses the result needs a caller.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x185C50; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x185C50 */
typedef struct Link {
    char pad_00[0x3C];
    unsigned int flags;
} Link;

typedef struct Cfg {
    char pad_00[0x10];
    Link *link;
    char pad_14[0x20 - 0x14];
    int w20;
    unsigned int key;
    char pad_28[0x3F - 0x28];
    unsigned char sel;
} Cfg;

typedef struct Obj {
    char pad_00[0x40];
    Cfg *cfg;
    char pad_44[4];
    int owner;
    char pad_4C[0x64 - 0x4C];
    unsigned int flags;
} Obj;

typedef struct Inner {
    char pad_00[0x28];
    Obj *target;
} Inner;

typedef struct Slot {
    char pad_00[0x58];
    Inner *inner;
    char pad_5C[0x80 - 0x5C];
} Slot;

extern Slot *D_001F2584;
extern Slot *D_001F2588;

int func_185C50(Obj *o)
{
    unsigned int key;
    Slot *s;

    if (o == 0 || (o->cfg->link->flags & 2) || o->owner == 0 || (o->flags & 0x4000)
        || (o->cfg->sel != 1 && o->cfg->key != 0x30D4C2E5)) return 0;
    key = o->cfg->key;
    if (key == 0x6DE6BC38 || key == 0xB132D54A || key == 0x131380AC || key == 0xB9CDB17C || key == 0xEB86864B) return 0;
    if ((o->flags & 8) || o->cfg->w20 == 0 || o->owner == 0 || (o->flags & 0x4000)) return 0;
    for (s = D_001F2584; s != D_001F2588; s++) {
        if (s->inner->target == o) return 0;
    }
    return 1;
}
