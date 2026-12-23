/* RAC5 role
 * Symbol: func_18B700
 * Name: UpdateKalidonDoor
 * Kind: descriptive
 * Subsystem: Moby classes / Kalidon door
 * Confidence: high
 * Behavior: Update of a Kalidon door. It does nothing while the linked
 *   breakable object is still whole. The door slides between the two points of
 *   its path with a smooth start and end and plays the sound of its look while
 *   it moves. A closed door opens when the player enters its zone, when a
 *   trigger object is gone or when all guards of a spawner are gone. A door
 *   that closes behind the player stops at its end and waits, others close
 *   again when the player leaves the zone. While it moves, its bounding box is
 *   registered again in the near or the far grid.
 * Evidence: The class callback table names Lvl3Door::update for this address
 *   and LEVEL_03_18B358 is the activate method with the same Door record.
 *   func_084588 is the point in volume test, func_0807B0 and func_080918 start
 *   and stop a sound, func_081B70 gives the bounding box and func_0951A0
 *   inserts it into a grid. func_179B70 reads a byte of the linked object, so
 *   the breakable object is an inference.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x18B700; one complete USA placement
 */

/* LEVEL_03.REL:0x18B700 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec3 position;
    float w;
} PathPoint;

typedef struct {
    char pad_00[4];
    PathPoint *points;
} Path;

typedef struct {
    char pad_00[0x14];
    float volume;
    float pitch;
    float near_range;
    float far_range;
} Sound;

typedef struct {
    unsigned int key;
    int unk_04;
    Sound *sound;
} Look;

typedef struct {
    char pad_00[0xC];
    int unk_0C;
    int unk_10;
    int unk_14;
    char pad_18[0x1C];
} Part;

typedef struct {
    char pad_00[4];
    Part *parts;
    char pad_08[0x1C];
    unsigned int name;
    char pad_28[0x17];
    unsigned char mode;
} Model;

typedef struct Volume Volume;
typedef struct Object Object;

typedef struct {
    Object *object;
    char pad_04[0x18];
} GuardSlot;

typedef struct Proxy {
    struct Proxy *next;
    char pad_04[0xB];
    unsigned char far;
    Object *owner;
    struct Proxy *previous;
} Proxy;

typedef struct {
    Object *guards;
    Volume *open_zone;
    Volume *other_zone;
    Path *path;
    float duration;
    float step;
    Look *look;
    int voice;
    unsigned char stays_closed;
    char pad_21[0xF];
    Object *breakable;
    Object *trigger;
} Door;

struct Object {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[4];
    Model *model;
    unsigned char part;
    unsigned char mode;
    unsigned char closes;
    char pad_47[0xD];
    Door *door;
    union {
        Proxy *proxy;
        GuardSlot *slots;
    } state;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float time;
};

typedef struct {
    char pad_00[0x68];
} Grid;

enum {
    Closed,
    Opening,
    Closing,
    WaitTrigger,
    WaitGuards,
    Open
};

extern "C" {
extern Look D_002211A0[];
extern Grid D_0024A578[];

extern void func_01A0B0(Vec4 *out);
extern void func_027360(int index, unsigned char set, unsigned char clear);
extern void func_0807B0(Object *object, Sound *sound, int *voice, int loop, int c4, int b1, unsigned char priority, int b0, float volume, float pitch, float near_range, float far_range);
extern void func_080918(int voice);
extern int func_081B70(Vec4 *low, Vec4 *high, Object *object);
extern int func_084588(const Volume *volume, const Vec4 *point);
extern void func_0951A0(Grid *grid, Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags);
extern int func_179B70(Object *object);
extern void func_18C090(Object *object);
extern void func_18C190(Object *object);
}

static inline float SmoothStep(const float *start, const float *end, float t)
{
    float square;

    if (t <= 0.0001f)
        return *start;
    if (t >= 0.999f)
        return *end;
    square = t * t;
    return (*end - *start) * (square * -2.0f * t + square * 3.0f) + *start;
}

static inline void SmoothStepVector(Vec3 *d, const Vec3 *start, const Vec3 *end, float t)
{
    d->x = SmoothStep(&start->x, &end->x, t);
    d->y = SmoothStep(&start->y, &end->y, t);
    d->z = SmoothStep(&start->z, &end->z, t);
}

static inline void StopSound(int *voice)
{
    if (*voice) {
        func_080918(*voice);
        *voice = 0;
    }
}

static inline void PlayMoveSound(Object *object, Door *door)
{
    if (!door->voice) {
        Sound *sound = door->look->sound;

        if (sound)
            func_0807B0(object, sound, &door->voice, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near_range, sound->far_range);
    }
}

static inline unsigned int ProxyFlags(Object *object)
{
    Model *model = object->model;
    Part *part = &model->parts[object->part];
    unsigned int base = object->flags & 0x1420;
    unsigned int flags = base | 1;

    if (part->unk_0C != 0)
        flags |= 0x80;
    if (part->unk_10 != 0)
        flags |= 0x100;
    if (part->unk_14 != 0)
        flags |= 0x200;
    if (model->mode == 1)
        flags |= 0x800;
    if ((object->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static inline void Unlink(Proxy *proxy)
{
    if (proxy->previous != 0) {
        proxy->previous->next = proxy->next;
        if (proxy->next != 0)
            proxy->next->previous = proxy->previous;
        proxy->previous = 0;
    }
}

static inline int IsFar(const Vec4 *low, const Vec4 *high)
{
    float dx = high->x - low->x;
    float dz = high->z - low->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static inline void MoveProxy(Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags, int far)
{
    Unlink(proxy);
    proxy->far = far;
    func_0951A0(&D_0024A578[far], proxy, low, high, flags);
}

static inline void UpdateProxy(Proxy *proxy, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_081B70(&low, &high, proxy->owner))
        MoveProxy(proxy, &low, &high, flags, IsFar(&low, &high));
    else
        Unlink(proxy);
}

static inline int IsActive(Object *object)
{
    return (object->flags & 7) == 1;
}

static inline int IsDone(Object *object)
{
    int done = 0;

    if (object->model->name == 0x0DF700B4) {
        if (object) {
            GuardSlot *slots = object->state.slots;
            unsigned int count = 0;

            for (unsigned int i = 0; i < 12; i++) {
                if (slots[i].object)
                    count++;
            }
            done = count == 0;
        }
    } else {
        done = !IsActive(object);
    }
    return done;
}

extern "C" void func_18B700(Object *object)
{
    Door *door = object->door;
    Proxy *proxy = object->state.proxy;

    if (door->breakable && func_179B70(door->breakable))
        return;
    switch (object->mode) {
    case Closed: {
        Vec4 position;

        func_18C090(object);
        func_01A0B0(&position);
        if (door->open_zone && func_084588(door->open_zone, &position)) {
            object->time = 0.0f;
            object->mode = Opening;
        }
        break;
    }
    case Opening:
        func_18C190(object);
        if (object->time < 1.0f) {
            PathPoint *points = door->path->points;

            SmoothStepVector(&object->position, &points[0].position, &points[1].position, object->time);
            object->time += door->step;
            PlayMoveSound(object, door);
        } else {
            StopSound(&door->voice);
        }
        if (object->closes) {
            if (object->time >= 1.0f) {
                StopSound(&door->voice);
                object->mode = Open;
                break;
            }
        } else {
            Vec4 position;

            func_01A0B0(&position);
            if (door->open_zone && !func_084588(door->open_zone, &position)) {
                object->mode = Closing;
                object->time = 1.0f - object->time;
                StopSound(&door->voice);
                break;
            }
        }
        UpdateProxy(proxy, ProxyFlags(object));
        break;
    case Closing: {
        PathPoint *points;

        func_18C190(object);
        points = door->path->points;
        SmoothStepVector(&object->position, &points[1].position, &points[0].position, object->time);
        object->time += door->step;
        if (object->time > 1.0f) {
            StopSound(&door->voice);
            if (door->stays_closed)
                object->mode = WaitTrigger;
            else
                object->mode = Closed;
            break;
        }
        {
            Vec4 position;

            func_01A0B0(&position);
            if (door->open_zone && func_084588(door->open_zone, &position)) {
                StopSound(&door->voice);
                object->mode = Opening;
                object->time = 1.0f - object->time;
                break;
            }
        }
        PlayMoveSound(object, door);
        UpdateProxy(proxy, ProxyFlags(object));
        break;
    }
    case WaitTrigger:
        if (door->trigger && (door->trigger->flags & 6)) {
            door->stays_closed = 0;
            object->mode = Opening;
            object->time = 0.0f;
        }
        func_18C090(object);
        break;
    case WaitGuards:
        func_18C090(object);
        if (IsDone(door->guards)) {
            if (door->look == &D_002211A0[0] || door->look == &D_002211A0[1])
                func_027360(0x2F, 1, 0xFF);
            object->mode = Opening;
        }
        break;
    case Open: {
        Vec4 position;

        func_01A0B0(&position);
        if (door->open_zone && func_084588(door->open_zone, &position)) {
            object->time = 0.0f;
            object->mode = Closing;
            door->open_zone = 0;
        }
        break;
    }
    }
}
