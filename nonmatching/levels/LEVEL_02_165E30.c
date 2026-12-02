/* USA LEVEL_02.REL 0x165E30, 312-byte candidate.
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 268 bytes, 70 differing words, first at +0x18.
 * The offset relocation checks compile into shorter branches and a
 * reused base-address register.
 * To reopen, confirm the serialized relative-offset domain and recover
 * the inline required/optional relocation return form.
 */

struct LinkedObject {
    char pad[0x40];
    void *class_data;
};

typedef union {
    unsigned int offset;
    struct LinkedObject *object;
} Link;

typedef struct {
    Link root;
    char pad[4];
    Link first, second;
    char gap[0xc];
    Link third;
    Link links[14];
    Link last;
} State;

typedef struct {
    char pad[0x46];
    unsigned char mode;
    char gap[0xd];
    State *state;
} Object;

extern int D_0021BD54;
extern void func_030128(void *fields);
extern int func_030188(void *fields, Object *object);

static __inline__ int RelocateChecked(Link *link)
{
    struct LinkedObject *target = (struct LinkedObject *)((unsigned int)D_0021BD54 + link->offset);
    if (target->class_data == 0) {
        link->object = 0;
        return 0;
    }
    link->object = target;
    return 1;
}

int func_165E30(Object *object)
{
    State *state = object->state;

    if (state->root.offset == 0)
        return 0;
    state->root.offset += (unsigned int)D_0021BD54;
    if (state->second.offset && !RelocateChecked(&state->second))
        return 0;
    if (state->first.offset && !RelocateChecked(&state->first))
        return 0;
    if (state->third.offset)
        state->third.offset += (unsigned int)D_0021BD54;
    if (state->last.offset)
        RelocateChecked(&state->last);

    func_030128(state->links);
    if (!func_030188(state->links, object))
        return 0;
    object->mode = 0;
    return 1;
}
