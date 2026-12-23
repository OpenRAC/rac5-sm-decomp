/* RAC5 role
 * Symbol: func_172890
 * Name: EmitFlameBeams
 * Kind: inferred
 * Subsystem: Weapons / Particle effects
 * Confidence: medium
 * Behavior: Counts down a timer and, each time it expires, emits several
 *   short beams from the muzzle point of a weapon. Each beam gets a random
 *   offset, velocity, width and fade time from ranges held in globals, and one
 *   beam in three uses a white, textured variant. Every tenth beam also starts
 *   an effect along a randomized backward direction, and one beam in eight, or
 *   in six with the upgrade, emits a particle cone from the muzzle.
 * Evidence: func_174FA8 starts a beam from an offset, a velocity, a width,
 *   two colours and a texture, func_0FD168 emits particles from a cone record
 *   with position, axis and settings, func_126100 transforms the muzzle offset
 *   D_002078E0 by the weapon matrix, and func_024EA0 is called with gadget
 *   slot 10 and the player level value. The accepted caller uses it for the
 *   flame of a weapon while ammunition is spent. The name of the weapon is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x172890; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x172890 */
extern float sqrtf(float x);
extern int rand(void);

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

typedef struct {
    char pad_000[0x278];
    float speed;
} Owner;

typedef struct {
    Matrix matrix;
    char pad_40[0x18];
    Owner *owner;
} Weapon;

typedef struct {
    char pad_00[0xF8];
    int level;
} Player;

typedef struct {
    char pad_00[0xC];
    unsigned int start;
    unsigned int end;
} Colours;

typedef struct {
    Vec3 pos;
    float radius;
    float spread;
    Vec3 dir;
    float speed;
    void *config;
} Cone;

extern Player *D_001F45E4;
extern int D_002078B0;
extern unsigned int D_002078B4;
extern float D_002078B8;
extern float D_002078BC;
extern float D_002078C0;
extern float D_002078C4;
extern float D_002078C8;
extern float D_002078CC;
extern float D_002078D0;
extern float D_002078D4;
extern float D_002078D8;
extern float D_002078DC;
extern Vec4 D_002078E0;
extern float D_002078F0;
extern float D_002078F4;
extern int D_002078F8;
extern int D_002078FC;
extern float D_00207934;
extern unsigned int D_00207938;
extern char D_00207948[];
extern char D_00207978[];
extern Colours D_002212D8;
extern unsigned int D_002212FC;
extern char D_00221308[];

extern int func_024EA0(int slot, int level);
extern void func_126100(Vec4 *dst, Matrix *matrix, Vec4 *vec);
extern void func_104598(void *a, void *b, void *c);
extern void func_0FD168(int emitter, Cone *cone, int count, float age, float age_step);
extern void func_174FA8(unsigned char kind, Weapon *source, Vec4 *offset, Vec3 *velocity, float speed, float frames, float width, unsigned int colour0, unsigned int colour1, unsigned char fade0, unsigned char fade1, float fade_time, int slot, int texture, float taper);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline int RandomInt(int count)
{
    return count != 0 ? rand() % count : 0;
}

static inline void Copy4(Vec4 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Negate(Vec3 *d, const Vec3 *a)
{
    d->x = -a->x;
    d->y = -a->y;
    d->z = -a->z;
}

static inline float RandomTo(float range)
{
    float unit = (float)rand() * 4.656612873077393e-10f;

    return range * unit;
}

static inline float Random(float low, float high)
{
    return low + RandomTo(high - low);
}

static inline float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void Scale(Vec3 *d, const Vec3 *a, float k)
{
    d->x = a->x * k;
    d->y = a->y * k;
    d->z = a->z * k;
}

static inline void Multiply(Vec3 *d, const Vec3 *a, float k)
{
    d->x = k * a->x;
    d->y = k * a->y;
    d->z = k * a->z;
}

static inline void Normalize(Vec3 *v)
{
    float square = LengthSquared(v);
    float k;

    if (square < 2.384185791015625e-07f)
        return;
    k = 1.0f / Sqrt(square);
    Scale(v, v, k);
}

static inline void Advance(unsigned int *counter, unsigned int limit)
{
    *counter = (*counter + 1) % limit;
}

void func_172890(Weapon *weapon)
{
    Owner *owner = weapon->owner;
    Vec3 velocity;
    Vec4 offset;
    Vec4 vector;
    Vec4 muzzle;
    Cone cone;
    unsigned int i;

    D_002078F4 -= 1.0f;
    if (D_002078F4 <= 0.0f) {
        D_002078F4 = D_002078F0;
        for (i = 0; i < D_002078B4; i++) {
            unsigned int colour;
            int frames;
            float taper;
            float width;
            int texture;
            int chance;
            int slot = 1;

            Copy4(&offset, &D_002078E0);
            texture = 0;
            colour = D_002212D8.start;
            if (func_024EA0(10, D_001F45E4->level))
                colour = D_002212FC;
            taper = D_002078D0;
            frames = D_002078F8;
            if (RandomInt(3) == 0) {
                taper = D_002078D4;
                texture = 1;
                frames = D_002078FC;
                colour = 0xFFFFFFFF;
                offset.x += Random(-0.1f, 0.1f);
                offset.y += Random(-0.1f, 0.1f);
                offset.z += Random(-0.1f, 0.1f);
                velocity.x = Random(-D_002078BC, D_002078BC);
                velocity.y = Random(-D_002078BC, D_002078BC);
                velocity.z = Random(-D_002078BC, D_002078BC);
            } else {
                offset.x += Random(-0.2f, 0.2f);
                offset.y += Random(-0.2f, 0.2f);
                offset.z += Random(-0.2f, 0.2f);
                velocity.x = Random(-D_002078B8, D_002078B8);
                velocity.y = Random(-D_002078B8, D_002078B8);
                velocity.z = Random(-D_002078B8, D_002078B8);
            }
            width = D_002078C8;
            if (func_024EA0(10, D_001F45E4->level))
                width = D_002078CC;
            func_174FA8(2, weapon, &offset, &velocity, owner->speed * 1.2f, frames, Random(D_002078C4, width), colour, D_002212D8.end & 0xFFFFFF, 1, 0, Random(D_002078D8, D_002078DC) * 0.016667f * 30.0f, slot, texture, taper);
            if (D_00207938 == 0) {
                Multiply((Vec3 *)&vector, &weapon->matrix.up, -D_00207934);
                vector.x += Random(-D_002078C0, D_002078C0);
                vector.y += Random(-10.0f, -1.0f);
                vector.z += Random(-D_002078C0, D_002078C0);
                Normalize((Vec3 *)&vector);
                func_126100(&muzzle, &weapon->matrix, &D_002078E0);
                func_104598(&muzzle, &vector, D_00221308);
            }
            Advance(&D_00207938, 10);
            chance = func_024EA0(10, D_001F45E4->level) ? 6 : 8;
            if (RandomInt(chance) == 0) {
                func_126100(&vector, &weapon->matrix, &D_002078E0);
                Copy(&cone.pos, (Vec3 *)&vector);
                Negate(&cone.dir, &weapon->matrix.up);
                cone.radius = 0.05f;
                cone.spread = 0.2f;
                cone.speed = 0.8f;
                if (func_024EA0(10, D_001F45E4->level))
                    cone.config = D_00207978;
                else
                    cone.config = D_00207948;
                func_0FD168(D_002078B0, &cone, 1, 0.0f, 0.0f);
            }
        }
    }
}
