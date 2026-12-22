/* RAC5 role
 * Symbol: func_16B1C8
 * Name: CrossbowShot::update
 * Kind: recovered
 * Subsystem: Weapons / Crossbow
 * Confidence: high
 * Behavior: Runs the states of a crossbow shot. While stuck to an object it
 *   follows that object until a timer or an enemy nearby triggers it. When
 *   triggered it can send out three child shots in a fan, and from the third
 *   upgrade level it strikes three random points around itself with beams.
 *   Each beam that reaches its point deals damage there and starts one of four
 *   effects. Finished beams are released, the two trails fade out with sparks,
 *   and the object is removed when everything is done.
 * Evidence: The class name comes from the callback table. func_021B80 and
 *   func_0201F0 trace a line and the ground, func_16A320 creates a shot from
 *   owner, position, direction and configuration, func_06FAB8, func_06FB68 and
 *   func_06FFE0 start, update and release a beam, func_114E68 releases a
 *   trail, func_09E458 draws a sprite and func_07FAE8 removes an object.
 *   func_024918 is read as an upgrade test from its arguments (slot 9, upgrade
 *   0x16, level).
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x16B1C8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x16B1C8 */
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
    Vec3 right;
    float w0;
    Vec3 up;
    float w1;
    Vec3 front;
    float w2;
    Vec3 pos;
    float w3;
} Matrix;

typedef struct Object Object;

typedef struct {
    char pad_00[0xF8];
    int level;
} Player;

typedef struct {
    unsigned int colour;
} BoltConfig;

typedef struct {
    float size;
    float speed;
    float height;
    char pad_0C[0x38];
} BeamConfig;

typedef struct {
    char pad_00[0x30];
    signed char state;
    char pad_31[0xB];
} Beam;

typedef struct {
    char pad_00[0x5C];
} Trail;

typedef struct {
    char pad_00[0x24];
    int state;
    char pad_28[0xC];
} Glow;

typedef struct {
    Player *owner;
    Object *target;
    unsigned int level;
    BoltConfig *config;
    char pad_10[0xC];
    char rotation_1C[0x30];
    float local_4C[12];
    Beam beams[3];
    char pad_130[0xC];
    Trail trails[2];
    Vec3 points[3];
    int targets[4];
    Glow glow;
    unsigned char homing;
    unsigned char trail_on;
    unsigned char is_child;
    unsigned char sparks_on;
    unsigned char beam_on[3];
    unsigned char beam_hit[3];
    unsigned char beams_done;
    unsigned char target_count;
} Shot;

struct Object {
    Matrix matrix;
    char pad_40[5];
    unsigned char state;
    char pad_46[0x12];
    Shot *shot;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float timer;
};

typedef struct {
    Vec3 pos;
    float w;
    int kind;
    Object *object;
    char pad_18[8];
} Contact;

