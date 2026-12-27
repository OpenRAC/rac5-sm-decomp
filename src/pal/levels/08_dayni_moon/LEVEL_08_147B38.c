/* RAC5 role
 * Symbol: func_147B38
 * Name: Acidbomb::update
 * Kind: descriptive
 * Subsystem: Weapon / Acid Bomb
 * Confidence: high
 * Behavior: Moves an acid bomb or its puddle by one frame. While flying it
 *   adds the velocity and gravity, keeps the start point of the first frame,
 *   and bursts when its life runs out, when the ground or an actor lies just
 *   below, or when the path since the last frame hits something that is not
 *   the shooter; the burst takes the height of what was hit and a radius from
 *   the weapon level. While its trail timer runs it draws two short beams
 *   below itself, one in a random color, and it spins about its axis. A burst
 *   bomb keeps a loop sound and splashes until its life ends, then it is
 *   removed.
 * Evidence: The function is the update callback registered for the class
 *   Acidbomb. func_021658 traces a line and fills a contact with the actor at
 *   0x10 and a kind at 0x14, func_01CBA8 looks for an actor near a point,
 *   func_148308 sets the burst state, life and trail timer, func_1483A0 makes
 *   the splashes and func_0845F8 removes the object. Level 3 selects the
 *   second entry of the radius and color tables D_00264D08 and D_00264D40. The
 *   meaning of the kind value 1 at 0x50 is inferred.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x148E00
 */

/* LEVEL_08.REL:0x148E00 */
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

typedef struct Voice Voice;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float distance;
    float falloff;
} Sound;

typedef struct Actor {
    Matrix frame;
} Actor;

typedef struct {
    char pad00[0x59C];
    Actor *body;
} Client;

typedef struct {
    Client *client;
    float spin;
    float gravity;
    float life;
    Vec4 velocity;
    Vec4 axis;
    Vec4 start;
    int word_40;
    float trail;
    int level;
    int word_4C;
    int kind;
    Voice *voice;
} Data;

typedef struct {
    Matrix frame;
    char pad40[5];
    unsigned char state;
    char pad46[0x58 - 0x46];
    Data *data;
} Object;

typedef struct {
    char pad00[0x10];
    Actor *actor;
    int kind;
    char pad18[8];
} Contact;

typedef struct {
    char pad00[0x2C];
    float brightness;
} Beam;

extern Sound *D_0024FF94;
extern const Vec3 D_00261AF8;
extern const Vec3 D_00261B08;
extern float D_00264D08[2];
extern float D_00264D10[];
extern unsigned int D_00264D40[2];

extern int rand(void);
extern float sqrtf(float x);
extern Actor *func_01CBA8(float radius, const Vec3 *point, int a1, int a2, int mask, int index);
extern int func_021658(float *distance, Contact *contact, const Vec3 *from, const Vec3 *direction, float length, int mask, int a5, int a6);
extern void func_0845F8(Object *object, int notify);
extern void func_088940(Object *object, Sound *sound, Voice **voice, int a3, int a4, int a5, int a6, int a7, float volume, float pitch, float distance, float falloff);
extern void func_088AA8(Voice *voice);
extern Beam *func_0EE3D0(unsigned char group, const Vec3 *from, const Vec3 *to, const Vec3 *drift, unsigned int start_color, unsigned int end_color,
                         float width, float life, unsigned char fade_start, unsigned char fade_end, int count, int kind, unsigned char flag, unsigned char first);
extern int func_121DA0(const Vec3 *point, float *depth);
extern void func_135058(Matrix *out, const Vec4 *axis, float angle);
extern void func_1363B8(Matrix *out, const Matrix *a, const Matrix *b);
extern void func_147A70(Object *object);
extern void func_148308(Object *object, float height, float radius);
extern void func_1483A0(Object *object, int count, float radius);

static __inline__ const float *Max(const float *a, const float *b)
{
    return *a > *b ? a : b;
}

static __inline__ void CountDown(float *timer, float dt)
{
    *timer -= dt;
}

static __inline__ float NotNegative(const float *value)
{
    float zero = 0.0f;

    return *Max(value, &zero);
}

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *b < *a ? b : a;
}

static __inline__ void PlaySound(Object *object, Sound *sound, Voice **voice)
{
    func_088940(object, sound, voice, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->distance, sound->falloff);
}

static __inline__ void StopSound(Voice **voice)
{
    if (*voice != 0) {
        func_088AA8(*voice);
        *voice = 0;
    }
}

static __inline__ void Copy4(Vec4 *out, const Vec4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
    out->w = a->w;
}

static __inline__ void AddTo(Vec4 *out, const Vec4 *a)
{
    out->x += a->x;
    out->y += a->y;
    out->z += a->z;
}

