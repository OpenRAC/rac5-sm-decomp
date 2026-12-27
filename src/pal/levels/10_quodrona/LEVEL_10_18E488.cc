/* RAC5 role
 * Symbol: func_18E488
 * Name: UpdateStreetLight
 * Kind: descriptive
 * Subsystem: Objects / Level10StreetLight
 * Confidence: high
 * Behavior: Runs one frame of the street light by its state byte. It waits
 *   until the player is inside its trigger volume, optionally hands itself to
 *   a parent object, grows to three times its size, swings with a sine until
 *   its timer ends, then falls and turns about its foot until it leaves the
 *   ground plane or func_18EC70 reports a contact, and finally counts down and
 *   removes itself. While its shadow size is above zero it queues func_18EF68.
 *   Returns nothing.
 * Evidence: The class table names this body Level10StreetLight::update.
 *   func_18E990 is the accepted state change of the same class, func_084D08
 *   tests the volume against the player position at D_0023E540, func_18EF68
 *   draws the disc whose size is set here from the height, and func_07CCA0
 *   tears the object down. The meaning of flag 0x200000 is inferred from the
 *   two states that use it.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x18F908
 */

/* LEVEL_10.REL:0x18F908 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    struct Item *parent;
    void *volume;
} Links;

typedef struct {
    Matrix base;
    Matrix turn;
    Vec3 scale;
    float amplitude;
    float speed;
    float phase;
    float grow;
    float fall;
    float shadow;
} Aux;

typedef struct {
    Matrix matrix;
    char pad40[5];
    unsigned char state;
    char pad46[0x0E];
    Links *links;
    Aux *aux;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
} Obj;

typedef struct {
    char pad00[0x30];
    float position[4];
} Player;

extern "C" {
extern Player D_0023E540;
extern Vec3 D_0022C6D8;
extern Vec3 D_0022C6E8;
extern float sinf(float x);
extern int func_084D08(const void *volume, const float *point);
extern int func_19B428(struct Item *parent, Obj *o, Vec3 *offset, Vec3 *scale);
extern void func_18E990(Obj *o, unsigned char state);
extern int func_18EC70(Obj *o);
extern void func_18EF68(Obj *o);
extern void func_124488(Vec4 *x, Vec4 *y, Vec4 *z, float sx, float sy, float sz);
extern void func_123238(Matrix *out, Matrix *a, Matrix *b);
extern void func_122178(Matrix *out, float angle);
extern void func_123C30(Vec3 *out, Matrix *m, Vec3 *v);
extern void func_07CCA0(Obj *o, int notify);
extern int func_081278(Obj *argument, void (*callback)(Obj *), unsigned int key);
void func_18E488(Obj *o);
}

inline float *Position(Player *player)
{
    return player->position;
}

inline void Scale(Vec3 *out, const Vec3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

inline void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

inline void SetVec4(Vec4 *out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

inline void MakeScale(Matrix *m, float x, float y, float z)
{
    func_124488(&m->right, &m->up, &m->forward, x, y, z);
    m->forward.w = 0.0f;
    m->up.w = 0.0f;
    m->right.w = 0.0f;
    SetVec4(&m->position, 0.0f, 0.0f, 0.0f, 1.0f);
}

template <class T> inline const T &Clamp(const T &value, const T &low, const T &high)
{
    if (value < low)
        return low;
    if (high < value)
        return high;
    return value;
}

inline float ShadowSize(float height)
{
    return (1.0f - Clamp((height - 32.0f) / 10.0f, 0.0f, 1.0f)) * 7.0f;
}

void func_18E488(Obj *o)
{
    Links *links = o->links;
    Aux *aux = o->aux;

    switch (o->state) {
    case 0:
        if (links->volume && func_084D08(links->volume, Position(&D_0023E540))) {
            if (links->parent) {
                if (func_19B428(links->parent, o, &D_0022C6D8, &aux->scale))
                    func_18E990(o, 1);
            } else {
                o->flags |= 0x200000;
                func_18E990(o, 1);
            }
        }
        break;
    case 1:
        if (o->flags & 0x200000)
            func_18E990(o, 2);
        break;
    case 2: {
        Matrix m;
        bool done = false;

        aux->grow += (2.0f / 25.0f);
        if (aux->grow >= 3.0f) {
            aux->grow = 3.0f;
            done = true;
        }
        Scale(&aux->scale, &D_0022C6E8, aux->grow);
        MakeScale(&m, aux->grow, aux->grow, aux->grow);
        func_123238(&o->matrix, &m, &aux->base);
        if (done)
            func_18E990(o, 3);
        aux->shadow = ShadowSize(o->matrix.position.y);
        break;
    }
    case 3: {
        Matrix m;

        aux->phase += aux->speed;
        if (aux->phase > 3.1415927410125732f)
            aux->phase -= 6.2831854820251465f;
        func_122178(&m, sinf(aux->phase) * aux->amplitude);
        func_123238(&o->matrix, &m, &aux->base);
        o->timer -= 1.0f;
        if (o->timer <= 0.0f)
            func_18E990(o, 4);
        aux->shadow = ShadowSize(o->matrix.position.y);
        break;
    }
    case 4: {
        Vec3 before;
        Vec3 after;

        aux->fall -= (0.01111111231148243f * STEP * STEP);
        if (aux->fall < -(0.6666666865348816f * STEP))
            aux->fall = -(0.6666666865348816f * STEP);
        o->matrix.position.y += aux->fall;
        if (o->matrix.position.y <= 0.0f) {
            func_07CCA0(o, 1);
            return;
        }
        func_123C30(&before, &o->matrix, &D_0022C6D8);
        func_123238(&o->matrix, &aux->turn, &o->matrix);
        func_123C30(&after, &o->matrix, &D_0022C6D8);
        Sub(&after, &before, &after);
        Add((Vec3 *)&o->matrix.position, (Vec3 *)&o->matrix.position, &after);
        if (func_18EC70(o)) {
            func_18E990(o, 5);
            aux->shadow = 0.0f;
        } else {
            aux->shadow = ShadowSize(o->matrix.position.y);
        }
        break;
    }
    case 5:
        o->timer -= 1.0f;
        if (o->timer < 0.0f) {
            func_07CCA0(o, 1);
            return;
        }
        func_18EC70(o);
        break;
    }
    if (aux->shadow > 0.0f)
        func_081278(o, func_18EF68, 1);
}
