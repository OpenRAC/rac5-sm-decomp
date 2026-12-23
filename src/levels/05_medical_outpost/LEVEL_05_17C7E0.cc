/* RAC5 role
 * Symbol: func_17C7E0
 * Name: Lvl05BoatUpdate
 * Kind: descriptive
 * Subsystem: Moby classes / Lvl05Boat
 * Confidence: high
 * Behavior: Per-frame update of the level 5 boat. At rest it starts when the
 *   player boards it, or resets itself when the camera is inside its volume.
 *   While it drives it pulls its speed toward 0.2 with a spring, turns toward
 *   the next path point, stops when the player is inside one of two volumes,
 *   moves along its path, carries a linked object or the player and files its
 *   collision node again. Two further modes fade it out and in, and the last
 *   waits for the object at the stop to finish before the boat drives on.
 * Evidence: The class callback table names Lvl05Boat::update. The parameter
 *   and node layouts are those of the accepted set-up function
 *   LEVEL_05:0x17C440, func_075DD8 is the accepted fade routine, func_015198
 *   moves along a path, func_013768 turns toward a point, func_082088 tests a
 *   volume, and func_07E070 and func_07E1D8 start and stop its sound. The
 *   object at player offset 0x334 is compared with the boat to see whether the
 *   player rides it.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x17C7E0; one complete USA placement
 */

