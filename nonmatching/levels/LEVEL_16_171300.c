/* USA LEVEL_16.REL 0x171300, 636-byte body.
 * Measured pinned links 596 bytes with 119 differing words.
 * The first differing byte is at +0x0.
 * Recover the correct phase-table read ordering and the original vector helper before pursuing the smaller frame.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char prefix[0x30];
    Vec3 position;
} Target;

typedef struct {
    Target *target;
    char padding04[0x30];
    unsigned char at34;
} State;

typedef struct {
    Vec3 right;
    char padding0c[0x14];
    Vec3 forward;
    char padding2c[4];
    Vec3 position;
    char padding3c[9];
    unsigned char state, phase;
    char padding47;
    char *display;
    char padding4c[0xc];
    State *data;
    char padding5c[8];
    unsigned int flags;
    char padding68[8];
    float timer;
} Obj;

extern float D_001D7980[];
extern float func_06FB28(void *obj);
extern int func_06FB50(Obj *obj, int mode);
extern int func_171EC0(char *obj);
extern void func_1715E0(Obj *obj, int mode);
extern void func_171B40(Obj *obj);
extern int func_0140C0(float *forward, float *delta);
extern void func_1039E8(void *out, void *in, float angle);

void func_171300(Obj *obj, float step)
{
    State *data = obj->data;
    Target *target;
    unsigned char state;
    float timer = obj->timer + step;

    state = obj->state;
    obj->timer = timer;
    target = data->target;

    switch (state) {
    case 0:
        if (func_06FB28(obj) <= 0.0f) {
            unsigned int index = (obj->flags >> 8) & 1U;
            *(float *)((char *)obj->display + 0x64 + index * 40) = 0.0f;
            obj->flags |= 0x800U;
        }
        if (func_171EC0((char *)obj))
            func_1715E0(obj, 2);
        break;
    case 1:
        if (45.0f < timer)
            func_1715E0(obj, 0);
        break;
    case 2:
        if (func_06FB50(obj, 0))
            func_1715E0(obj, 3);
        break;
    case 3:
        if (!func_171EC0((char *)obj)) {
            func_1715E0(obj, 0);
        } else {
            Vec3 delta;
            float angle = step * 1.5707963705062866f;
            float frame;
            unsigned int phase;

            delta.x = obj->position.x - target->position.x;
            delta.y = 0.0f;
            delta.z = obj->position.z - target->position.z;
            if (func_0140C0(&obj->forward.x, &delta.x))
                angle = -angle;
            func_1039E8(&obj->forward, &obj->forward, angle);
            obj->right.y = 0.0f;
            obj->right.x = obj->forward.z;
            obj->right.z = -obj->forward.x;
            frame = func_06FB28(obj);
            phase = obj->phase;
            if (phase < 2U) {
                if (D_001D7980[phase] <= frame) {
                    func_171B40(obj);
                    ++obj->phase;
                }
            } else if (func_06FB50(obj, 1)) {
                obj->phase = 0;
                data->at34 = 1;
            }
        }
        break;
    }
}
