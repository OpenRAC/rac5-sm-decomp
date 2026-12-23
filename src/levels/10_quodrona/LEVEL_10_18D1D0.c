/* RAC5 role
 * Symbol: func_18D1D0
 * Name: UpdateLevel10Door
 * Kind: descriptive
 * Subsystem: Level objects / Doors
 * Confidence: high
 * Behavior: Runs one frame of a sliding door. It records which side of the
 *   door the view is on, then acts on the mode: 6 slides the door to the
 *   second point of its path with a smooth curve, 7 keeps it open until a
 *   volume, link or trigger closes it, 8 slides it back, and 9 to 13 wait
 *   closed for a volume, for watched objects to be gone or for a linked
 *   object. While it slides it updates the registered bounds and keeps its
 *   sound playing.
 * Evidence: The class table names this address the update slot of
 *   Level10Door. The activation function at 0x18CCD0 sets the same modes and
 *   settings, func_084D08 is the point-in-volume test and func_0958E0 stores
 *   the bounds. The two calls func_18DF50 and func_18DE90 play lists of ids
 *   whose meaning is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x18D1D0; one complete USA placement
 */

/* LEVEL_10.REL:0x18D1D0 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 position;
} Matrix;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near_distance;
    float far_distance;
} Sound;

typedef struct {
    unsigned int key;
    char pad04[4];
    Sound *sound;
} DoorKind;

typedef struct {
    char pad00[0xC];
    int first;
    int second;
    int third;
    char pad18[0x1C];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
    char pad08[0x1C];
    unsigned int key;
    char pad28[0x17];
    unsigned char mode;
} Class;

typedef struct Object Object;

typedef struct Proxy {
    struct Proxy *next;
    char pad04[0xA];
    unsigned char kind;
    unsigned char far;
    Object *owner;
    struct Proxy *previous;
} Proxy;

typedef struct {
    Proxy proxy;
    unsigned char side;
    unsigned char active;
} State;

typedef struct {
    char pad00[4];
    Vec4 *points;
} Path;

typedef struct {
    int used;
    char pad04[0x18];
} Slot;

struct TriggerVolume;

typedef struct {
    Object *watched;
    struct TriggerVolume *volume;
    struct TriggerVolume *second_volume;
    Path *path;
    float duration;
    float rate;
    DoorKind *kind;
    char *voice;
    unsigned char one_way;
    unsigned char ids[3][8];
    unsigned char opened;
    unsigned char held;
    unsigned char triggered;
    Object *lock;
    Object *third_object;
    struct TriggerVolume *area;
    Object *fourth_object;
    struct TriggerVolume *open_volume;
    struct TriggerVolume *close_volume;
} Settings;

struct Object {
    char pad00[0x20];
    Vec4 front;
    Vec4 position;
    Class *class_data;
    unsigned char part;
    unsigned char mode;
    unsigned char step;
    char pad47[0x0D];
    Settings *settings;
    void *state;
    int id;
    char pad60[4];
    int flags;
    char pad68[8];
    float progress;
};

typedef struct {
    char pad00[0x68];
} Pool;

extern Matrix D_0023E540;
extern Pool D_00238AF8[];

extern Object *func_000F68(void);
extern int func_084D08(const struct TriggerVolume *volume, const float *point);
extern void func_081000(Object *object, Sound *sound, char **voice, int loop, int a4, int a5, int priority, int a7, float volume, float pitch, float near_distance, float far_distance);
extern void func_081168(char *record);
extern int func_0823F0(Vec4 *low, Vec4 *high, Object *object);
extern void func_0958E0(Pool *pool, Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags);
extern int func_17C128(Object *object);
extern void func_18DE90(Object *object);
extern void func_18DF50(Object *object);

static __inline__ Matrix *GetView(void)
{
    return &D_0023E540;
}

static __inline__ void Subtract(Vec3 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const Vec3 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ int InVolume(const struct TriggerVolume *volume, const Vec4 *point)
{
    return func_084D08(volume, &point->x);
}

static __inline__ void UpdateSide(Object *object)
{
    Vec3 delta;

    Subtract(&delta, &GetView()->position, &object->position);
    ((State *)object->state)->side = Dot(&delta, &object->front) > 0.0f;
}

static __inline__ float Smooth(const float *from, const float *to, float t)
{
    float square;

    if (t <= 0.0001f)
        return *from;
    if (t >= 0.999f)
        return *to;
    square = t * t;
    return (*to - *from) * (square * -2.0f * t + square * 3.0f) + *from;
}

static __inline__ void SmoothPoint(Vec4 *out, const Vec4 *from, const Vec4 *to, float t)
{
    out->x = Smooth(&from->x, &to->x, t);
    out->y = Smooth(&from->y, &to->y, t);
    out->z = Smooth(&from->z, &to->z, t);
}

static __inline__ unsigned int ProxyFlags(Object *object)
{
    Part *part = &object->class_data->parts[object->part];
    unsigned int base = object->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

    if (part->first == 0)
        flags = plain;
    if (part->second != 0)
        flags |= 0x100;
    if (part->third != 0)
        flags |= 0x200;
    if (object->class_data->mode == 1)
        flags |= 0x800;
    if (((unsigned int)object->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static __inline__ int IsFar(const Vec4 *low, const Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Unlink(Proxy *proxy)
{
    if (proxy->previous != 0) {
        proxy->previous->next = proxy->next;
        if (proxy->next != 0)
            proxy->next->previous = proxy->previous;
        proxy->previous = 0;
    }
}

static __inline__ void Insert(Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags, int far)
{
    Unlink(proxy);
    proxy->far = far;
    func_0958E0(&D_00238AF8[far], proxy, low, high, flags);
}

static __inline__ void UpdateProxy(Proxy *proxy, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_0823F0(&low, &high, proxy->owner) != 0) {
        Insert(proxy, &low, &high, flags, IsFar(&low, &high));
    } else {
        Unlink(proxy);
    }
}

static __inline__ void PlaySound(Object *object, Settings *settings)
{
    if (settings->voice == 0) {
        Sound *sound = settings->kind->sound;

        if (sound != 0)
            func_081000(object, sound, &settings->voice, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near_distance, sound->far_distance);
    }
}

static __inline__ void StopSound(Settings *settings)
{
    if (settings->voice != 0) {
        func_081168(settings->voice);
        settings->voice = 0;
    }
}

static __inline__ int CountUsed(Object *object)
{
    Slot *slot = object->state;
    Slot *end = slot + 12;
    int count = 0;

    do {
        if (slot->used != 0)
            count++;
        slot++;
    } while (slot < end);
    return count;
}

void func_18D1D0(Object *object)
{
    Settings *settings = object->settings;
    State *state = object->state;
    Object *player;

    if (settings->area != 0 && InVolume(settings->area, &GetView()->position))
        settings->triggered = 1;
    player = func_000F68();
    if (player != 0 && state->active != 0) {
        if (settings->close_volume == 0 || !InVolume(settings->close_volume, &player->position)) {
            if (settings->second_volume == 0 || InVolume(settings->second_volume, &player->position)) {
                UpdateSide(object);
                state->active = 0;
            }
        }
    }

    switch (object->mode) {
    case 6: {
        unsigned char side;

        func_18DF50(object);
        settings->opened = 1;
        side = state->side;
        UpdateSide(object);
        if (object->step == 1 && state->side != side)
            object->step = 0;
        if (object->progress < 1.0f) {
            Vec4 *points = settings->path->points;

            SmoothPoint(&object->position, &points[0], &points[1], object->progress);
            UpdateProxy(&state->proxy, ProxyFlags(object) | 0x10);
            object->progress += settings->rate;
            PlaySound(object, settings);
        } else {
            StopSound(settings);
            object->mode = 7;
        }
        break;
    }
    case 7: {
        unsigned char side;
        int inside;

        func_18DF50(object);
        if (settings->held != 0)
            break;
        if (settings->lock != 0 && settings->open_volume != 0) {
            Object **member = settings->lock->state;
            unsigned int i;

            for (i = 0; i < 12; member++, i++) {
                Object *other = *member;

                if (other != 0 && (other->flags & 1) && other->class_data->key != 0xDFEB1753
                    && InVolume(settings->open_volume, &other->position))
                    break;
            }
            if (i != 12)
                break;
        }
        if (settings->triggered != 0) {
            object->mode = 8;
            object->progress = 1.0f - object->progress;
            break;
        }
        side = state->side;
        UpdateSide(object);
        if (object->step == 1) {
            if (state->side == side)
                break;
            object->step = 0;
        }
        if (settings->volume == 0)
            break;
        if (func_000F68() == 0)
            break;
        inside = InVolume(settings->volume, &GetView()->position);
        if (InVolume(settings->volume, &func_000F68()->position))
            break;
        if (!((inside && settings->one_way != 0) || (!inside && settings->one_way == 0)))
            break;
        object->mode = 8;
        object->progress = 1.0f - object->progress;
        if (settings->one_way != 0)
            settings->volume = 0;
        StopSound(settings);
        break;
    }
    case 8: {
        Vec4 *points;

        func_18DF50(object);
        points = settings->path->points;
        SmoothPoint(&object->position, &points[1], &points[0], object->progress);
        UpdateProxy(&state->proxy, ProxyFlags(object) | 0x10);
        object->progress += settings->rate;
        if (object->progress > 1.0f) {
            StopSound(settings);
            object->mode = 9;
            break;
        }
        if (settings->volume != 0 && InVolume(settings->volume, &GetView()->position) && settings->triggered == 0) {
            StopSound(settings);
            object->mode = 6;
            object->progress = 1.0f - object->progress;
            break;
        }
        PlaySound(object, settings);
        break;
    }
    case 9:
        func_18DE90(object);
        if (settings->triggered != 0) {
            object->mode = 11;
            break;
        }
        if (settings->one_way != 0 && settings->opened != 0)
            break;
        if (settings->volume != 0 && InVolume(settings->volume, &GetView()->position)) {
            object->mode = 6;
            object->progress = 0.0f;
        }
        break;
    case 10:
        func_18DE90(object);
        if (settings->watched != 0 && CountUsed(settings->watched) == 0) {
            object->mode = 6;
            object->progress = 0.0f;
        }
        break;
    case 11:
        func_18DE90(object);
        if (settings->watched != 0 && CountUsed(settings->watched) == 0) {
            object->mode = 6;
            object->progress = 0.0f;
            settings->area = 0;
            settings->triggered = 0;
        }
        break;
    case 12:
        func_18DE90(object);
        if ((settings->third_object->flags & 7) != 1) {
            object->mode = 6;
            object->progress = 0.0f;
            object->step = 1;
        }
        break;
    case 13:
        func_18DE90(object);
        if (!func_17C128(settings->fourth_object)) {
            object->mode = 9;
            object->progress = 0.0f;
            object->step = 1;
        }
        break;
    }
}
