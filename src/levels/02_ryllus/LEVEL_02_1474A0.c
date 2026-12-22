/* RAC5 role
 * Symbol: func_1474A0
 * Name: ActivateAgentsLaser
 * Kind: descriptive
 * Subsystem: Objects / AgentsLaser
 * Confidence: high
 * Behavior: Activates an agents laser. It creates a white main sprite of
 *   size 0.05 and five trailing sprites of size 0.6, stores them in the object
 *   state and returns 0 when a sprite cannot be created, after releasing those
 *   made so far. The trailing sprites start 0.375 units behind the object, are
 *   spaced 0.15 units along its heading and each gets a random rotation stored
 *   as sine and cosine. The timer is cleared and 1 is returned.
 * Evidence: This is the activate callback of the class AgentsLaser.
 *   func_147760, its deactivate callback, releases the same six handles,
 *   func_147A08 places the main sprite, and the textures are entries 1 and 2
 *   of D_002AF2C0. The meaning of the word shared by the rotation of the main
 *   sprite, set to -1, is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1474A0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1474A0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    int parent;
    char pad04[4];
    unsigned int color;
    Vec3 pos;
    float size;
    union {
        float sine;
        unsigned int mark;
    } a;
    float cosine;
    char pad24[8];
    float height;
} Sprite;

typedef struct {
    Sprite *main;
    char pad04[0xC];
    Sprite *trail[5];
} State;

typedef struct {
    char pad00[0x20];
    Vec3 dir;
    char pad2C[4];
    Vec3 pos;
    char pad3C[0x1C];
    State *state;
    char pad5C[0x14];
    float timer;
} Obj;

typedef struct {
    unsigned short handle;
    char pad02[0x1A];
} Texture;

extern Texture D_002AF2C0[];

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern Sprite *func_09A298(int layer, int count, int texture, int d, int e);
extern Sprite *func_09A058(int layer, int count, int texture, int d, int e);
extern void func_147A08(Obj *o);
extern void func_147760(Obj *o);

static __inline__ void Scale(Vec3 *d, Vec3 *a, float k)
{
    d->x = a->x * k;
    d->y = a->y * k;
    d->z = a->z * k;
}

static __inline__ void Sum(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void Copy(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Move(Vec3 *v, Vec3 *by)
{
    v->x += by->x;
    v->y += by->y;
    v->z += by->z;
}

static __inline__ float RandRange(float lo, float range)
{
    return rand() * 4.656612873077393e-10f * range + lo;
}

static __inline__ void SetRotation(Sprite *sprite, float angle)
{
    float cosine = cosf(angle);
    float square = 1.0f - cosine * cosine;
    float sine = sqrtf(square);

    if (angle < 0.0f)
        sine = -sine;
    sprite->a.sine = sine;
    sprite->cosine = cosine;
}

int func_1474A0(Obj *o)
{
    State *state = o->state;
    Sprite *first;
    Sprite *sprite;
    Vec3 at;
    Vec3 step;
    unsigned int i;

    first = func_09A298(3, 1, D_002AF2C0[1].handle, 1, 0);
    state->main = first;
    if (first == 0)
        return 0;
    first->parent = 0;
    first->a.mark = 0xFFFFFFFF;
    first->color = 0xFFFFFFFF;
    first->size = 0.05000000074505806f;
    first->height = 0.05000000074505806f;
    func_147A08(o);
    o->timer = 0.0f;
    Scale(&at, &o->dir, -0.375f);
    Sum(&at, &o->pos, &at);
    Scale(&step, &o->dir, 0.15000000596046448f);
    for (i = 0; i < 5; i++) {
        sprite = func_09A058(0, 1, D_002AF2C0[2].handle, 1, 0);
        state->trail[i] = sprite;
        if (sprite == 0) {
            func_147760(o);
            return 0;
        }
        sprite->parent = 0;
        sprite->size = 0.6000000238418579f;
        sprite->color = 0x5522AADD;
        SetRotation(sprite, RandRange(-3.1415927410125732f, 6.2831854820251465f));
        Copy(&sprite->pos, &at);
        Move(&at, &step);
    }
    return 1;
}
