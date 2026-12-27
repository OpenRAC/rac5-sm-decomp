/* RAC5 role
 * Symbol: func_18C3F8
 * Name: UpdateUmbrellaPlatform
 * Kind: descriptive
 * Subsystem: Level 05 / Moving platforms
 * Confidence: high
 * Behavior: Per-frame update of an umbrella platform. When the player steps
 *   on it, it shakes around its rest place, then plays its fold animation and
 *   becomes passable; after the open time it returns to the rest place and
 *   plays the animation backwards. When it has a path it moves along it,
 *   carries the player and refreshes its node in the collision tree. While it
 *   is solid it pushes the player out of its shapes.
 * Evidence: The method is the update callback of the class Lvl05Umbrella.
 *   The object standing under the player is read from D_00220E40, func_014D08
 *   steps along the path, func_092C68 inserts the node in D_0021B3F8,
 *   func_01E050 pushes a point out of the shapes and func_07A098 gives the
 *   length of the animation.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x18D860
 */

/* LEVEL_05.REL:0x18D860 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Object Object;
typedef struct Voice Voice;
typedef struct Path Path;
typedef struct Primitive Primitive;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near_distance;
    float far_distance;
} Sound;

typedef struct {
    char pad00[8];
    float speed;
} Animation;

typedef struct {
    float closed_time;
    float open_time;
    Path *path;
    unsigned char waypoint;
} Config;

typedef struct Node {
    struct Node *next;
    char pad04[8];
    unsigned short short_flags;
    char pad0E;
    unsigned char tree;
    Object *owner;
    struct Node *previous;
    unsigned int flags;
    Vec4 position;
} Node;

typedef struct {
    unsigned char count;
    Primitive *primitives;
} Shapes;

typedef struct {
    char pad00[0xC];
    Shapes *shapes;
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
} Model;

struct Object {
    char pad00[0x30];
    Vec4 position;
    Model *model;
    char pad44;
    unsigned char state;
    unsigned char step;
    char pad47;
    Animation *animation;
    char pad4C[8];
    Config *config;
    Node *node;
    char pad5C[8];
    int flags;
    char pad68[8];
    float timer;
};

typedef struct {
    char data[0x68];
} Tree;

typedef struct {
    char pad000[0x30];
    Vec4 position;
    char pad040[0x2F4];
    Object *platform;
    char pad338[0x76C];
    Vec3 push;
} Player;

extern Sound *D_001F78E4;
extern Tree D_0021B3F8[];
extern Player D_00220E40;

extern int rand(void);
extern float cosf(float angle);
extern float sinf(float angle);
extern int func_014D08(Vec4 *position, Path *path, unsigned char *waypoint, int loop, int reverse, float *progress, float speed);
extern void func_01E050(Vec3 *point, Primitive *primitives, int count, Object *frame, float radius);
extern float func_07A098(Object *object, unsigned int index);
extern float func_07A118(Object *object);
extern void func_07E070(Object *object, Sound *sound, Voice **handle, int loop, int c4, int b1, unsigned char priority, int b0, float volume,
                        float pitch, float near_distance, float far_distance);
extern int func_07F460(Vec4 *low, Vec4 *high, Object *object);
extern void func_092C68(Tree *tree, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);

static __inline__ void PlaySound(Object *object, Sound *sound, Voice **handle, int loop, int c4, int b1, unsigned char priority, int b0)
{
    if (sound != 0)
        func_07E070(object, sound, handle, loop, c4, b1, priority, b0, sound->volume, sound->pitch, sound->near_distance, sound->far_distance);
}

static __inline__ float Random(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomBetween(float low, float range)
{
    return Random() * range + low;
}

static __inline__ float RandomVector(Vec3 *out, float low, float range)
{
    float angle = Random() * 2.0f * 3.1415927f;

    out->x = cosf(angle);
    out->y = sinf(angle);
    return RandomBetween(low, range);
}

static __inline__ void Copy3(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Copy(Vec3 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Raise(Vec3 *out, const Vec4 *in, float height)
{
    out->x = in->x;
    out->y = in->y + height;
    out->z = in->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec4 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Subtract3(Vec3 *out, const Vec3 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(Vec4 *out, const Vec3 *in)
{
    out->x += in->x;
    out->y += in->y;
    out->z += in->z;
}

static __inline__ void Add3(Vec3 *out, const Vec3 *in)
{
    out->x += in->x;
    out->y += in->y;
    out->z += in->z;
}

static __inline__ void SetFlags(Node *node, unsigned int flags)
{
    node->flags = flags;
    node->short_flags = flags;
}

static __inline__ int IsLarge(const Vec4 *low, const Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Unlink(Node *node)
{
    if (node->previous != 0) {
        node->previous->next = node->next;
        if (node->next != 0)
            node->next->previous = node->previous;
        node->previous = 0;
    }
}

static __inline__ void Insert(Node *node, Vec4 *low, Vec4 *high, int tree, unsigned int flags)
{
    Unlink(node);
    node->tree = tree;
    func_092C68(&D_0021B3F8[tree], node, low, high, flags);
}

static __inline__ void UpdateNode(Node *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_07F460(&low, &high, node->owner))
        Insert(node, &low, &high, IsLarge(&low, &high), flags);
    else
        Unlink(node);
}

static __inline__ void MoveAlongPath(Object *object, Config *config, Node *node)
{
    Vec3 previous;
    Vec3 offset;

    Copy(&previous, &node->position);
    func_014D08(&node->position, config->path, &config->waypoint, 1, 0, 0, (2.0f / 25.0f));
    Subtract(&offset, &node->position, &previous);
    Add(&object->position, &offset);
    if (D_00220E40.platform == object)
        Add3(&D_00220E40.push, &offset);
    UpdateNode(node, node->flags);
}

void func_18C3F8(Object *object)
{
    Config *config = object->config;
    Node *node = object->node;
    int solid = 0;
    Vec3 point;

    if (object->state == 0) {
        if (object->step == 0) {
            if (D_00220E40.platform == object)
                object->step = 1;
        } else if (object->step == 1) {
            object->timer -= (1.0f / 25.0f);
            if (object->timer <= 0.0f) {
                PlaySound(object, D_001F78E4, 0, 0, 0, 0, 0, 1);
                object->timer = 0.0f;
                object->state = 1;
                object->flags &= ~0x800;
                object->step = 0;
                object->animation->speed = (0.100000009f * STEP);
            }
        }
    } else if (object->state == 1) {
        if (object->step == 0) {
            object->timer += (1.0f / 25.0f);
            if (object->timer >= 1.0f) {
                object->animation->speed = 2.0f;
                SetFlags(node, node->flags | 8);
                object->step = 1;
            } else {
                float distance;

                distance = RandomVector(&point, 0.0f, 0.1f);
                object->position.x = node->position.x + point.x * distance;
                object->position.z = node->position.z + point.y * distance;
            }
        }
        if (object->step == 1) {
            float time;

            solid = 1;
            time = func_07A118(object);
            if (time >= func_07A098(object, 0)) {
                object->state = 2;
                object->timer = config->open_time;
            }
        }
    } else if (object->state == 2) {
        solid = 1;
        object->timer -= (1.0f / 25.0f);
        if (object->timer <= 0.0f) {
            PlaySound(object, D_001F78E4, 0, 0, 0, 0, 0, 1);
            SetFlags(node, node->flags & ~8);
            object->state = 3;
            object->flags &= ~0x800;
            object->animation->speed = -2.0f;
            Copy3(&object->position, &node->position);
        }
    } else if (object->state == 3) {
        if (func_07A118(object) <= 0.0f) {
            object->state = 0;
            object->step = 0;
            object->timer = config->closed_time;
            object->flags |= 0x800;
        }
    }

    if (config->path != 0)
        MoveAlongPath(object, config, node);

    if (solid) {
        Player *player = &D_00220E40;
        Vec3 offset;
        Shapes *shapes;

        Raise(&point, &player->position, 0.1f);
        shapes = object->model->parts->shapes;
        func_01E050(&point, shapes->primitives, shapes->count, object, 0.3f);
        point.y -= 0.1f;
        Subtract3(&offset, &point, &player->position);
        Add3(&player->push, &offset);
    }
}
