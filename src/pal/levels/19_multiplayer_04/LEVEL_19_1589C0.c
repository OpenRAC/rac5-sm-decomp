/* RAC5 role
 * Symbol: func_1589C0
 * Name: UpdateOwnerProgressGauge
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: medium
 * Behavior: Reports elapsed time as a fraction of duration for the active owner's
 *   display, capped at one.
 * Evidence: Only a matching owner pointer and flag bit zero allow func_0A3310 to receive
 *   the zero-based player index, type 2 and fraction. The timed action is unclear.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x159D28
 */
typedef struct Owner {
    char pad_00[0xF4];
    int counter;
} Owner;

typedef struct State {
    Owner *owner;
    char pad_04[0xC - 0x4];
    float elapsed;
    char pad_10[0x2C - 0x10];
    float duration;
    char pad_30[0x18C - 0x30];
    unsigned int flags;
} State;

typedef struct Obj {
    char pad_00[0x58];
    State *state;
} Obj;

struct Slot;
extern struct Slot *func_0A3310(int index, unsigned char value, float amount);

void func_1589C0(Obj *o, Owner **other)
{
    State *s = o->state;
    float t;

    if (s->flags & 1) {
        if (s->owner == *other) {
            t = s->elapsed / s->duration;
            if (t > 1.0f) {
                t = 1.0f;
            }
            func_0A3310(s->owner->counter - 1, 2, t);
        }
    }
}
