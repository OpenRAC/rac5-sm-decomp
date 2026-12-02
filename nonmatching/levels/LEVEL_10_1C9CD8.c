/* USA LEVEL_10.REL at 0x1C9CD8. gnu-ee-trial linked 1012/968 bytes.
 * 243 differing words. First difference +0x08.
 * Compare the modulo ring update with 1C9BA8 and 1C9C60 and review state reloads across the slot callbacks.
 */

typedef struct { float x, y, z; } Vec3;
typedef struct { Vec3 xyz; float w; } Point;
typedef struct Object Object;
typedef struct {
    char pad00[0x28];
    void (*update)(Object *object);
} Methods;
typedef struct {
    char pad00[0x10];
    Methods *methods;
} Model;
typedef struct Path {
    char pad00[4];
    Point *points;
} Path;
typedef struct Volume Volume;
typedef struct Voice Voice;
typedef struct {
    Path *path;
    Volume *trigger;
} Params;
typedef struct {
    Object *objects[10];
    Voice *voices[10];
    int first, limit;
    float length;
    char rotation[0x28];
    char scroll[0x20];
} State;
struct Object {
    char pad00[0x20];
    Vec3 direction;
    char pad2C[4];
    Vec3 position;
    char pad3C[4];
    Model *model;
    char pad44;
    unsigned char active;
    unsigned char phase;
    char pad47[0xD];
    Params *params;
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};

extern Object D_0023E540;
extern char D_00211F00[];
extern void func_1CA280(Object *object);
extern int func_084D08(Volume *trigger, const Vec3 *position);
extern void func_1C9C60(Object *object);
extern void func_1D71D0(void *rotation, void *scroll, void *table);
extern int func_081228(unsigned int object, unsigned int action, unsigned int active);
extern void func_1CA0A0(Object *object);
extern void func_07CCA0(Object *item, int notify);
extern void func_07CE00(Object *item);
extern void func_081168(Voice *voice);

static __inline__ void Move(Vec3 *position, const Vec3 *dir, float distance)
{
    position->x += dir->x * distance;
    position->y += dir->y * distance;
    position->z += dir->z * distance;
}

void func_1C9CD8(Object *object)
{
    Params *params = object->params;
    State *state = object->state;
    Path *path;
    float end_z;
    int i;

    if (!func_084D08(params->trigger, &D_0023E540.position)) {
        if (object->active == 1) {
            for (i = state->first; i != state->limit; i = (i + 1) % 10)
                state->objects[i]->flags |= 0x20;
        }
        object->active = 0;
        func_1C9C60(object);
        return;
    }

    if (object->active == 0) {
        for (i = state->first; i != state->limit; i = (i + 1) % 10)
            state->objects[i]->flags &= ~0x20u;
    }
    object->active = 1;
    func_1D71D0(state->rotation, state->scroll, D_00211F00);
    func_081228((unsigned int)object, (unsigned int)func_1CA280, 1);

    path = params->path;
    if (object->timer <= 0.0f)
        func_1CA0A0(object);
    object->timer -= 1.0f;
    end_z = path->points[0].xyz.z;

    for (i = state->first; i != state->limit; i = (i + 1) % 10) {
        Object *item = state->objects[i];
        Methods *methods;

        switch (item->phase) {
        case 0: {
            float excess;
            item->position.z += 1.0f / 6.0f;
            excess = item->position.z - end_z;
            if (excess >= 0.0f) {
                item->position.z -= excess;
                Move(&item->position, &object->direction, excess);
                item->phase = 1;
                item->timer = state->length - excess;
            }
            break;
        }
        case 1:
            item->timer -= 1.0f / 6.0f;
            if (item->timer <= 0.0f) {
                if (i != state->first) {
                    Object *old = state->objects[state->first];
                    func_07CCA0(old, 1);
                    if (old->flags & 6)
                        func_07CE00(old);
                    func_081168(state->voices[i]);
                    state->first = i;
                }
                item->position.x = path->points[1].xyz.x;
                item->position.y = path->points[1].xyz.y;
                item->position.z = path->points[1].xyz.z;
                item->phase = 2;
                item->position.z += item->timer;
            } else {
                Move(&item->position, &object->direction, 1.0f / 6.0f);
            }
            break;
        case 2:
            item->position.z -= 1.0f / 6.0f;
            break;
        }

        methods = item->model->methods;
        if (methods->update != 0)
            methods->update(item);
    }
}
