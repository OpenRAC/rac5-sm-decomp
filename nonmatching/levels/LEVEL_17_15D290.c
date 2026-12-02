/* USA LEVEL_17.REL:0x15D290.
 * 896 bytes in each of LEVEL_17, LEVEL_18 and LEVEL_19. The divpad route
 * leaves 183, 187 and 187 differing words, all beginning at +0x24.
 * Reopen with a reviewed dispatch contract and local link/data bindings.
 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, position;
} Transform;

typedef struct Link Link;
struct Link {
    Link *next;
    char pad04[0x10];
    Link *previous;
};

typedef struct {
    Transform transform;
    char pad40[0xC2];
    unsigned short request;
    char pad104[4];
    unsigned short started, enabled;
    char pad10C[0xF4];
    Vec4 motion;
    char pad210[0x38C];
    Transform *attachment;
    char pad5A0[0xA30];
    Link link;
} Actor;

typedef struct {
    char pad00[8];
    float active;
} EffectData;

typedef struct {
    char pad00[0x58];
    EffectData *data;
} Effect;

extern Vec4 D_001C01C8;
extern float sqrtf(float square);
extern Effect *func_15B980(int id);
extern void func_047F78(Actor *actor);
extern void func_043C80(Actor *actor);
extern void func_15D620(Actor *actor);
extern void func_15D890(int id);
extern void func_037E40(char *actor, int request);

static __inline__ void unlink_actor(Link *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

static __inline__ void normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.384185791015625e-7f)) {
        float scale = 1.0f / sqrtf(square);
        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
    out->w = 0.0f;
}

static __inline__ void copy4(Vec4 *out, const Vec4 *value)
{
    out->x = value->x;
    out->y = value->y;
    out->z = value->z;
    out->w = value->w;
}

void func_15D290(Actor *actor)
{
    Transform *transform;
    Transform *attachment;
    unsigned short request;

    if (actor->attachment == 0)
        return;
    if (actor->started == 0) {
        Effect *effect = func_15B980((int)actor);
        if (effect != 0 && 0.5f <= effect->data->active) {
            actor->enabled = 1;
            actor->started = 1;
        }
    }
    unlink_actor(&actor->link);
    func_047F78(actor);
    func_043C80(actor);

    transform = &actor->transform;
    transform->forward.y = 0.0f;
    transform->forward.z = actor->motion.z;
    transform->forward.x = actor->motion.x;
    transform->forward.w = 0.0f;
    normalize(&transform->forward);
    cross(&transform->right, &D_001C01C8, &transform->forward);
    normalize(&transform->right);
    cross(&transform->up, &transform->forward, &transform->right);
    attachment = actor->attachment;
    copy4(&attachment->forward, &transform->forward);
    copy4(&attachment->right, &transform->right);
    copy4(&attachment->up, &transform->up);
    copy4(&attachment->position, &transform->position);
    func_15D620(actor);
    func_15D890((int)actor);
    request = actor->request;
    if ((unsigned int)(request - 0x29) < 10)
        func_037E40((char *)actor, (short)request);
}
