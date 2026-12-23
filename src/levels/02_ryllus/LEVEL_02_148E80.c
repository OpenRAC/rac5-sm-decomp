/* RAC5 role
 * Symbol: func_148E80
 * Name: DrawArmorPiece
 * Kind: inferred
 * Subsystem: Rendering / Armor
 * Confidence: medium
 * Behavior: Draw callback for an object that is attached to an owner. When
 *   the object is enabled and the owner's target has flag 0x200 and not flag
 *   0x20, it marks whether the object has its own color, makes that color the
 *   shared one while the object is drawn, then clears the color, sets the mark
 *   and restores the shared color.
 * Evidence: The update callback of the class ArmorHelmet at
 *   LEVEL_01:0x1429F0 registers this function with the object as context.
 *   func_0933D0 sets the draw color, func_0859C0 draws the object's model, and
 *   D_0020B394 is the shared color word. The meaning of the target's flags
 *   0x200 and 0x20 is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x148E80; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x148E80 */
typedef struct {
    char pad00[0x64];
    unsigned int flags;
} RenderTarget;

typedef struct {
    char pad000[0x59C];
    RenderTarget *target;
} Owner;

typedef struct {
    Owner *owner;
} State;

typedef union {
    int word;
    struct {
        unsigned int enabled : 1;
        unsigned int unknown1 : 5;
        unsigned int color_override : 1;
        unsigned int unknown7 : 12;
        unsigned int translucent : 1;
        unsigned int unknown20 : 12;
    } bits;
} DrawFlags;

typedef struct {
    char pad00[0x58];
    State *state;
    char pad5C[8];
    DrawFlags flags;
    unsigned int color;
} Object;

typedef struct {
    unsigned int value;
} SharedColor;

extern SharedColor D_0020B394;
extern void func_0933D0(unsigned int color);
extern int func_0859C0(void *object, unsigned int unused, int selector, int flag);

static __inline__ int HasFlag(RenderTarget *target, unsigned int flag)
{
    return (target->flags & flag) != 0;
}

void func_148E80(int view, Object *object)
{
    RenderTarget *target;
    unsigned int saved;

    if (object->flags.bits.enabled) {
        target = object->state->owner->target;
        if (target != 0 && HasFlag(target, 0x200) && !HasFlag(target, 0x20)) {
            saved = D_0020B394.value;
            object->flags.bits.color_override = (object->color & 0xFFFFFF) != 0;
            if (object->flags.word & 0x40) {
                D_0020B394.value = object->color;
                func_0933D0(object->color);
            }
            func_0859C0(object, 0xFFFFFFFF, -1, (object->flags.word >> 19) & 1);
            object->color = 0;
            object->flags.bits.color_override = 1;
            D_0020B394.value = saved;
        }
    }
}
