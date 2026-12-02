/* USA LEVEL_09.REL 0x15EF08. 220-byte body.
 * pinned/gnu-ee-trial, -quiet -O2 -G0.
 * 212 linked bytes, 54 differing words, first differing word +0x4.
 * The search recounts nonempty slots on each outer pass and retains the
 * original sparse-table behavior. Recover the slot cursor and eligibility
 * result lifetimes before retrying.
 */

typedef struct Object Object;

typedef struct {
    Object *object;
    char pad_04[0x18];
} Slot;

typedef struct {
    char pad_00[0x58];
    Slot *slots;
} Group;

typedef struct {
    char pad_00[0x24];
    unsigned int type;
    char pad_28[4];
    Group *group;
    char pad_30[0x0C];
    unsigned char enabled;
} Descriptor;

typedef struct {
    Object *target;
} Link;

typedef struct {
    char pad_00[0x30];
    Link selection;
    char pad_34[0x79];
    unsigned char unavailable;
} State;

struct Object {
    char pad_00[0x40];
    Descriptor *desc;
    char pad_44;
    unsigned char mode;
    char pad_46[0x0E];
    Descriptor *logic;
    State *state;
};

int func_15EF08(Object *o)
{
    Descriptor *logic = o->logic;
    State *state = o->state;
    Group *group;
    unsigned int i = 0;
    int found = 0;

    if (!logic->enabled) {
        return 8;
    }

    group = logic->group;
    for (;;) {
        Slot *slot;
        Slot *end;
        unsigned int count = 0;
        Object *candidate;

        slot = group->slots;
        end = slot + 12;
        do {
            if (slot->object) {
                ++count;
            }
            ++slot;
        } while (slot < end);

        if (i >= count) {
            break;
        }
        candidate = group->slots[i].object;
        if (candidate && candidate->desc->type == 0xB2D1DADAU) {
            int eligible;

            if (candidate->mode == 13 || candidate->mode == 11) {
                eligible = 1;
            } else {
                eligible = candidate->state->unavailable == 0;
            }
            if (eligible) {
                state->selection.target = candidate;
                found = 1;
                break;
            }
        }
        ++i;
    }
    return found ? 7 : 8;
}
