/* USA LEVEL_05 0x18C3F8, pinned / gnu-ee-trial, -O2 -G0.
 * 1612/1608 linked bytes, 399 differing words from the entry frame.
 * Recover the original state frame and collision-node movement lifetimes. */

typedef struct Object Object;
typedef struct Node Node;
typedef struct Path Path;
typedef struct Voice Voice;
typedef struct Primitive Primitive;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    unsigned char pad_00[0x14];
    float settings[4];
} Sound;

typedef struct {
    unsigned char pad_00[8];
    float speed;
} Animation;

typedef struct {
    float idle;
    float active;
    Path *path;
    unsigned char waypoint;
    unsigned char direction;
} Config;

typedef struct {
    unsigned char count;
    Primitive *data;
} CollisionShapes;

typedef struct {
    unsigned char pad_00[0xC];
    CollisionShapes *collision;
} ModelEntry;

typedef struct {
    unsigned char pad_00[4];
    ModelEntry *entries;
} ModelTable;

struct Node {
    Node *next;
    unsigned char pad_04[8];
    unsigned short flags_low;
    unsigned char kind;
    unsigned char tree;
    Object *owner;
    Node *previous;
    unsigned int flags;
    float position[3];
};

struct Object {
    unsigned char pad_00[0x30];
    float position[4];
    ModelTable *model;
    unsigned char pad_44;
    unsigned char phase;
    unsigned char step;
    unsigned char pad_47;
    Animation *animation;
    unsigned char pad_4C[8];
    Config *config;
    Node *node;
    unsigned char pad_5C[8];
    unsigned int flags;
    unsigned char pad_68[8];
    float timer;
};

typedef struct {
    unsigned char storage[0x68];
} CollisionTree;

typedef struct {
    unsigned char pad_00[0x30];
    float position[4];
    unsigned char pad_40[0x2F4];
    Object *standing_on;
    unsigned char pad_338[0x76C];
    float displacement[3];
} Player;

extern Sound *D_001F78E4;
extern Player D_00220E40;
extern CollisionTree D_0021B3F8[];

extern int rand(void);
extern float cosf(float);
extern float sinf(float);
extern void func_07E070(Object *, Sound *, Voice **, int, int, int, unsigned char, int,
                       float, float, float, float);
extern float func_07A118(Object *);
extern float func_07A098(Object *, unsigned int);
extern int func_014D08(float *, Path *, unsigned char *, int, int, int, float);
extern int func_07F460(Vec4 *, Vec4 *, Object *);
extern void func_092C68(CollisionTree *, Node *, Vec4 *, Vec4 *, unsigned int);
extern void func_01E050(float *, Primitive *, int, Object *, float);

static __inline__ void PlaySound(Object *object)
{
    Sound *sound = D_001F78E4;
    if (sound) {
        func_07E070(object, sound, 0, 0, 0, 0, 0, 1,
                    sound->settings[0], sound->settings[1],
                    sound->settings[2], sound->settings[3]);
    }
}

static __inline__ void Unlink(Node *node)
{
    if (node->previous) {
        node->previous->next = node->next;
        if (node->next)
            node->next->previous = node->previous;
        node->previous = 0;
    }
}

void func_18C3F8(Object *object)
{
    Config *config = object->config;
    Node *node = object->node;
    int push = 0;
    int i;

    if (object->phase == 0) {
        if (object->step == 0) {
            if (D_00220E40.standing_on == object)
                object->step = 1;
        } else if (object->step == 1) {
            object->timer -= 0.033333335f;
            if (object->timer <= 0.0f) {
                PlaySound(object);
                object->timer = 0.0f;
                object->phase = 1;
                object->flags &= ~0x800u;
                object->step = 0;
                object->animation->speed = 0.100000009f;
            }
        }
    } else if (object->phase == 1) {
        if (object->step == 0) {
            object->timer += 0.033333335f;
            if (1.0f <= object->timer) {
                unsigned int flags = node->flags | 8;
                object->animation->speed = 2.0f;
                node->flags_low = flags;
                node->flags = flags;
                object->step = 1;
            } else {
                float sample = (float)rand() * 4.656612873e-10f;
                float angle = (sample + sample) * 3.1415927f;
                float x = cosf(angle);
                float z = sinf(angle);
                float radius = (float)rand() * 4.656612873e-10f * 0.1f + 0.0f;
                object->position[0] = node->position[0] + x * radius;
                object->position[2] = node->position[2] + z * radius;
            }
        }
        if (object->step == 1) {
            float time = func_07A118(object);
            push = 1;
            if (func_07A098(object, 0) <= time) {
                object->phase = 2;
                object->timer = config->active;
            }
        }
    } else if (object->phase == 2) {
        push = 1;
        object->timer -= 0.033333335f;
        if (object->timer <= 0.0f) {
            unsigned int flags;
            PlaySound(object);
            flags = node->flags & ~8u;
            node->flags_low = flags;
            node->flags = flags;
            object->phase = 3;
            object->flags &= ~0x800u;
            object->animation->speed = -2.0f;
            for (i = 0; i < 3; i++)
                object->position[i] = node->position[i];
        }
    } else if (object->phase == 3) {
        if (func_07A118(object) <= 0.0f) {
            object->phase = 0;
            object->step = 0;
            object->timer = config->idle;
            object->flags |= 0x800u;
        }
    }

    if (config->path) {
        float previous[3];
        float delta[3];
        Vec4 low;
        Vec4 high;
        unsigned int flags;
        for (i = 0; i < 3; i++)
            previous[i] = node->position[i];
        func_014D08(node->position, config->path, &config->waypoint, 1, 0, 0, 0.06666667f);
        for (i = 0; i < 3; i++) {
            delta[i] = node->position[i] - previous[i];
            object->position[i] += delta[i];
        }
        if (D_00220E40.standing_on == object) {
            for (i = 0; i < 3; i++)
                D_00220E40.displacement[i] += delta[i];
        }
        flags = node->flags;
        if (func_07F460(&low, &high, node->owner)) {
            int tree = high.x - low.x > 8.0f || high.z - low.z > 8.0f;
            Unlink(node);
            node->tree = tree;
            func_092C68(&D_0021B3F8[tree], node, &low, &high, flags);
        } else {
            Unlink(node);
        }
    }
    if (push) {
        CollisionShapes *shape = object->model->entries->collision;
        float position[3];
        position[0] = D_00220E40.position[0];
        position[1] = D_00220E40.position[1] + 0.1f;
        position[2] = D_00220E40.position[2];
        func_01E050(position, shape->data, shape->count, object, 0.3f);
        position[1] -= 0.1f;
        for (i = 0; i < 3; i++)
            D_00220E40.displacement[i] += position[i] - D_00220E40.position[i];
    }
}
