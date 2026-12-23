/* RAC5 role
 * Symbol: func_14AAE8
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
 * Evidence: func_14D1F8 starts a beam from an offset, a velocity, a width,
 *   two colours and a texture, func_0E51A0 emits particles from a cone record
 *   with position, axis and settings, func_103D88 transforms the muzzle offset
 *   D_001B10D0 by the weapon matrix, and func_0221E8 is called with gadget
 *   slot 10 and the player level value. The accepted caller uses it for the
 *   flame of a weapon while ammunition is spent. The name of the weapon is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x14AAE8; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x14AAE8 */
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

extern Player *D_00195714;
extern int D_001B10A0;
extern unsigned int D_001B10A4;
extern float D_001B10A8;
extern float D_001B10AC;
extern float D_001B10B0;
extern float D_001B10B4;
extern float D_001B10B8;
extern float D_001B10BC;
extern float D_001B10C0;
extern float D_001B10C4;
extern float D_001B10C8;
extern float D_001B10CC;
extern Vec4 D_001B10D0;
extern float D_001B10E0;
extern float D_001B10E4;
extern int D_001B10E8;
extern int D_001B10EC;
extern float D_001B1124;
extern unsigned int D_001B1128;
extern char D_001B1138[];
extern char D_001B1168[];
extern Colours D_001C6958;
extern unsigned int D_001C697C;
extern char D_001C6988[];

extern int func_0221E8(int slot, int level);
extern void func_103D88(Vec4 *dst, Matrix *matrix, Vec4 *vec);
extern void func_0E9700(void *a, void *b, void *c);
extern void func_0E51A0(int emitter, Cone *cone, int count, float age, float age_step);
extern void func_14D1F8(unsigned char kind, Weapon *source, Vec4 *offset, Vec3 *velocity, float speed, float frames, float width, unsigned int colour0, unsigned int colour1, unsigned char fade0, unsigned char fade1, float fade_time, int slot, int texture, float taper);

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

void func_14AAE8(Weapon *weapon)
{
    Owner *owner = weapon->owner;
    Vec3 velocity;
    Vec4 offset;
    Vec4 vector;
    Vec4 muzzle;
    Cone cone;
    unsigned int i;

    D_001B10E4 -= 1.0f;
    if (D_001B10E4 <= 0.0f) {
        D_001B10E4 = D_001B10E0;
        for (i = 0; i < D_001B10A4; i++) {
            unsigned int colour;
            int frames;
            float taper;
            float width;
            int texture;
            int chance;
            int slot = 1;

            Copy4(&offset, &D_001B10D0);
            texture = 0;
            colour = D_001C6958.start;
            if (func_0221E8(10, D_00195714->level))
                colour = D_001C697C;
            taper = D_001B10C0;
            frames = D_001B10E8;
            if (RandomInt(3) == 0) {
                taper = D_001B10C4;
                texture = 1;
                frames = D_001B10EC;
                colour = 0xFFFFFFFF;
                offset.x += Random(-0.1f, 0.1f);
                offset.y += Random(-0.1f, 0.1f);
                offset.z += Random(-0.1f, 0.1f);
                velocity.x = Random(-D_001B10AC, D_001B10AC);
                velocity.y = Random(-D_001B10AC, D_001B10AC);
                velocity.z = Random(-D_001B10AC, D_001B10AC);
            } else {
                offset.x += Random(-0.2f, 0.2f);
                offset.y += Random(-0.2f, 0.2f);
                offset.z += Random(-0.2f, 0.2f);
                velocity.x = Random(-D_001B10A8, D_001B10A8);
                velocity.y = Random(-D_001B10A8, D_001B10A8);
                velocity.z = Random(-D_001B10A8, D_001B10A8);
            }
            width = D_001B10B8;
            if (func_0221E8(10, D_00195714->level))
                width = D_001B10BC;
            func_14D1F8(2, weapon, &offset, &velocity, owner->speed * 1.2f, frames, Random(D_001B10B4, width), colour, D_001C6958.end & 0xFFFFFF, 1, 0, Random(D_001B10C8, D_001B10CC) * 0.016667f * 30.0f, slot, texture, taper);
            if (D_001B1128 == 0) {
                Multiply((Vec3 *)&vector, &weapon->matrix.up, -D_001B1124);
                vector.x += Random(-D_001B10B0, D_001B10B0);
                vector.y += Random(-10.0f, -1.0f);
                vector.z += Random(-D_001B10B0, D_001B10B0);
                Normalize((Vec3 *)&vector);
                func_103D88(&muzzle, &weapon->matrix, &D_001B10D0);
                func_0E9700(&muzzle, &vector, D_001C6988);
            }
            Advance(&D_001B1128, 10);
            chance = func_0221E8(10, D_00195714->level) ? 6 : 8;
            if (RandomInt(chance) == 0) {
                func_103D88(&vector, &weapon->matrix, &D_001B10D0);
                Copy(&cone.pos, (Vec3 *)&vector);
                Negate(&cone.dir, &weapon->matrix.up);
                cone.radius = 0.05f;
                cone.spread = 0.2f;
                cone.speed = 0.8f;
                if (func_0221E8(10, D_00195714->level))
                    cone.config = D_001B1168;
                else
                    cone.config = D_001B1138;
                func_0E51A0(D_001B10A0, &cone, 1, 0.0f, 0.0f);
            }
        }
    }
}