extern unsigned int D_0020F934;
extern int D_00220C8C;
extern int D_00220C90;
extern BeamConfig D_00220C98[3];
extern Vec3 D_00231808;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern void *memcpy(void *dst, const void *src, unsigned int size);
extern int func_16C1D0(Object *object, float radius);
extern void func_1347E8(Matrix *dst, float *a, Matrix *b);
extern void func_12FA10(void *dst, void *src);
extern void func_16BF68(Glow *glow);
extern void func_16B9B8(Object *object);
extern int func_024918(int a, int b, int c);
extern void func_1358D0(Vec3 *out, Vec3 *v, const Vec3 *n, float sine, float cosine);
extern int func_021B80(float *distance, Contact *contact, Vec3 *pos, Vec4 *dir, float range, int mask, int a, Object *skip);
extern Object *func_16A320(Player *owner, Vec3 *pos, Vec4 *dir, BoltConfig *config, int a, int level, int homing, int is_child, int b, float range);
extern int func_0201F0(float *distance, Contact *contact, Vec3 *pos, float range, int mask, int a);
extern void func_06FAB8(Beam *beam, BeamConfig *config, Vec3 *from, Vec3 *to, Vec3 *up);
extern void func_06FB68(Beam *beam);
extern void func_06FFE0(Beam *beam);
extern void func_16BCD0(Object *object, Vec3 *pos);
extern void func_0F6E68(int kind, Vec3 *pos);
extern unsigned int func_114E90(Trail *trail);
extern void func_114E88(Trail *trail, unsigned int colour);
extern void func_114E68(Trail *trail);
extern void func_09E458(Vec3 *pos, float width, float height, unsigned int texture, int colour, int b);
extern void func_07FAE8(Object *object, int notify);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float RandomUnit(void)
{
    return (float)rand() * 4.656612873077393e-10f;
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

static inline void Advance(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static inline const Vec3 *GetUp(void)
{
    return &D_00231808;
}

static inline int GetTexture(const int *texture)
{
    return *texture;
}

static inline void Turn(Vec3 *d, Vec3 *v, Vec3 *axis, float angle)
{
    float s;
    float c;

    SinCos(angle, &s, &c);
    func_1358D0(d, v, axis, s, c);
}

static inline void RandomCircle(Vec3 *v)
{
    float angle = RandomUnit() * 2.0f * 3.1415927f;

    v->x = cosf(angle);
    v->z = sinf(angle);
}

static inline float Random(float low, float high)
{
    return low + (high - low) * RandomUnit();
}

static inline void Scatter(Vec3 *d, const Vec3 *pos, const Vec3 *dir, float low, float high)
{
    Advance(d, pos, dir, Random(low, high));
}

static inline int RandomInt(int count)
{
    return count != 0 ? rand() % count : 0;
}

static inline int BeamIs(Beam *beam, int state)
{
    return beam->state == state;
}

static inline void SetDepth(unsigned int depth)
{
    D_0020F934 = depth;
}

static inline unsigned char GetAlpha(Trail *trail)
{
    return func_114E90(trail) >> 24;
}

static inline unsigned char HasSparks(Shot *shot)
{
    return shot->sparks_on;
}

void func_16B1C8(Object *object)
{
    Shot *shot = object->shot;
    Vec4 dir;
    Contact contact;
    float distance;
    unsigned int i;

    switch (object->state) {
    case 1:
        object->timer -= 1.0f;
        if (object->timer <= 0.0f || func_16C1D0(object, 2.0f)) {
            object->state = 0;
            break;
        }
        if (shot->target != 0) {
            if ((shot->target->flags & 0xF) != 1) {
                object->state = 0;
            } else {
                func_1347E8(&object->matrix, shot->local_4C, &shot->target->matrix);
                func_12FA10(shot->rotation_1C, shot->target);
            }
        }
        func_16BF68(&shot->glow);
        break;
    case 0:
        func_16B9B8(object);
        if (func_024918(9, 0x16, shot->owner->level) && shot->is_child == 0 && shot->target != 0) {
            unsigned int i;

            for (i = 0; i < 3; i++) {
                Object *child;
                float start = -0.5235988f;
                float range;

                Turn((Vec3 *)&dir, &object->matrix.front, &object->matrix.up, start + i * 0.5235988f);
                dir.w = 0.0f;
                range = 25.0f;
                func_021B80(&range, &contact, &object->matrix.pos, &dir, 25.0f, 0x68, 0, shot->target);
                child = func_16A320(shot->owner, &object->matrix.pos, &dir, shot->config, 0, shot->level, shot->homing != 0, 1, 1, range);
                if (child != 0) {
                    Shot *other = child->shot;

                    memcpy(other->targets, shot->targets, shot->target_count * 4);
                    other->target_count = shot->target_count;
                }
            }
        }
        if (shot->level >= 3) {
            for (i = 0; i < 3; i++) {
                RandomCircle((Vec3 *)&dir);
                dir.y = 0.0f;
                Scatter(&shot->points[i], &object->matrix.pos, (Vec3 *)&dir, 1.5f, 2.5f);
                shot->points[i].y += D_00220C98[i].height;
                distance = 10.0f;
                contact.object = 0;
                if (func_0201F0(&distance, &contact, &shot->points[i], 10.0f, 0x868, 0) && contact.object != 0)
                    Advance(&shot->points[i], &shot->points[i], GetUp(), -(distance - 0.3f));
                func_06FAB8(&shot->beams[i], &D_00220C98[i], &object->matrix.pos, &shot->points[i], (Vec3 *)((char *)shot->owner + 0x10));
                shot->beam_hit[i] = 0;
                shot->beam_on[i] = 1;
            }
            object->state = 2;
        } else {
            object->state = 3;
        }
        object->flags |= 0x20;
        break;
    case 2:
        if (shot->beams_done == 3)
            object->state = 3;
        break;
    }
    for (i = 0; i < 3; i++) {
        if (shot->beam_on[i]) {
            func_06FB68(&shot->beams[i]);
            if (shot->beams[i].state == 1 && shot->beam_hit[i] == 0) {
                shot->beam_hit[i] = 1;
                func_16BCD0(object, &shot->points[i]);
                switch (RandomInt(4)) {
                case 0:
                    func_0F6E68(8, &shot->points[i]);
                    break;
                case 1:
                    func_0F6E68(9, &shot->points[i]);
                    break;
                case 2:
                    func_0F6E68(10, &shot->points[i]);
                    break;
                case 3:
                    func_0F6E68(11, &shot->points[i]);
                    break;
                }
            } else if (BeamIs(&shot->beams[i], 3)) {
                func_06FFE0(&shot->beams[i]);
                shot->beam_on[i] = 0;
                shot->beams_done++;
            }
        }
    }
    if (shot->trail_on) {
        for (i = 0; i < 2; i++) {
            Trail *trail = &shot->trails[i];
            int alpha = GetAlpha(trail) - 30;

            if (alpha <= 0) {
                func_114E68(trail);
                shot->trail_on = 0;
            } else {
                unsigned int colour = (shot->config->colour & 0xFFFFFF) | (alpha << 24);

                func_114E88(trail, colour);
                if (HasSparks(shot)) {
                    Advance((Vec3 *)&dir, &object->matrix.pos, &object->matrix.front, -0.1f);
                    SetDepth(0xFFFFFFFF);
                    func_09E458((Vec3 *)&dir, 0.75f, 0.75f, GetTexture(&D_00220C8C), colour, 0);
                    func_09E458((Vec3 *)&dir, 0.375f, 0.375f, D_00220C90, colour, 0);
                }
            }
        }
    } else if (object->state == 3) {
        func_07FAE8(object, 1);
    }
}
