/* RAC5 role
 * Symbol: func_1AC7C8
 * Name: UpdateLevel08Door
 * Kind: descriptive
 * Subsystem: Actors / Doors
 * Confidence: high
 * Behavior: Per-frame update of the level 8 door. The door waits until its
 *   switch is set or until the player stands in its volume, starts a sound and
 *   moves up with a spring-driven speed to 7.75 units. It then waits until its
 *   partner object is at rest and moves down again to 0. While it moves it
 *   files its collision proxy again each frame; at the end of a full pass it
 *   releases itself or returns to the waiting state.
 * Evidence: The class callback table names Level08Door::update.
 *   ActivateLevel08Door at LEVEL_08:0x1AC5D8 sets the height to 7.75 and
 *   creates the same proxy in D_0027E978. func_08C780 tests a point against a
 *   volume, func_088940 and func_088AA8 start and stop a positional sound and
 *   func_0845F8 tears an object down. Which flag bits of the switch object
 *   count, 2 or 4, is read from the test only.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1ADC50
 */

/* LEVEL_08.REL:0x1ADC50 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Door Door;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0xC];
    int flag80, flag100, flag200;
    char pad18[0x1C];
} ClassEntry;

typedef struct {
    char pad00[4];
    ClassEntry *entries;
    char pad08[0x37];
    unsigned char mode;
} Class;

typedef struct {
    char pad00[0x14];
    float volume, pitch, near, far;
} Sound;

typedef struct Voice Voice;

typedef struct {
    char pad00[0x64];
    unsigned int flags;
} Switch;

typedef struct {
    void *volume;
    Door *partner;
    Switch *trigger;
} DoorData;

typedef struct Node Node;

struct Node {
    Node *next;
    char pad04[0xA];
    unsigned char kind, pool;
    Door *owner;
    Node *previous;
};

typedef struct {
    Node node;
    Voice *voice;
    float step, velocity;
    float height;
    int next_state;
    unsigned char alternate;
} DoorState;

struct Door {
    char pad00[0x30];
    Vec4 position;
    Class *cls;
    unsigned char class_index, state;
    char pad46[0xE];
    DoorData *data;
    DoorState *body;
    char pad5C[8];
    unsigned int flags;
};

typedef struct {
    float stiffness, damping, limit;
} Spring;

typedef struct {
    char bytes[0x68];
} Pool;

typedef struct {
    char pad00[0x30];
    Vec4 position;
} Hero;

extern float D_00237E1C;
extern Sound *D_00251A7C;
extern Sound *D_00251A80;
extern const Spring D_0026EDC8;
extern Pool D_0027E978[];
extern Hero D_002843D0;

extern int func_08C780(void *volume, const Vec4 *point);
extern void func_088940(Door *object, Sound *sound, Voice **handle, int loop, int c4, int b1, unsigned char priority, int b0, float volume, float pitch, float near, float far);
extern void func_088AA8(Voice *voice);
extern int func_089D30(void *lo, void *hi, void *object);
extern void func_09D490(Pool *pool, Node *node, Vec4 *lo, Vec4 *hi, unsigned int flags);
extern void func_0845F8(Door *object, int notify);

static __inline__ unsigned int ProxyFlags(Door *o)
{
    Class *cls = o->cls;
    ClassEntry *entry = &cls->entries[o->class_index];
    unsigned int base = o->flags & 0x1420;
    unsigned int flags = base | 1;

    if (entry->flag80 != 0)
        flags = base | 0x81;
    if (entry->flag100 != 0)
        flags |= 0x100;
    if (entry->flag200 != 0)
        flags |= 0x200;
    if (cls->mode == 1)
        flags |= 0x800;
    if ((o->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static __inline__ int IsFar(const Vec4 *a, const Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void RemoveProxy(Node *node)
{
    if (node->previous) {
        node->previous->next = node->next;
        if (node->next)
            node->next->previous = node->previous;
        node->previous = 0;
    }
}

static __inline__ void FileProxy(Node *node, Vec4 *lo, Vec4 *hi, int far, unsigned int flags)
{
    RemoveProxy(node);
    node->pool = far;
    func_09D490(&D_0027E978[far], node, lo, hi, flags);
}

static __inline__ void MoveProxy(Node *node, unsigned int flags)
{
    Vec4 lo;
    Vec4 hi;

    if (func_089D30(&lo, &hi, node->owner))
        FileProxy(node, &lo, &hi, IsFar(&lo, &hi), flags);
    else
        RemoveProxy(node);
}

static __inline__ const int *Min(const int *a, const int *b)
{
    return (*a < *b) ? a : b;
}

static __inline__ void StepSpring(float *position, float *velocity, float target, const Spring *spring)
{
    float stiffness = spring->stiffness;
    float damping = spring->damping;
    float limit = spring->limit;
    int most = 2;
    int wanted = (int)(D_00237E1C * 59.998802f);
    int steps = *Min(&wanted, &most);

    if (steps > 0) {
        do {
            *velocity = (target - *position) * stiffness - *velocity * damping;
            if (*velocity > limit) {
                *velocity = limit;
            } else if (*velocity < -limit) {
                *velocity = -limit;
            }
            *position += *velocity;
        } while (--steps != 0);
    }
}

static __inline__ const Vec4 *GetPosition(const Hero *hero)
{
    return &hero->position;
}

static __inline__ void StartSound(Door *object, DoorState *body)
{
    Sound *sound = body->alternate ? D_00251A7C : D_00251A80;

    if (sound && body->voice == 0)
        func_088940(object, sound, &body->voice, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

static __inline__ void StopSound(DoorState *body)
{
    if (body->voice)
        func_088AA8(body->voice);
}

void func_1AC7C8(Door *object)
{
    DoorData *data = object->data;
    DoorState *body = object->body;
    float step;

    switch (object->state) {
    case 0:
        if (data->trigger->flags & 6) {
            object->state = 4;
            body->velocity = 0.0f;
            body->step = 0.0f;
            body->next_state = 1;
        }
        break;
    case 1:
        if (func_08C780(data->volume, GetPosition(&D_002843D0))) {
            object->state = 2;
            StartSound(object, body);
        }
        break;
    case 2:
        StepSpring(&body->step, &body->velocity, (0.5f * STEP), &D_0026EDC8);
        step = body->step;
        body->height += step;
        if (body->height >= 7.75f) {
            step -= body->height - 7.75f;
            body->height = 7.75f;
            object->state = 3;
            body->next_state = 5;
            StopSound(body);
        }
        object->position.y += step;
        MoveProxy(&body->node, ProxyFlags(object));
        break;
    case 3:
        if (data->partner->state == 0) {
            object->state = 4;
            body->velocity = 0.0f;
            body->step = 0.0f;
            StartSound(object, body);
        }
        break;
    case 4:
        StepSpring(&body->step, &body->velocity, (0.5f * STEP), &D_0026EDC8);
        step = -body->step;
        body->height += step;
        if (body->height <= 0.0f) {
            if (body->next_state == 5) {
                StopSound(body);
                func_0845F8(object, 1);
                break;
            }
            step -= body->height;
            object->state = body->next_state;
            StopSound(body);
        }
        object->position.y += step;
        MoveProxy(&body->node, ProxyFlags(object));
        break;
    }
}
