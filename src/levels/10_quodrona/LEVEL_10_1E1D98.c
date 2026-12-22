/* RAC5 role
 * Symbol: func_1E1D98
 * Name: HandleTargetHit
 * Kind: descriptive
 * Subsystem: Actors / Damage
 * Confidence: medium
 * Behavior: Handles one hit or event for an object with health. Objects in
 *   the modes 6, 8, 9 and 13 only accept event 7 and return 1. Event 10 ends
 *   the object at once, event 9 clears its lock flag and changes to mode 15.
 *   Otherwise the damage, reduced to one fifth for hits of kind 1, is taken
 *   from the health: at zero the object is ended or pushed away and the result
 *   is 3, else the first hit starts a push of 45 steps and the result is 2.
 * Evidence: func_016830 sets or clears the lock bit of the slot, func_014810
 *   and func_1D1E70 fill the push record from the hit direction, and the mode
 *   changes go through slot 1 of the class table. The meaning of the single
 *   event numbers is only known from these reactions.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1E1D98; one complete USA placement
 */

/* LEVEL_10.REL:0x1E1D98 */
typedef struct Obj Obj;

typedef struct Slot {
    char pad00[0x18];
    unsigned char flags;
    char pad19[3];
} Slot;

typedef struct Slots {
    char pad00[0x58];
    Slot *slots;
} Slots;

typedef struct Config {
    char pad00[0x30];
    Slots *slots;
} Config;

typedef struct Class {
    char pad00[4];
    void (*setMode)(Obj *o, int mode);
} Class;

typedef struct Push {
    char pad00[0xC];
    float w0C;
    char pad10[0x2C];
} Push;

typedef struct State {
    Class *cls;
    char pad04[0x24];
    Push push;
    float health;
    unsigned char armed;
    unsigned char slot;
} State;

struct Obj {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0xE];
    Config *config;
    State *state;
    char pad5C[8];
    int flags;
};

typedef struct Tag {
    char pad00[0x3F];
    unsigned char kind;
} Tag;

typedef struct Hit {
    char pad00[0x40];
    Tag *tag;
} Hit;

extern void func_07CCA0(Obj *o, int mode);
extern void func_016830(Obj *owner, int enabled, Slots *state, unsigned char index);
extern void func_1D1E70(float speed, float spread, Push *out, Obj *o, int from, int dir, Hit *hit);
extern void func_014810(Push *out, Obj *o, int to, int dir, Hit *hit);

int func_1E1D98(float damage, Obj *o, int ev, int who, int from, int dir, Hit *hit)
{
    Config *config;
    State *st;
    Push *push;
    Slots *slots;
    Slot *slot;
    unsigned int mode;

    mode = o->mode;
    config = o->config;
    st = o->state;
    if (mode == 0xD || mode == 8 || mode == 9 || mode == 6) {
        if (ev != 7)
            return 1;
    }
    if (ev == 0xA) {
        o->mode = 0xE;
        func_07CCA0(o, 1);
        return 3;
    }
    if (ev == 9) {
        slots = config->slots;
        if (slots != 0 && st->slot != 0xFF) {
            slot = (Slot *)((char *)slots->slots + st->slot * sizeof(Slot));
            slot->flags &= ~8;
        } else {
            o->flags &= ~0x10;
        }
        o->flags &= ~0x800;
        st->cls->setMode(o, 0xF);
        return 3;
    }
    if (ev == 6 && st->health > 0.0f) {
        func_016830(o, 1, config->slots, st->slot);
    } else if (ev == 7) {
        func_016830(o, 0, config->slots, st->slot);
    }
    if (hit != 0 && hit->tag->kind == 1)
        damage *= 0.2f;
    st->health -= damage;
    if (st->health <= 0.0f) {
        func_016830(o, 0, config->slots, st->slot);
        if (ev == 0xB) {
            o->mode = 0xE;
            func_07CCA0(o, 1);
        } else {
            func_1D1E70(0.26666668f, 0.23333335f, &st->push, o, from, dir, hit);
            st->cls->setMode(o, 8);
        }
        return 3;
    }
    if (st->armed == 0) {
        push = &st->push;
        st->armed = 0x2D;
        func_014810(push, o, from, dir, hit);
        push->w0C = 0.0f;
        st->cls->setMode(o, 7);
    }
    return 2;
}
