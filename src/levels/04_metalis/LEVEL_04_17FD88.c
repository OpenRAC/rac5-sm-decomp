/* RAC5 role
 * Symbol: func_17FD88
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
 * Evidence: func_1824A0 starts a beam from an offset, a velocity, a width,
 *   two colours and a texture, func_1046A0 emits particles from a cone record
 *   with position, axis and settings, func_1322E0 transforms the muzzle offset
 *   D_00221100 by the weapon matrix, and func_024B20 is called with gadget
 *   slot 10 and the player level value. The accepted caller uses it for the
 *   flame of a weapon while ammunition is spent. The name of the weapon is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x17FD88; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x17FD88 */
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

extern Player *D_0020DAA4;
extern int D_002210D0;
extern unsigned int D_002210D4;
extern float D_002210D8;
extern float D_002210DC;
extern float D_002210E0;
extern float D_002210E4;
extern float D_002210E8;
extern float D_002210EC;
extern float D_002210F0;
extern float D_002210F4;
extern float D_002210F8;
extern float D_002210FC;
extern Vec4 D_00221100;
extern float D_00221110;
extern float D_00221114;
extern int D_00221118;
extern int D_0022111C;
extern float D_00221154;
extern unsigned int D_00221158;
extern char D_00221168[];
extern char D_00221198[];
extern Colours D_0023AF78;
extern unsigned int D_0023AF9C;
extern char D_0023AFA8[];

extern int func_024B20(int slot, int level);
extern void func_1322E0(Vec4 *dst, Matrix *matrix, Vec4 *vec);
extern void func_10F038(void *a, void *b, void *c);
extern void func_1046A0(int emitter, Cone *cone, int count, float age, float age_step);
extern void func_1824A0(unsigned char kind, Weapon *source, Vec4 *offset, Vec3 *velocity, float speed, float frames, float width, unsigned int colour0, unsigned int colour1, unsigned char fade0, unsigned char fade1, float fade_time, int slot, int texture, float taper);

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

void func_17FD88(Weapon *weapon)
{
    Owner *owner = weapon->owner;
    Vec3 velocity;
    Vec4 offset;
    Vec4 vector;
    Vec4 muzzle;
    Cone cone;
    unsigned int i;

    D_00221114 -= 1.0f;
    if (D_00221114 <= 0.0f) {
        D_00221114 = D_00221110;
        for (i = 0; i < D_002210D4; i++) {
            unsigned int colour;
            int frames;
            float taper;
            float width;
            int texture;
            int chance;
            int slot = 1;

            Copy4(&offset, &D_00221100);
            texture = 0;
            colour = D_0023AF78.start;
            if (func_024B20(10, D_0020DAA4->level))
                colour = D_0023AF9C;
            taper = D_002210F0;
            frames = D_00221118;
            if (RandomInt(3) == 0) {
                taper = D_002210F4;
                texture = 1;
                frames = D_0022111C;
                colour = 0xFFFFFFFF;
                offset.x += Random(-0.1f, 0.1f);
                offset.y += Random(-0.1f, 0.1f);
                offset.z += Random(-0.1f, 0.1f);
                velocity.x = Random(-D_002210DC, D_002210DC);
                velocity.y = Random(-D_002210DC, D_002210DC);
                velocity.z = Random(-D_002210DC, D_002210DC);
            } else {
                offset.x += Random(-0.2f, 0.2f);
                offset.y += Random(-0.2f, 0.2f);
                offset.z += Random(-0.2f, 0.2f);
                velocity.x = Random(-D_002210D8, D_002210D8);
                velocity.y = Random(-D_002210D8, D_002210D8);
                velocity.z = Random(-D_002210D8, D_002210D8);
            }
            width = D_002210E8;
            if (func_024B20(10, D_0020DAA4->level))
                width = D_002210EC;
            func_1824A0(2, weapon, &offset, &velocity, owner->speed * 1.2f, frames, Random(D_002210E4, width), colour, D_0023AF78.end & 0xFFFFFF, 1, 0, Random(D_002210F8, D_002210FC) * 0.016667f * 30.0f, slot, texture, taper);
            if (D_00221158 == 0) {
                Multiply((Vec3 *)&vector, &weapon->matrix.up, -D_00221154);
                vector.x += Random(-D_002210E0, D_002210E0);
                vector.y += Random(-10.0f, -1.0f);
                vector.z += Random(-D_002210E0, D_002210E0);
                Normalize((Vec3 *)&vector);
                func_1322E0(&muzzle, &weapon->matrix, &D_00221100);
                func_10F038(&muzzle, &vector, D_0023AFA8);
            }
            Advance(&D_00221158, 10);
            chance = func_024B20(10, D_0020DAA4->level) ? 6 : 8;
            if (RandomInt(chance) == 0) {
                func_1322E0(&vector, &weapon->matrix, &D_00221100);
                Copy(&cone.pos, (Vec3 *)&vector);
                Negate(&cone.dir, &weapon->matrix.up);
                cone.radius = 0.05f;
                cone.spread = 0.2f;
                cone.speed = 0.8f;
                if (func_024B20(10, D_0020DAA4->level))
                    cone.config = D_00221198;
                else
                    cone.config = D_00221168;
                func_1046A0(D_002210D0, &cone, 1, 0.0f, 0.0f);
            }
        }
    }
}
