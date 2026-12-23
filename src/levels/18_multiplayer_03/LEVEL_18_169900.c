/* RAC5 role
 * Symbol: func_169900
 * Name: UpdateAttachedActor
 * Kind: descriptive
 * Subsystem: Multiplayer / Actor update
 * Confidence: medium
 * Behavior: Per-frame update of an actor that carries an attachment; it does
 *   nothing without one. Until the actor has started it asks func_167FF0 for
 *   an effect, marks the actor as started and enabled when that effect is
 *   active, and takes the actor out of its list. It then builds a rotation
 *   from the horizontal part of the vector at 0x200 and the up axis
 *   D_001CE2C8, writes it to the actor and copies the whole transform to the
 *   attachment. Last it runs two further update calls and passes the requested
 *   number to func_036E20 when it lies between 0x29 and 0x32. Returns nothing.
 * Evidence: The rotation comes from two cross products and normalizations
 *   with the limit 2.384e-7, and the attachment receives the same 16 floats as
 *   the actor. func_042C60 is the accepted heading update of the same actor;
 *   its result is not used here. The role of func_036E20 and the owner class
 *   are not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x169900; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x169900 */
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

extern Vec4 D_001CE2C8;
extern float sqrtf(float square);
extern Effect *func_167FF0(Actor *actor);
extern void func_046F58(Actor *actor);
extern float func_042C60(Actor *actor);
extern void func_169C90(Actor *actor);
extern void func_169F00(Actor *actor);
extern void func_036E20(char *actor, int request);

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
}

static __inline__ void Set4(Vec4 *out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

static __inline__ int IsActive(Effect *effect)
{
    return effect->data->active >= 0.5f;
}

void func_169900(Actor *actor)
{
    Transform *transform;
    Transform *attachment;
    unsigned short request;
    Effect *effect;

    if (actor->attachment == 0)
        return;
    if (actor->started == 0) {
        effect = func_167FF0(actor);
        if (effect != 0 && (unsigned char)IsActive(effect)) {
            actor->started = 1;
            actor->enabled = 1;
        }
        unlink_actor(&actor->link);
    }
    func_046F58(actor);
    func_042C60(actor);

    transform = &actor->transform;
    transform->forward.x = actor->motion.x;
    transform->forward.y = transform->forward.w = 0.0f;
    transform->forward.z = actor->motion.z;
    normalize(&transform->forward);
    cross(&transform->right, &D_001CE2C8, &transform->forward);
    transform->right.w = 0.0f;
    normalize(&transform->right);
    cross(&transform->up, &transform->forward, &transform->right);
    transform->up.w = 0.0f;
    attachment = actor->attachment;
    attachment->forward.x = transform->forward.x;
    attachment->forward.y = transform->forward.y;
    attachment->forward.z = transform->forward.z;
    attachment->forward.w = transform->forward.w;
    attachment->right.x = transform->right.x;
    attachment->right.y = transform->right.y;
    attachment->right.z = transform->right.z;
    attachment->right.w = transform->right.w;
    attachment->up.x = transform->up.x;
    attachment->up.y = transform->up.y;
    attachment->up.z = transform->up.z;
    attachment->up.w = transform->up.w;
    attachment->position.x = transform->position.x;
    attachment->position.y = transform->position.y;
    attachment->position.z = transform->position.z;
    attachment->position.w = transform->position.w;
    func_169C90(actor);
    func_169F00(actor);
    request = actor->request;
    if ((unsigned int)(request - 0x29) < 10)
        func_036E20((char *)actor, (short)request);
}
