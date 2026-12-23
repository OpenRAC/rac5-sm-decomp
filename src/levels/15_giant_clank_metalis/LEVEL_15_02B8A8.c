/* RAC5 role
 * Symbol: func_02B8A8
 * Name: DrawDebrisGroup
 * Kind: descriptive
 * Subsystem: Rendering / Lightweight models
 * Confidence: high
 * Behavior: Draws all pieces of a debris group. For each block it sorts the
 *   pieces by model, tests each one for visibility and writes a draw command:
 *   opaque pieces at the front of the command buffer, fading ones at the back.
 *   Each model's commands are submitted in at most two batches.
 * Evidence: func_060238 is the visibility test, func_029CF8 fills a command
 *   and func_02AC00 submits a batch; the buffer is D_0017B278. The opacity
 *   falls with the age of the piece. A visible piece gets its life set to 90;
 *   what counts it down is not in this function.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x02B8A8, LEVEL_21.REL + 0x02B8A8; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x02B8A8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 center;
    float radius;
} Sphere;

typedef struct {
    float m[9];
} Matrix3;

typedef struct {
    Matrix3 rotation;
    Vec3 position;
} Transform;

typedef struct {
    Transform transform;
    char pad_30[0x38];
    float age;
    float scale;
    float life;
    char pad_74[8];
    unsigned int color;
    int model;
} Instance;

typedef struct Block {
    struct Block *next;
    char pad_04[8];
    Instance *instances;
    int count;
} Block;

typedef struct {
    int data[8];
} DrawState;

typedef struct {
    char pad_00[0x10];
    float radius;
    char pad_14[0x18];
    float scale;
    char pad_30[0x80];
    DrawState state;
    char pad_D0[0x14];
} Model;

typedef struct {
    char pad_00[8];
    Block *first;
    char pad_0C[0x14];
    Model *models;
    char pad_24[8];
    float fade_rate;
    float opacity;
} Group;

typedef struct {
    char data[0x90];
} Command;

typedef struct {
    char pad_0000[0x1A9C];
    Command *front;
    Command *back;
} Renderer;

extern Renderer D_0017B278;

extern void func_029CF8(Command *command, Model *model, Matrix3 *rotation, Vec3 *position, unsigned int color, int mode, float scale);
extern void func_02AC00(int blended, Command *commands, int count, Model *model, DrawState *state, int a5, int a6);
extern void func_02C860(unsigned short *first, unsigned short *last, unsigned short *unused, int depth);
extern void func_02CAA0(unsigned short *first, unsigned short *last);
extern int func_060238(Sphere *sphere);
extern void func_0ECBF0(Matrix3 *out, void *unused, Matrix3 *in, float x, float y, float z);

static __inline__ int GetLog2(int size)
{
    int power;

    for (power = 0; size != 1; size >>= 1)
        power++;
    return power;
}

static __inline__ void Sort(unsigned short *first, unsigned short *last)
{
    if (first != last) {
        func_02C860(first, last, 0, GetLog2(last - first) * 2);
        func_02CAA0(first, last);
    }
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SetSphere(Sphere *sphere, const Vec3 *center, float radius)
{
    Copy(&sphere->center, center);
    sphere->radius = radius;
}

static __inline__ int ToByte(float value)
{
    return (int)(value * 255.9f);
}

static __inline__ unsigned short MakeKey(int kind, int index)
{
    return kind << 8 | index;
}

void func_02B8A8(Group *group)
{
    unsigned short keys[64];
    Block *block;

    for (block = group->first; block; block = block->next) {
        Instance *instances = block->instances;
        int count = block->count;
        int any = 0;
        int all = -1;
        unsigned short *key;
        unsigned short *end;
        float opacity;
        float fade_rate;
        int i;

        for (i = 0; i != count; i++) {
            int model = instances[i].model;

            all &= model;
            any |= model;
            keys[i] = MakeKey(model, i);
        }
        if (any != all)
            Sort(keys, keys + count);
        key = keys;
        end = keys + count;
        opacity = group->opacity;
        fade_rate = group->fade_rate;
        do {
            unsigned char kind = *key >> 8;
            Model *model = &group->models[kind];
            Command *front = D_0017B278.front;
            Command *back = D_0017B278.back;
            DrawState *state = &model->state;
            float scale = model->scale;
            float radius = model->radius;
            Command *first;
            int front_count;
            int back_count;

            do {
                Instance *instance = &instances[*key & 0xFF];
                Transform transform;
                Sphere sphere;
                float age = instance->age;
                float instance_scale = instance->scale;
                float size = instance_scale * scale;
                int clip;

                func_0ECBF0(&transform.rotation, 0, &instance->transform.rotation, size, size, size);
                transform.position = instance->transform.position;
                SetSphere(&sphere, &transform.position, instance_scale * radius);
                clip = func_060238(&sphere);
                if (clip != 0) {
                    Command *command;
                    unsigned int alpha;

                    instance->life = 90.0f;
                    if (front == back) {
                        key = end;
                        break;
                    }
                    alpha = ToByte((1.0f - age * fade_rate) * opacity);
                    if (alpha >= 255) {
                        command = front++;
                        alpha = 255;
                    } else {
                        command = --back;
                    }
                    func_029CF8(command, model, &transform.rotation, &transform.position,
                                (instance->color & 0xFFFFFF) | alpha << 24, clip, 1.0f / size);
                }
                key++;
            } while (key != end && *key >> 8 == kind);
            first = D_0017B278.front;
            front_count = front - first;
            back_count = D_0017B278.back - back;
            D_0017B278.front = front;
            D_0017B278.back = back;
            if (front_count)
                func_02AC00(0, first, front_count, model, state, 0, 0);
            if (back_count)
                func_02AC00(1, back, back_count, model, state, 0, 0);
        } while (key != end);
    }
}
