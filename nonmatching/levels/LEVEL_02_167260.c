/* USA LEVEL_02.REL 0x167260, 352-byte candidate.
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 336 bytes, 79 differing words, first at +0xC.
 * The global position address and object register lifetimes diverge
 * before the eight-entry scan.
 * To reopen, recover the class table entry liveness and validate the
 * area-check and state-change pointer types against the callback users.
 */

typedef struct {
    float x, y, z, w;
} Vector;

struct Object;

typedef struct {
    struct Object *object;
    char pad[0x18];
} Entry;

typedef struct {
    char pad[0x54];
    Entry *entries;
} Group;

typedef struct {
    Group *group;
    void *area;
    void *trigger;
} State;

typedef struct Object {
    char pad[0x30];
    Vector position;
    char gap[5];
    unsigned char mode;
    char gap2[0xe];
    State *state;
    unsigned char *inside;
} Object;

extern Object D_0024C650;
extern int func_08B060(void *area, Vector *position);
extern void func_1698B8(Object *object, int previous, int next);

void func_167260(Object *object)
{
    Vector *player = &D_0024C650.position;
    State *state = object->state;
    unsigned char *inside = object->inside;
    unsigned int i;

    if (object->mode == 0) {
        if (!func_08B060(state->trigger, player))
            return;
        object->mode = 1;
    }

    for (i = 0; i < 8; i++, inside++) {
        Object *target = state->group->entries[i].object;
        if (target == 0 || target->mode == 0x15) {
            *inside = 0;
        } else {
            Vector *position = &target->position;
            unsigned char was_inside = *inside;
            float dx, dz;

            *inside = func_08B060(state->area, position);
            if (*inside != 0 && was_inside == 0) {
                dx = position->x - player->x;
                dz = position->z - player->z;
                if (dx * dx + dz * dz >= 16.0f)
                    func_1698B8(target, target->mode, 3);
            }
        }
    }
}
