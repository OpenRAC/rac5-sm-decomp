/* RAC5 role
 * Symbol: func_1C8A30
 * Name: UpdateFlameTrap
 * Kind: descriptive
 * Subsystem: Mobys / Flame trap
 * Confidence: medium
 * Behavior: Update of an object with four flame nozzles that switches
 *   between a pause of 100 frames and a burning phase of 50 frames. In the
 *   first part of the pause it only emits fading smoke, in the burning phase
 *   flames, sparks and smoke with fixed rates; fractions of a particle are
 *   carried to the next frame. When the burning phase starts a sound is played
 *   and its end stops the sound. In every active frame the bodies listed in
 *   the world record are tested against its flat box: a touched body is pushed
 *   out, damaged with 3, given an impulse and ignored for the next 12 frames.
 * Evidence: func_0EC588 creates particles from an emitter, a preset and a
 *   count, D_003E89F8, D_003E8A38 and D_003E8A78 are the three presets filled
 *   by LEVEL_08_1C9250, func_12EDB8 pushes a circle out of a box and
 *   func_2201E8 stores a body with a time. LEVEL_08_1C9170 attaches three
 *   emitters and the sound to the same record. The name of the object and the
 *   order of the two phases are read from the code only.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1C9F40
 */

/* LEVEL_08.REL:0x1C9F40 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y;
} Vec2;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct {
    char pad00[0x40];
} Preset;

typedef struct {
    char pad00[0x14];
} Emitter;

typedef struct {
    const Matrix *matrix;
    float angle;
    const Preset *preset;
} EmitInfo;

typedef struct {
    Emitter *emitter;
    int count;
} EmitTarget;

typedef struct {
    void *items[8];
    unsigned char timers[8];
    unsigned char count;
} HitList;

typedef struct {
    void *link;
    char pad04[4];
    float flame_counts[4];
    float spark_counts[4];
    float smoke_counts[4];
    Emitter flames;
    Emitter sparks;
    Emitter smoke;
    char *voice;
    HitList hits;
} Trap;

typedef struct Object Object;

typedef struct {
    char pad00[0x20];
    int (*damage)(Object *object, float amount, int element, int hit_class, const Vec4 *point, const Vec4 *direction, Object *source);
} ObjectClass;

struct Object {
    Matrix matrix;
    ObjectClass *object_class;
    char pad44;
    unsigned char state;
    char pad46[0x58 - 0x46];
    Trap *trap;
    char pad5C[0x70 - 0x5C];
    float timer;
};

typedef struct {
    char pad00[4];
    void (*push)(Object *body, Object *source, const Vec2 *impulse, const Vec2 *position, int sound);
    char pad08[8];
    float mass;
} Mover;

typedef struct {
    Object *body;
    Mover *mover;
} Slot;

typedef struct {
    Slot slots[8];
    char pad40[4];
    unsigned char count;
} SlotList;

typedef struct {
    char pad00[0x58];
    SlotList *list;
} World;

typedef struct {
    char pad00[0x14];
    float radius;
} Contact;

extern struct {
    Sound *sound;
} D_00252048;
extern Vec2 D_00272230;
extern Vec3 D_00272250[4];
extern Preset D_003E89F8;
extern Preset D_003E8A38;
extern Preset D_003E8A78;

extern float floorf(float x);
extern void func_2200D8(HitList *list);
extern int func_220160(HitList *list, void *item);
extern void func_2201E8(HitList *list, void *item, int time);
extern void func_137108(Vec4 *out, const Matrix *matrix, const Vec3 *vector);
extern void func_0EC588(float start, float step, const EmitTarget *target, const EmitInfo *info, int count);
extern void func_088940(Object *object, Sound *sound, char **voice, int a3, int a4, int a5, int a6, int a7, float volume, float pitch,
                        float near, float far);
extern void func_088AA8(char *voice);
extern int func_12EDB8(float *x, float *z, Vec2 *normal, const Matrix *matrix, const Vec2 *extent, float radius);
extern void func_1FB618(World *world, const Contact *contacts, int index, const Vec2 *normal, int sound);
extern long func_07B240(Object *body);
extern void func_07B2A0(Object *body, float a, float b, int a1, int a2, int a3);

static __inline__ void PlaySound(Object *object, Sound *sound, char **voice)
{
    if (sound != 0)
        func_088940(object, sound, voice, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

static __inline__ void CopyMatrix(Matrix *out, const Matrix *a)
{
    out->forward.x = a->forward.x;
    out->forward.y = a->forward.y;
    out->forward.z = a->forward.z;
    out->forward.w = a->forward.w;
    out->right.x = a->right.x;
    out->right.y = a->right.y;
    out->right.z = a->right.z;
    out->right.w = a->right.w;
    out->up.x = a->up.x;
    out->up.y = a->up.y;
    out->up.z = a->up.z;
    out->up.w = a->up.w;
    out->position.x = a->position.x;
    out->position.y = a->position.y;
    out->position.z = a->position.z;
    out->position.w = a->position.w;
}

static __inline__ void Emit(Emitter *emitter, const EmitInfo *info, float rate, float *count)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float start;
    float next;
    float whole;

    start = *count;
    next = start + rate;
    whole = floorf(next);
    if (whole > 0.0f) {
        EmitTarget target;

        target.emitter = emitter;
        target.count = 1;
        func_0EC588((1.0f - start) * step, step, &target, info, (int)whole);
        *count = next - whole;
    } else {
        *count = next;
    }
}

static __inline__ void Start(Object *object)
{
    object->state = 1;
    object->timer = 50.0f;
    PlaySound(object, D_00252048.sound, &object->trap->voice);
}

static __inline__ void Stop(Object *object)
{
    Trap *trap = object->trap;

    object->state = 0;
    object->timer = 100.0f;
    trap->hits.count = 0;
    func_088AA8(trap->voice);
}

static __inline__ int TouchesBox(const Object *object, const Object *body, float radius, Vec2 *position, Vec2 *normal)
{
    position->x = body->matrix.position.x;
    position->y = body->matrix.position.z;
    return func_12EDB8(&position->x, &position->y, normal, &object->matrix, &D_00272230, radius);
}

void func_1C8A30(Object *object, World *world, const Contact *contacts)
{
    Trap *trap = object->trap;
    unsigned int count;
    unsigned int i;
    unsigned int k;

    func_2200D8(&trap->hits);
    object->timer -= 1.0f;
    if (object->state == 0) {
        float left = object->timer - 75.0f;

        if (left > 0.0f) {
            float rate = left / 25.0f;
            unsigned int j;
            EmitInfo info;
            Matrix matrix;

            CopyMatrix(&matrix, &object->matrix);
            info.matrix = &matrix;
            info.angle = 0.5235987901687622f;
            info.preset = &D_003E8A78;
            for (j = 0; j < 4; j++) {
                func_137108(&matrix.position, &object->matrix, &D_00272250[j]);
                Emit(&trap->smoke, &info, rate, &trap->smoke_counts[j]);
            }
        } else if (object->timer <= 0.0f) {
            Start(object);
        } else {
            return;
        }
    } else if (object->timer <= 0.0f) {
        Stop(object);
        return;
    }
    {
        EmitInfo info;
        Matrix matrix;

        CopyMatrix(&matrix, &object->matrix);
        info.matrix = &matrix;
        for (i = 0; i < 4; i++) {
            info.angle = 0.26179939508438110f;
            func_137108(&matrix.position, &object->matrix, &D_00272250[i]);
            info.preset = &D_003E89F8;
            Emit(&trap->flames, &info, 2.0f, &trap->flame_counts[i]);
            info.preset = &D_003E8A38;
            Emit(&trap->sparks, &info, (0.25f * STEP), &trap->spark_counts[i]);
            info.preset = &D_003E8A78;
            info.angle = 0.5235987901687622f;
            Emit(&trap->smoke, &info, 1.0f, &trap->smoke_counts[i]);
        }
    }
    count = world->list->count;
    for (k = 0; k < count; k++) {
        Slot *slot = &world->list->slots[k];
        Object *body = slot->body;
        Vec2 position;
        Vec2 normal;
        Vec2 impulse;

        if (!func_220160(&trap->hits, body)) {
            if ((unsigned char)TouchesBox(object, body, contacts[k].radius, &position, &normal)) {
                float scale;

                func_1FB618(world, contacts, k, &normal, 0);
                body->object_class->damage(body, 3.0f, 2, 3, 0, 0, object);
                scale = (0.3333333432674408f * STEP) / slot->mover->mass;
                impulse.x = scale * normal.x;
                impulse.y = scale * normal.y;
                slot->mover->push(body, object, &impulse, 0, 0);
                func_2201E8(&trap->hits, body, 12);
                if (func_07B240(body))
                    func_07B2A0(body, 0.0f, 0.0f, 0, 0, 0);
            }
        }
    }
}