/* LEVEL_05.REL:0x17C7E0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float m[4][4];
} Matrix;

typedef struct {
    float m[3][3];
} Mat3;

struct Object;

typedef struct {
    char pad00[0x28];
    void (*update)(struct Object *object);
} Class;

typedef struct {
    char pad00[0x0C];
    int flag_0C;
    int flag_10;
    int flag_14;
    char pad18[0x1C];
} ModelEntry;

typedef struct {
    char pad00[4];
    ModelEntry *entries;
    char pad08[8];
    Class *type;
    char pad14[0x2B];
    unsigned char kind;
} Model;

typedef struct {
    char pad00[4];
    Vec4 *points;
} Path;

typedef struct {
    char pad00[4];
} Volume;

typedef struct {
    struct Object *linked;
    Path *path;
    Volume *bounds;
    Volume *stop;
    Volume *volumes[2];
    struct Object *targets[2];
} Params;

typedef struct {
    float step;
    float time;
    float angle;
    unsigned char phase;
} Flash;

typedef struct Voice Voice;

typedef struct Node {
    struct Node *next;
    char pad04[0x0B];
    unsigned char far;
    struct Object *owner;
    struct Node **link;
    Vec3 position;
    float turn_x;
    float turn_z;
    float acceleration;
    Flash flash;
    Voice *sound;
    unsigned char point;
    unsigned char enabled;
    unsigned char which;
} Node;

typedef struct Object {
    Vec4 rows[3];
    Vec3 position;
    char pad3C[4];
    Model *model;
    unsigned char index;
    unsigned char mode;
    unsigned char phase;
    char pad47[0x0D];
    Params *params;
    Node *node;
    char pad5C[8];
    int flags;
    unsigned int color;
    char pad6C[4];
    float speed;
} Object;

typedef struct {
    char pad000[0x30];
    Vec3 position;
    char pad03C[0x2F8];
    Object *vehicle;
    char pad338[0x76C];
    Vec3 carried;
    char padAB0[4];
    Mat3 turn;
} Hero;

typedef struct {
    char pad00[0x14];
    float near_distance;
    float far_distance;
    float volume;
    float pitch;
} Sound;

typedef struct {
    Object *object;
    unsigned char mode;
    float extra;
} Target;

typedef struct {
    float stiffness;
    float damping;
    float limit;
} Spring;

typedef struct {
    char pad00[0x68];
} Grid;

extern "C" {
extern float D_001DE61C;
extern char D_001F7658[];
extern Sound *D_001F768C;
extern Spring D_001FABC8;
extern Grid D_0021B3F8[];
extern Hero D_00220E40;

extern float sqrtf(float x);
extern float func_0013D8(void);
extern void func_003A18(Vec3 *position, int mode, float radius, float angle);
extern float func_013768(Object *object, float *turn_x, float *turn_z, const Vec3 *target, const Spring *spring);
extern int func_015198(Vec3 *position, Vec3 *target, Path *path, unsigned char *point, int step, float *progress, float speed, float scale);
extern const Vec3 *func_0198F0(void);
extern void func_075DD8(Target *target, const void *settings, Flash *flash);
extern void func_079CF8(Object *object, int notify);
extern void func_07E070(Object *object, Sound *sound, Voice **handle, int loop, int c4, int b1, int priority, int b0, float near_distance, float far_distance, float volume, float pitch);
extern void func_07E1D8(Voice *voice);
extern int func_07F460(Vec4 *low, Vec4 *high, Object *object);
extern int func_082088(const Volume *volume, const Vec3 *point);
extern void func_092C68(Grid *grid, Node *node, const Vec4 *low, const Vec4 *high, unsigned int flags);
extern void func_1209C0(Mat3 *out, const Matrix *a, const Object *b);
extern void func_121BA8(Vec4 *out, const void *matrix, const Vec3 *point);
extern void func_122278(Matrix *out, const Object *in, int mode);
extern void func_17D190(Object *object);
extern void func_17D298(Object *object);
}

inline void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

inline void Add(Vec3 *v, const Vec3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

inline void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

inline void AddScaled(Vec3 *v, const Vec3 *a, float scale)
{
    float x = a->x * scale;
    float y = a->y * scale;
    float z = a->z * scale;

    v->x += x;
    v->y += y;
    v->z += z;
}

inline float Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 2.3841858e-7f)
        return 0.0f;
    length = sqrtf(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

inline float DistanceSquared(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

inline const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

inline void Pull(float *value, float *speed, float target, float stiffness, float damping, float limit, int steps)
{
    if (steps > 0) {
        do {
            float change = (target - *value) * stiffness - *speed * damping;

            *speed = change;
            if (limit < change)
                *speed = limit;
            else if (change < -limit)
                *speed = -limit;
            steps--;
            *value += *speed;
        } while (steps != 0);
    }
}

inline void UpdateSpeed(Object *object, Node *node)
{
    float *speed = &object->speed;
    float *acceleration = &node->acceleration;
    int steps;
    int most = 2;

    steps = (int)(D_001DE61C * 59.998802f);
    Pull(speed, acceleration, 0.20000002f, D_001FABC8.stiffness, D_001FABC8.damping, D_001FABC8.limit, *Min(&steps, &most));
}

inline bool IsDone(const Flash *flash)
{
    return flash->phase == 3;
}

inline void PlaySound(Object *object, Sound *sound, Voice **handle, int loop)
{
    if (sound != 0)
        func_07E070(object, sound, handle, loop, 0, 0, 0, 1, sound->near_distance, sound->far_distance, sound->volume, sound->pitch);
}

inline void StartSound(Object *object, Node *node)
{
    if (node->sound == 0)
        PlaySound(object, D_001F768C, &node->sound, 0);
}

inline void StopSound(Node *node)
{
    if (node->sound != 0) {
        func_07E1D8(node->sound);
        node->sound = 0;
    }
}

inline unsigned int ProxyFlags(Object *object)
{
    ModelEntry *entry = &object->model->entries[object->index];
    unsigned int base = object->flags & 0x1420;
    unsigned int flags = base | 1;

    if (entry->flag_0C != 0)
        flags = base | 0x81;
    if (entry->flag_10 != 0)
        flags |= 0x100;
    if (entry->flag_14 != 0)
        flags |= 0x200;
    if (object->model->kind == 1)
        flags |= 0x800;
    if (((unsigned int)object->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

inline int IsFar(const Vec4 *low, const Vec4 *high)
{
    float x = high->x - low->x;
    float z = high->z - low->z;

    if (x > 8.0f || z > 8.0f)
        return 1;
    return 0;
}

inline void Unlink(Node *node)
{
    if (node->link != 0) {
        *node->link = node->next;
        if (node->next != 0)
            node->next->link = node->link;
        node->link = 0;
    }
}

inline void FileNode(Node *node, Vec4 *low, Vec4 *high, int far, unsigned int flags)
{
    Unlink(node);
    node->far = far;
    func_092C68(&D_0021B3F8[far], node, low, high, flags);
}

inline void UpdateNode(Node *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_07F460(&low, &high, node->owner) != 0)
        FileNode(node, &low, &high, IsFar(&low, &high), flags);
    else
        Unlink(node);
}

extern "C" void func_17C7E0(Object *object)
{
    Params *params = object->params;
    Node *node = object->node;

    if (params->linked != 0 && (params->linked->flags & 8))
        params->linked = 0;
    switch (object->mode) {
    case 0:
        if (node->enabled) {
            if (func_082088(params->bounds, func_0198F0()))
                func_17D190(object);
        } else if (D_00220E40.vehicle == object) {
            object->mode = 1;
            StartSound(object, node);
            object->phase = 0;
            object->speed = 0.0f;
        }
        break;
    case 1: {
        Hero *hero = &D_00220E40;
        Vec4 rider;
        Matrix inverse;
        unsigned int i;

        if (params->linked == 0 && hero->vehicle != object)
            break;
        for (i = 0; i < 2; i++) {
            if (params->volumes[i] != 0 && func_082088(params->volumes[i], &hero->position)) {
                node->which = i;
                object->mode = 4;
                StopSound(node);
                break;
            }
        }
        if (hero->vehicle == object && !node->enabled) {
            func_122278(&inverse, object, 0);
            inverse.m[0][3] = inverse.m[1][3] = inverse.m[2][3] = 0.0f;
            inverse.m[3][3] = 1.0f;
            func_121BA8(&rider, &inverse, &hero->position);
        }
        UpdateSpeed(object, node);
        func_013768(object, &node->turn_x, &node->turn_z, &node->position, &D_001FABC8);
        if (node->enabled && DistanceSquared(func_0198F0(), &object->position) <= 25.0f) {
            func_17D298(object);
            break;
        }
        if (object->phase == 0) {
            if (func_015198(&object->position, &node->position, params->path, &node->point, 1, 0, object->speed, 1.2f))
                object->phase = 1;
        } else if (object->phase == 1) {
            Vec3 direction;
            const Vec3 *point = (const Vec3 *)&params->path->points[node->point];
            float distance;

            Subtract(&direction, point, &object->position);
            distance = Normalize(&direction);
            distance -= object->speed;
            AddScaled(&object->position, &direction, object->speed);
            if (distance <= 1.0f) {
                object->phase = 2;
                StopSound(node);
            }
        } else if (object->phase == 2) {
            if (node->enabled || !func_082088(params->stop, func_0198F0()))
                func_17D298(object);
            break;
        }
        if (node->enabled) {
            if (params->linked != 0) {
                func_003A18(&object->position, 0, 30.0f, -func_0013D8());
                Copy(&params->linked->position, &object->position);
                params->linked->position.y += 1.337f;
                if (params->linked->model->type->update != 0)
                    params->linked->model->type->update(params->linked);
            }
        } else if (hero->vehicle == object) {
            Vec4 moved;
            Vec3 direction;

            func_121BA8(&moved, object, (Vec3 *)&rider);
            Subtract(&direction, (const Vec3 *)&moved, &hero->position);
            Add(&hero->carried, &direction);
            func_1209C0(&hero->turn, &inverse, object);
        }
        UpdateNode(node, ProxyFlags(object));
        break;
    }
    case 2: {
        Target target;
        Object *linked;

        target.mode = 0;
        target.object = object;
        target.extra = -0.5f;
        func_075DD8(&target, D_001F7658, &node->flash);
        if (node->enabled)
            func_003A18(&object->position, 1, 30.0f, -func_0013D8());
        if (IsDone(&node->flash)) {
            object->flags &= ~0x8000000;
            object->mode = 1;
            object->speed = 0.0f;
            object->phase = 0;
            linked = params->linked;
            if (linked != 0) {
                linked->flags &= ~0x8000000;
                linked->flags &= ~0x400;
            }
        }
        break;
    }
    case 3: {
        Target target;
        Flash *flash = &node->flash;
        Object *linked;

        target.object = object;
        target.mode = 1;
        target.extra = -0.5f;
        func_075DD8(&target, D_001F7658, flash);
        if (IsDone(&node->flash)) {
            Object *carried = params->linked;

            func_079CF8(object, 1);
            if (node->enabled) {
                if (carried != 0)
                    func_079CF8(carried, 1);
                break;
            }
        }
        linked = params->linked;
        if (linked != 0) {
            linked->flags |= 0x8000000;
            linked->color = object->color;
        }
        break;
    }
    case 4:
        if ((params->targets[node->which]->flags & 9) == 1)
            break;
        object->mode = 1;
        StartSound(object, node);
        params->targets[node->which] = 0;
        params->volumes[node->which] = 0;
        break;
    }
}