static __inline__ void Sub(Vec3 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Negate(Vec3 *out, const Vec3 *a)
{
    out->x = -a->x;
    out->y = -a->y;
    out->z = -a->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec4 *a, const Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void AddScaledTo(Vec3 *out, const Vec3 *a, float scale)
{
    out->x += a->x * scale;
    out->y += a->y * scale;
    out->z += a->z * scale;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *a, float scale)
{
    out->x = scale * a->x;
    out->y = scale * a->y;
    out->z = scale * a->z;
}

static __inline__ void Add(Vec4 *out, const Vec4 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = Dot(v, v);

    if (!(square < 2.3841858e-07f)) {
        float scale = 1.0f / sqrtf(square);

        v->x = v->x * scale;
        v->y = v->y * scale;
        v->z = v->z * scale;
    }
}

void func_147B38(Object *object, float dt)
{
    Data *data = object->data;
    Client *client = data->client;
    int upgraded;
    Vec4 previous;
    Vec3 move;
    Contact contact;
    Vec4 point;
    Vec3 probe;
    Matrix turn;
    float length;

    CountDown(&data->trail, dt);
    CountDown(&data->life, dt);
    upgraded = data->level == 3;
    data->life = NotNegative(&data->life);
    if (object->state == 1) {
        if (data->kind == 1) {
            if (D_0024FF94 != 0 && data->voice == 0)
                PlaySound(object, D_0024FF94, &data->voice);
            func_1483A0(object, data->level + 9, D_00264D08[upgraded]);
        }
        if (data->life <= 0.0f) {
            StopSound(&data->voice);
            func_0845F8(object, 1);
        }
        return;
    }
    Copy4(&previous, &object->frame.position);
    AddTo(&object->frame.position, &data->velocity);
    data->velocity.y -= data->gravity;
    if (object->state == 0)
        Copy4(&data->start, &object->frame.position);
    Sub(&move, &object->frame.position, &previous);
    length = sqrtf(move.x * move.x + move.y * move.y + move.z * move.z);
    Normalize(&move);
    if (data->life <= 0.0f) {
        float depth = 0.0f;

        if (func_121DA0((Vec3 *)&object->frame.position, &depth) < 0) {
            func_147A70(object);
            func_1483A0(object, data->level + 1, D_00264D10[data->level]);
            func_0845F8(object, 1);
        } else {
            func_148308(object, object->frame.position.y - depth, D_00264D10[data->level]);
        }
        return;
    }
    {
        float reach = 5.0f;

        Negate((Vec3 *)&point, &D_00261B08);
        contact.kind = 0;
        if (func_021658(&reach, &contact, (Vec3 *)&object->frame.position, (Vec3 *)&point, 10.0f, 0x28, 0, 0) && contact.kind != 0) {
            float limit = 5.0f;
            Actor *other;

            AddScaled(&probe, &object->frame.position, &D_00261B08, -*Min(&reach, &limit));
            AddScaledTo(&probe, &move, -1.0f);
            other = func_01CBA8(1.0f, &probe, 0x129, 0x101, 0x22, 1);
            if (other != 0 && other != client->body) {
                func_148308(object, other->frame.position.y, D_00264D10[data->level]);
                return;
            }
        }
    }
    {
        float distance;

        if (func_021658(&distance, &contact, (Vec3 *)&previous, &move, length, 0x28, 0, 0) && (contact.kind != 2 || contact.actor != client->body)) {
            float travel = length * distance;
            float part;

            if (travel > 0.11f)
                travel -= 0.1f;
            part = travel / length;
            Scale((Vec3 *)&point, &move, part);
            Add(&object->frame.position, &previous, (Vec3 *)&point);
            func_148308(object, object->frame.position.y, D_00264D10[data->level]);
            return;
        }
    }
    if (data->trail != 0.0f) {
        Beam *beam;
        unsigned int color;

        Copy4(&point, &object->frame.position);
        point.y -= 5.0f;
        beam = func_0EE3D0(1, (Vec3 *)&object->frame.position, (Vec3 *)&point, &D_00261AF8, (RandomInt(0xBF) + 0x40) << 24 | 0xFF, 0xFF, 0.1f, (1.5000298023223877f / STEP),
                           1, 1, 3, 12, 0, 0);
        if (beam != 0)
            beam->brightness = 1.0f;
        color = D_00264D40[upgraded];
        if (RandomInt(3) == 0)
            color = 0x308080FF;
        beam = func_0EE3D0(0, (Vec3 *)&object->frame.position, (Vec3 *)&point, &D_00261AF8, color, 0x8080FF, 0.05f, (1.5000298023223877f / STEP), 1, 1, 1, 12, 0, 0);
        if (beam != 0)
            beam->brightness = 0.5f;
        data->trail = 0.05000099539756775f;
    }
    func_135058(&turn, &data->axis, data->spin);
    func_1363B8(&object->frame, &turn, &object->frame);
    object->frame.forward.w = object->frame.right.w = object->frame.up.w = 0.0f;
    object->frame.position.w = 1.0f;
}
