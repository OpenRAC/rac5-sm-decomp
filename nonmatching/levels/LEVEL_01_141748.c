/* USA LEVEL_01.REL at 0x141748. Retained C candidate.
 * Pinned link: 388 of 412 bytes, 98 differing words, first at +0x8.
 * Reopen when this check is possible. Resolve the sweep record fields and verify the hook ABI across its targets.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct Object Object;
typedef int (*ContactFn)(Object *, const void *, const void *, Vec3 *,
                         Vec3 *, Object *, float);
typedef struct {
    char pad_00[0x20];
    ContactFn contact;
    unsigned int kind;
} Descriptor;

struct Object {
    char pad_00[0xC];
    unsigned short flags;
    char pad_0E[0x12];
    Vec3 direction;
    char pad_2C[4];
    Vec3 position;
    char pad_3C[4];
    Descriptor *descriptor;
    char pad_44[0x14];
    void *data;
};

typedef struct {
    char pad_00[0x3C];
    int level;
} Gadget;

typedef struct {
    int mode;
    float scale;
    const void *arg1;
    const void *arg2;
} ContactStyle;

extern const ContactStyle D_00218D58[];
extern char *D_001F45E4;
extern int func_024628(int slot, int selector);
extern int func_015D88(char *record, int wanted, char *object, int mode);

typedef struct {
    char pad_00[8];
    Object *filter;
} State;

typedef struct {
    float point[4];
    Object *object;
    int kind;
    char pad_18[8];
} Contact;

extern const int D_0021BC28[];
extern float func_01F918(float *query, char *contact, float *position,
                         float length, int mask, int arg5, int arg6);

int func_141748(Object *owner)
{
    State *state = (State *)owner->data;
    float query[4];
    Contact hit;
    Object *object;
    float length;
    int result = -1;

    state->filter->flags |= 8;
    length = func_01F918(query, (char *)&hit, &owner->position.x, 0.1f, 0x68, 0, 0);
    state->filter->flags &= ~8;
    if (length == 0.1f || hit.kind != 2)
        return 0;
    object = hit.object;
    if (object->descriptor->kind == 0x462E4E09U ||
        object->descriptor->kind == 0x36919224U)
        return 0;

    if (object->descriptor->contact) {
        const Gadget *gadget = (const Gadget *)func_024628(5, -1);
        const ContactStyle *style = &D_00218D58[D_0021BC28[gadget->level]];
        ContactFn contact = object->descriptor->contact;

        if (contact) {
            float scale = style->scale;
            if (style->mode == 2)
                scale *= 0.5f;
            result = contact(object, style->arg1, style->arg2, &owner->position,
                             &owner->direction, owner, scale);
        }
        func_015D88(D_001F45E4, 5, (char *)object, result);
    }
    return 1;
}
