/* USA LEVEL_01.REL at 0x139648. Retained C candidate.
 * Pinned link: 372 of 400 bytes, 86 differing words, first at +0x14.
 * Reopen when this check is possible. Identify the hook targets and the records used for the fallback table lookup.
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

extern const int D_0021B668[];
extern unsigned int func_01C3E8(Object **objects, int max, Vec3 *position,
                                int kind, int mask, int type, int active, float radius);

void func_139648(Object *owner, Object *filter)
{
    Object *nearby[10];
    unsigned int count;
    unsigned int i;

    filter->flags |= 8;
    count = func_01C3E8(nearby, 10, &owner->position, 0x169, 0x101, 2, 1, 1.0f);
    filter->flags &= ~8;
    for (i = 0; i < count; ++i) {
        Object *hit = nearby[i];
        int result = -1;

        if (hit->descriptor->contact) {
            const Gadget *gadget = (const Gadget *)func_024628(5, -1);
            const ContactStyle *style = &D_00218D58[D_0021B668[gadget->level]];
            ContactFn contact = hit->descriptor->contact;

            if (contact) {
                float scale = style->scale;
                if (style->mode == 2)
                    scale *= 0.5f;
                result = contact(hit, style->arg1, style->arg2, &owner->position,
                                 &owner->direction, owner, scale);
            }
            func_015D88(D_001F45E4, 5, (char *)nearby[i], result);
        }
    }
}
