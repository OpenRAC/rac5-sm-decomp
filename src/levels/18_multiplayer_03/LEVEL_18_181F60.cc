/* RAC5 role
 * Symbol: func_181F60
 * Name: StrikeGroundForArmor
 * Kind: inferred
 * Subsystem: Weapons / Melee ground strike
 * Confidence: medium
 * Behavior: Runs the ground strike of a melee object of a player. On the
 *   first call it may kick the cameras and play a sound, or shake the camera
 *   of the player; after that it acts once, guarded by D_001BF91C. It takes a
 *   point 2.2 units in front of the player and picks the result by the armor
 *   index at +0x5D0: a probe of the ground at eight points of a circle or of a
 *   table, an area hit, an effect with sparks and a mark on the surface below,
 *   or only a plain effect with or without a sound.
 * Evidence: The accepted HandleSwingContact (LEVEL_16:0x180320) switches on
 *   the same field. func_10D050 applies damage entry 0xF1 around the point,
 *   func_01DAC8 and func_01E238 probe the surface, func_0F0D18 tests the
 *   segment to the player and func_0D8A50 starts effects by number. The six
 *   functions that start objects in the single player levels are empty here.
 *   That the object is the melee weapon is inferred from the arguments.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x181F60; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x181F60 */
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
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 position;
} Matrix;

typedef struct {
    char pad00[0x3F];
    unsigned char kind;
} Class;

typedef struct {
    Matrix matrix;
    Class *type;
} Target;

typedef struct {
    Vec3 normal;
    int color;
    Target *object;
    int kind;
} Contact;

struct Range {
    float value;

    Range(float v) { value = v; }
};

typedef struct {
    Vec3 start;
    Vec3 end;
    Vec3 direction;
} Segment;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct {
    char pad00[0xF8];
    unsigned char fired;
    char padF9[5];
    unsigned char shake;
} State;

typedef struct {
    Matrix matrix;
    char pad40[0x18];
    State *state;
} Object;

typedef struct {
    Matrix matrix;
    char pad40[0xB4];
    int number;
    int gadget;
    char padFC[0x4A0];
    Target *target;
    char pad5A0[0x30];
    int armor;
} Hero;

extern "C" {
extern unsigned char D_001BF91C;
extern unsigned char D_001BF91D;
extern Sound *D_001BF920;
extern const Vec3 D_001D95B0[8];
extern Vec4 D_001CE2C8;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern float fmodf(float x, float y);
extern int func_021ED8(int category, int selector);
extern void func_011F40(Vec4 *origin, float inner, float outer, float force, float low, float high);
extern void func_072BC8(Object *object, Sound *sound, int handle, int loop, int c4, int b1, int prio, int b0,
                        float volume, float pitch, float near, float far);
extern void func_08E4D0(int index, float x0, float x1, float y0, float y1, float z0, float z1);
extern void func_10CFA8(Object *object);
extern void func_104F88(Vec3 *out, Vec4 *v, Vec4 *axis, float sine, float cosine);
extern int func_01DAC8(float depth, float *out, Contact *contact, Vec3 *point, int mask, int value);
extern int func_01E238(float distance, float *out, Contact *contact, Vec3 *origin, Vec3 *direction, int mask, int value, int reject);
extern int func_0F0D18(const Segment *segment, float *distance);
extern int func_124978(Hero *owner, Vec3 *position, Vec3 *front, Target *target, int link, float timer, float size);
extern Sound *func_0211D8(int index);
extern Sound *func_000600(int index);
extern int func_124980(Vec3 *point, Vec4 *front, int mode, int time);
extern void func_0D8A50(int index, Vec3 *point);
extern int func_124AC8(Hero *owner, Vec3 *position, Target *target);
extern int func_1249A0(Hero *owner, Vec3 *position, Target *target);
extern int func_124A80(Vec3 *position, Vec3 *normal, Target *target);
extern int func_124A68(Hero *owner, Matrix *matrix, Target *target, float duration);
extern unsigned int func_10D050(float radius, Vec3 *point, int damage, Target *target, Hero *owner, int y, int p6, int p7, int p8);
extern void func_06F6C8(Object *object, Vec3 *point, int id);
extern void func_18DCC8(Vec3 *point, int flag);
extern void func_18DD60(Vec3 *point, Vec3 *normal, int flag);
extern int func_124A70(void);
extern void func_102DB8(Vec3 *out, Hero *matrix, Vec3 *v);
}

