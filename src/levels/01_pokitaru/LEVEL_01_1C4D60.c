/* RAC5 role
 * Symbol: func_1C4D60
 * Name: TriggeredDoor_Update
 * Kind: inferred
 * Subsystem: Doors / Triggers
 * Confidence: high
 * Behavior: Updates a door that is worked by a trigger. A closed door opens
 *   when the player stands in its volume, when the object it watches is gone,
 *   or when its condition is no longer met. While it opens or closes, a damped
 *   spring drives its vertical speed and the collision registration is
 *   refreshed after every step. When the travel limit is reached the door is
 *   set to the exact height and its new state, and doors marked for it are
 *   hidden instead. An open door plays its closing sound and closes when
 *   neither the player nor the second tested object is in the volume. At the
 *   first update a saved open door is put straight into the open state.
 * Evidence: The class table names this callback TriggeredDoor::update.
 *   func_1C5638 starts the opening with its sound, func_1C5430 sets the open
 *   state, func_084708 tests a point against a volume, func_028738 and
 *   func_028798 add and remove the id of the door in a small list that
 *   func_0287D0 searches.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1C4D60; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1C4D60 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float stiffness;
    float damping;
    float limit;
} SpringSettings;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct {
    int pad00;
    float speed;
    float travel;
    SpringSettings spring;
    Sound *openSound;
    Sound *closeSound;
} DoorKind;

typedef struct {
    char pad00[0xC];
    int f0C;
    int f10;
    int f14;
    char pad18[0x1C];
} Rec;

typedef struct {
    int f00;
    Rec *recs;
    char pad08[0x37];
    unsigned char f3F;
} Class;

typedef struct Proxy {
    struct Proxy *next;
    char pad04[0xB];
    unsigned char far;
    void *owner;
    struct Proxy *prev;
} Proxy;

typedef struct {
    Proxy proxy;
    float offset;
    float speed;
    float acceleration;
    unsigned char started;
} State;

typedef struct Object Object;

typedef struct {
    void *volume;
    Object *watched;
    void *condition;
    unsigned char hides;
    unsigned char saved;
} Settings;

struct Object {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Class *class;
    unsigned char idx;
    unsigned char mode;
    unsigned char kind;
    char pad47[0xD];
    Settings *settings;
    State *state;
    unsigned int id;
    int pad60;
    unsigned int flags;
};

typedef struct {
    char pad00[0x68];
} Pool;

typedef struct {
    char pad00[0x30];
    float position[4];
} Player;

extern DoorKind D_00208EC8[];
extern Pool D_0022F6F8[];
extern Player D_00235140;
extern float D_001EF29C;

extern Player *func_003450(void);
extern void func_028738(unsigned int id);
extern void func_028798(unsigned int id);
extern int func_0287D0(unsigned int id);
extern void func_07C670(Object *object, int notify);
extern int func_081D90(void *min, void *max, void *owner);
extern void func_0809D0(Object *object, Sound *sound, int a, int b, int c, int d, int e, int f, float volume, float pitch, float near, float far);
extern int func_084708(const void *volume, const float *point);
extern void func_095570(Pool *pool, Proxy *proxy, Vec4 *min, Vec4 *max, unsigned int flags);
extern int func_135EF8(void);
extern void func_1C5430(Object *object);
extern void func_1C5638(Object *object);

static __inline__ Player *GetPlayer(void)
{
    return &D_00235140;
}

static __inline__ int *Min(int *a, int *b)
{
    return *a < *b ? a : b;
}

static __inline__ void Spring(float *position, float *velocity, float target, float stiffness, float damping, float limit, int steps)
{
    float speed;

    if (steps > 0) {
        do {
            speed = (target - *position) * stiffness - *velocity * damping;
            *velocity = speed;
            if (limit < speed) {
                *velocity = limit;
            } else if (speed < -limit) {
                *velocity = -limit;
            }
            steps--;
            *position = *position + *velocity;
        } while (steps != 0);
    }
}

static __inline__ void StepSpring(float *position, float *velocity, float target, SpringSettings *spring)
{
    int steps = (int)(D_001EF29C * 59.998802f);
    int most = 2;

    Spring(position, velocity, target, spring->stiffness, spring->damping, spring->limit, *Min(&steps, &most));
}

static __inline__ unsigned int ProxyFlags(Object *o)
{
    Class *class = o->class;
    Rec *rec = &class->recs[o->idx];
    unsigned int base = o->flags & 0x1420;
    unsigned int fl = base | 1;

    if (rec->f0C != 0)
        fl = base | 0x81;
    if (rec->f10 != 0)
        fl |= 0x100;
    if (rec->f14 != 0)
        fl |= 0x200;
    if (class->f3F == 1)
        fl |= 0x800;
    if ((o->flags >> 3) & 1)
        fl |= 0x400;
    return fl;
}

static __inline__ int IsFar(const Vec4 *a, const Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Unlink(Proxy *proxy)
{
    if (proxy->prev) {
        proxy->prev->next = proxy->next;
        if (proxy->next)
            proxy->next->prev = proxy->prev;
        proxy->prev = 0;
    }
}

static __inline__ void InsertProxy(Proxy *proxy, Vec4 *min, Vec4 *max, int far, unsigned int flags)
{
    Unlink(proxy);
    proxy->far = far;
    func_095570(&D_0022F6F8[far], proxy, min, max, flags);
}

static __inline__ void MoveProxy(Proxy *proxy, unsigned int flags)
{
    Vec4 min;
    Vec4 max;

    if (func_081D90(&min, &max, proxy->owner) != 0) {
        InsertProxy(proxy, &min, &max, IsFar(&min, &max), flags);
    } else {
        Unlink(proxy);
    }
}

static __inline__ void Move(Object *object, State *state, float step)
{
    object->position.y += step;
    MoveProxy(&state->proxy, ProxyFlags(object));
}

static __inline__ void PlaySound(Object *object, Sound *sound)
{
    if (sound) {
        func_0809D0(object, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
    }
}

void func_1C4D60(Object *object)
{
    State *state = object->state;
    Settings *settings = object->settings;

    if (state->started && settings->saved && func_0287D0(object->id)) {
        func_1C5430(object);
    }
    state->started = 0;
    if (object->mode == 0) {
        void *volume = settings->volume;
        Object *watched = settings->watched;
        void *condition = settings->condition;

        if ((volume && func_084708(volume, GetPlayer()->position))
            || (watched && (((watched->flags >> 1) & 3) != 0 || (watched->id == 0x95C4C5C5 && !(watched->flags & 1))))
            || (condition && !((int (*)(void *condition))func_135EF8)(condition))) {
            func_1C5638(object);
        }
    } else if (object->mode == 1) {
        DoorKind *kind = &D_00208EC8[object->kind];
        float step;

        StepSpring(&state->speed, &state->acceleration, kind->speed, &kind->spring);
        step = state->speed;
        state->offset += step;
        if ((kind->travel < 0.0f && state->offset <= kind->travel) || (kind->travel > 0.0f && state->offset >= kind->travel)) {
            if (settings->hides) {
                func_07C670(object, 1);
                return;
            }
            state->acceleration = 0.0f;
            state->speed = 0.0f;
            step -= state->offset - kind->travel;
            object->mode = 2;
            if (settings->saved) {
                func_028738(object->id);
            }
            state->offset = kind->travel;
        }
        Move(object, state, step);
    } else if (object->mode == 3) {
        DoorKind *kind = &D_00208EC8[object->kind];
        float step;

        StepSpring(&state->speed, &state->acceleration, -kind->speed, &kind->spring);
        step = state->speed;
        state->offset += step;
        if ((kind->travel > 0.0f && state->offset <= 0.0f) || (kind->travel < 0.0f && state->offset >= 0.0f)) {
            step -= state->offset;
            object->mode = 0;
            if (settings->saved) {
                func_028798(object->id);
            }
            state->offset = 0.0f;
            state->acceleration = 0.0f;
            state->speed = 0.0f;
        }
        Move(object, state, step);
    } else if (object->mode == 2) {
        void *volume = settings->volume;

        if (volume && !func_084708(volume, GetPlayer()->position) && !func_084708(volume, func_003450()->position)) {
            DoorKind *kind = &D_00208EC8[object->kind];

            PlaySound(object, kind->closeSound);
            object->mode = 3;
            if (settings->saved) {
                func_028798(object->id);
            }
        }
    }
}