/* These six functions are empty in this module; the calls still pass the arguments of the versions that do something. */

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float RandomUnit(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * RandomUnit();
}

static inline void PlaySound(Object *object, Sound *sound)
{
    if (sound != 0)
        func_072BC8(object, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

static inline void Advance(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static inline void Subtract(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Negate(Vec3 *d, const Vec3 *s)
{
    d->x = -s->x;
    d->y = -s->y;
    d->z = -s->z;
}

static inline void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *sine = s;
    *cosine = c;
}

static inline void Turn(Vec3 *d, Vec4 *v, Vec4 *axis, float angle)
{
    float s;
    float c;

    SinCos(angle, &s, &c);
    func_104F88(d, v, axis, s, c);
}

static inline float WrapAngle(float x)
{
    float a = fmodf(x, 6.2831855f);

    if (a < -3.1415927f)
        a += 6.2831855f;
    else if (a >= 3.1415927f)
        a -= 6.2831855f;
    return a;
}

static inline void Normalize(Vec3 *v)
{
    float len = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(len < 2.384185791015625e-07f)) {
        float inv = 1.0f / Sqrt(len);

        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static inline void GetDirection(Vec3 *out, const Vec3 *v, const Vec3 *fallback)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (square < 2.384185791015625e-07f) {
        Copy(out, fallback);
    } else {
        float length = Sqrt(square);
        float k = 1.0f / length;

        out->x = k * v->x;
        out->y = k * v->y;
        out->z = k * v->z;
    }
}

static inline void Cross(Vec4 *o, Vec4 *a, Vec4 *b)
{
    o->x = a->y * b->z - a->z * b->y;
    o->y = a->z * b->x - a->x * b->z;
    o->z = a->x * b->y - a->y * b->x;
}

static inline void CompleteBasis(Matrix *m, Vec4 *up)
{
    Cross(&m->right, up, &m->front);
    m->right.w = 0.0f;
    Normalize((Vec3 *)&m->right);
    Cross(&m->up, &m->front, &m->right);
    m->up.w = 0.0f;
}

static inline void SetLastColumn(Matrix *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->front.w = 0.0f;
    m->position.w = 1.0f;
}

static inline void Set(Vec4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

static inline void SetPosition(Matrix *m, Vec3 *position)
{
    Set(&m->position, position->x, position->y, position->z, 1.0f);
}

static inline void RandomCircle(Vec4 *v)
{
    float angle = RandomUnit() * 2.0f * 3.1415927f;

    v->x = cosf(angle);
    v->z = sinf(angle);
    v->y = 0.0f;
}

static inline void SetSegment(Segment *segment, const Vec3 *start, const Vec3 *end)
{
    Copy(&segment->start, start);
    segment->start.y += 0.5f;
    Copy(&segment->end, end);
    segment->end.y += 0.5f;
    Subtract(&segment->direction, &segment->end, &segment->start);
}

static inline Target *GetObject(Contact *contact)
{
    return contact->kind == 2 ? contact->object : 0;
}

static inline void ClearContact(Contact *contact)
{
    contact->kind = 0;
    contact->object = 0;
}

static inline unsigned char GetKind(const Contact *contact)
{
    return contact->object->type->kind;
}

extern "C" void func_181F60(Object *object, Hero *hero)
{
    State *state = object->state;

    if (func_021ED8(0x18, hero->gadget) && state->fired == 0) {
        state->shake = 8;
        func_011F40(&object->matrix.position, 49.0f, 400.0f, 0.0f, 35.0f, 35.0f);
        PlaySound(object, D_001BF920);
        state->fired = 1;
    } else if (D_001BF91D == 0) {
        func_08E4D0(hero->number - 1, 3.0f, 4.5f, 9.0f, 15.0f, 0.15f, 0.25f);
        D_001BF91D = 1;
    }
    if (D_001BF91C != 0)
        return;
    func_10CFA8(object);
    switch (hero->armor) {
    case 3: {
        Vec3 point;
        Contact contact;
        float depth;
        float start = 0.0f;
        unsigned int i;

        D_001BF91C = 1;
        Advance(&point, (Vec3 *)&hero->matrix.position, (Vec3 *)&hero->matrix.front, 2.2f);
        ClearContact(&contact);
        depth = 0.0f;
        for (i = 0; i < 8; i++) {
            Vec3 direction;
            Vec3 end;

            Turn(&direction, &hero->matrix.front, &hero->matrix.up, WrapAngle(-start + (float)i * 0.7853982f));
            Advance(&end, &point, &direction, 0.75f);
            end.y += 0.3f;
            if (func_01DAC8(0.6f, &depth, &contact, &end, 0x828, 0)) {
                Segment segment;
                float hit;

                direction.y += -1.2f;
                GetDirection(&direction, &direction, &direction);
                end.y -= depth + 0.1f;
                Negate(&direction, &direction);
                SetSegment(&segment, &end, &point);
                if (func_0F0D18(&segment, &hit) == -1)
                    func_124978(hero, &end, &direction, GetObject(&contact), 0, 0.0f, 0.0f);
            }
        }
        PlaySound(object, func_0211D8(7));
    }
    break;
    case 4: {
        Vec3 point;

        D_001BF91C = 1;
        Advance(&point, (Vec3 *)&hero->matrix.position, (Vec3 *)&hero->matrix.front, 2.2f);
        Advance(&point, &point, (Vec3 *)&hero->matrix.up, 0.2f);
        func_124980(&point, &hero->matrix.front, 0, 0);
    }
    break;
    case 11: {
        Vec3 point;
        Contact contact;
        float depth;

        D_001BF91C = 1;
        Advance(&point, (Vec3 *)&hero->matrix.position, (Vec3 *)&hero->matrix.front, 2.2f);
        Advance(&point, &point, (Vec3 *)&hero->matrix.up, 0.2f);
        ClearContact(&contact);
        depth = 0.0f;
        if (func_01DAC8(0.6f, &depth, &contact, &point, 0x828, 0)) {
            point.y -= depth;
            func_0D8A50(0x20, &point);
            func_124AC8(hero, &point, GetObject(&contact));
        }
    }
    break;
    case 1: {
        Vec3 point;

        D_001BF91C = 1;
        Advance(&point, (Vec3 *)&hero->matrix.position, (Vec3 *)&hero->matrix.front, 2.2f);
        Advance(&point, &point, (Vec3 *)&hero->matrix.up, 0.2f);
        func_0D8A50(7, &point);
        PlaySound(object, func_0211D8(3));
        func_10D050(0.5f, &point, 0xF1, hero->target, hero, 1, 0x129, 0x101, 0x36);
    }
    break;
    case 2: {
        Vec3 point;
        Contact contact;
        Vec3 direction;

        D_001BF91C = 1;
        Advance(&point, (Vec3 *)&hero->matrix.position, (Vec3 *)&hero->matrix.front, 2.2f);
        Advance(&point, &point, (Vec3 *)&hero->matrix.up, 0.2f);
        Range distance(50.0f);
        contact.kind = 0;
        Negate(&direction, (Vec3 *)&hero->matrix.up);
        if (func_01E238(10.0f, &distance.value, &contact, &point, &direction, 0x828, 0, 0) && contact.kind != 0
            && (contact.kind != 2 || GetKind(&contact) == 5 || GetKind(&contact) == 4 || GetKind(&contact) == 6)) {
            Vec3 spark;
            unsigned int i;

            for (i = 0; i < 10; i++) {
                func_06F6C8(object, &spark, 8);
                func_18DCC8(&spark, 1);
            }
            Advance(&spark, &point, &direction, distance.value - 0.02f);
            func_0D8A50(0x1D, &point);
            func_18DD60(&spark, &contact.normal, 1);
            PlaySound(object, func_000600(0));
        }
    }
    break;
    case 10: {
        Vec3 point;
        Contact contact;
        Vec3 direction;

        D_001BF91C = 1;
        Advance(&point, (Vec3 *)&hero->matrix.position, (Vec3 *)&hero->matrix.front, 2.2f);
        Advance(&point, &point, (Vec3 *)&hero->matrix.up, 0.2f);
        Range distance(50.0f);
        contact.kind = 0;
        Negate(&direction, (Vec3 *)&hero->matrix.up);
        if (func_01E238(10.0f, &distance.value, &contact, &point, &direction, 0x838, 0, 0) && contact.kind != 0
            && (contact.kind != 2 || GetKind(&contact) == 5 || GetKind(&contact) == 4 || GetKind(&contact) == 6)) {
            Vec3 spark;
            unsigned int i;

            for (i = 0; i < 10; i++) {
                func_06F6C8(object, &spark, 8);
                func_18DCC8(&spark, 1);
            }
            Advance(&spark, &point, &direction, distance.value - 0.02f);
            func_124A80(&spark, &contact.normal, GetObject(&contact));
            func_18DD60(&spark, &contact.normal, 1);
            PlaySound(object, func_000600(0));
        }
    }
    break;
    case 9: {
        Vec3 point;
        Contact contact;
        float depth;

        D_001BF91C = 1;
        Advance(&point, (Vec3 *)&hero->matrix.position, (Vec3 *)&hero->matrix.front, 2.2f);
        Advance(&point, &point, (Vec3 *)&hero->matrix.up, 0.2f);
        ClearContact(&contact);
        depth = 0.0f;
        if (func_01DAC8(0.6f, &depth, &contact, &point, 0x838, 0)) {
            Segment segment;
            float hit;

            point.y -= depth + 0.1f;
            SetSegment(&segment, &point, &point);
            if (func_0F0D18(&segment, &hit) == -1)
                func_1249A0(hero, &point, GetObject(&contact));
        }
    }
    break;
    case 12:
        if (func_124A70() == 0) {
            Contact contact;
            float depth;
            unsigned int i;

            ClearContact(&contact);
            depth = 0.0f;
            for (i = 0; i < 8; i++) {
                Vec3 point;

                Copy(&point, &D_001D95B0[i]);
                func_102DB8(&point, hero, &point);
                point.y += 0.3f;
                if (func_01DAC8(0.6f, &depth, &contact, &point, 0x828, 0)) {
                    Segment segment;
                    float hit;

                    point.y -= depth + 0.1f;
                    SetSegment(&segment, &point, (Vec3 *)&hero->matrix.position);
                    if (func_0F0D18(&segment, &hit) == -1) {
                        Matrix matrix;
                        float duration = RandomRange(0.4f, 0.5f);

                        RandomCircle(&matrix.front);
                        CompleteBasis(&matrix, &D_001CE2C8);
                        SetLastColumn(&matrix);
                        SetPosition(&matrix, &point);
                        func_124A68(hero, &matrix, GetObject(&contact), duration);
                    }
                }
            }
            PlaySound(object, func_0211D8(7));
            D_001BF91C = 1;
        }
        break;
    default:
        if (func_021ED8(0x18, hero->gadget) == 0) {
            Vec3 point;

            D_001BF91C = 1;
            Advance(&point, (Vec3 *)&hero->matrix.position, (Vec3 *)&hero->matrix.front, 2.2f);
            func_0D8A50(0x10, &point);
        } else {
            Vec3 point;

            D_001BF91C = 1;
            Advance(&point, (Vec3 *)&hero->matrix.position, (Vec3 *)&hero->matrix.front, 2.2f);
            func_0D8A50(0x11, &point);
            PlaySound(object, func_0211D8(1));
        }
        break;
    }
}
