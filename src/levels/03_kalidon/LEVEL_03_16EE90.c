/* RAC5 role
 * Symbol: func_16EE90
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
 * Evidence: func_1715A8 starts a beam from an offset, a velocity, a width,
 *   two colours and a texture, func_0FBA00 emits particles from a cone record
 *   with position, axis and settings, func_1242E8 transforms the muzzle offset
 *   D_0021FF88 by the weapon matrix, and func_024D70 is called with gadget
 *   slot 10 and the player level value. The accepted caller uses it for the
 *   flame of a weapon while ammunition is spent. The name of the weapon is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x16EE90; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x16EE90 */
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

extern Player *D_0020CC64;
extern int D_0021FF58;
extern unsigned int D_0021FF5C;
extern float D_0021FF60;
extern float D_0021FF64;
extern float D_0021FF68;
extern float D_0021FF6C;
extern float D_0021FF70;
extern float D_0021FF74;
extern float D_0021FF78;
extern float D_0021FF7C;
extern float D_0021FF80;
extern float D_0021FF84;
extern Vec4 D_0021FF88;
extern float D_0021FF98;
extern float D_0021FF9C;
extern int D_0021FFA0;
extern int D_0021FFA4;
extern float D_0021FFDC;
extern unsigned int D_0021FFE0;
extern char D_0021FFF0[];
extern char D_00220020[];
extern Colours D_0023A3C0;
extern unsigned int D_0023A3E4;
extern char D_0023A3F0[];

extern int func_024D70(int slot, int level);
extern void func_1242E8(Vec4 *dst, Matrix *matrix, Vec4 *vec);
extern void func_102E30(void *a, void *b, void *c);
extern void func_0FBA00(int emitter, Cone *cone, int count, float age, float age_step);
extern void func_1715A8(unsigned char kind, Weapon *source, Vec4 *offset, Vec3 *velocity, float speed, float frames, float width, unsigned int colour0, unsigned int colour1, unsigned char fade0, unsigned char fade1, float fade_time, int slot, int texture, float taper);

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

void func_16EE90(Weapon *weapon)
{
    Owner *owner = weapon->owner;
    Vec3 velocity;
    Vec4 offset;
    Vec4 vector;
    Vec4 muzzle;
    Cone cone;
    unsigned int i;

    D_0021FF9C -= 1.0f;
    if (D_0021FF9C <= 0.0f) {
        D_0021FF9C = D_0021FF98;
        for (i = 0; i < D_0021FF5C; i++) {
            unsigned int colour;
            int frames;
            float taper;
            float width;
            int texture;
            int chance;
            int slot = 1;

            Copy4(&offset, &D_0021FF88);
            texture = 0;
            colour = D_0023A3C0.start;
            if (func_024D70(10, D_0020CC64->level))
                colour = D_0023A3E4;
            taper = D_0021FF78;
            frames = D_0021FFA0;
            if (RandomInt(3) == 0) {
                taper = D_0021FF7C;
                texture = 1;
                frames = D_0021FFA4;
                colour = 0xFFFFFFFF;
                offset.x += Random(-0.1f, 0.1f);
                offset.y += Random(-0.1f, 0.1f);
                offset.z += Random(-0.1f, 0.1f);
                velocity.x = Random(-D_0021FF64, D_0021FF64);
                velocity.y = Random(-D_0021FF64, D_0021FF64);
                velocity.z = Random(-D_0021FF64, D_0021FF64);
            } else {
                offset.x += Random(-0.2f, 0.2f);
                offset.y += Random(-0.2f, 0.2f);
                offset.z += Random(-0.2f, 0.2f);
                velocity.x = Random(-D_0021FF60, D_0021FF60);
                velocity.y = Random(-D_0021FF60, D_0021FF60);
                velocity.z = Random(-D_0021FF60, D_0021FF60);
            }
            width = D_0021FF70;
            if (func_024D70(10, D_0020CC64->level))
                width = D_0021FF74;
            func_1715A8(2, weapon, &offset, &velocity, owner->speed * 1.2f, frames, Random(D_0021FF6C, width), colour, D_0023A3C0.end & 0xFFFFFF, 1, 0, Random(D_0021FF80, D_0021FF84) * 0.016667f * 30.0f, slot, texture, taper);
            if (D_0021FFE0 == 0) {
                Multiply((Vec3 *)&vector, &weapon->matrix.up, -D_0021FFDC);
                vector.x += Random(-D_0021FF68, D_0021FF68);
                vector.y += Random(-10.0f, -1.0f);
                vector.z += Random(-D_0021FF68, D_0021FF68);
                Normalize((Vec3 *)&vector);
                func_1242E8(&muzzle, &weapon->matrix, &D_0021FF88);
                func_102E30(&muzzle, &vector, D_0023A3F0);
            }
            Advance(&D_0021FFE0, 10);
            chance = func_024D70(10, D_0020CC64->level) ? 6 : 8;
            if (RandomInt(chance) == 0) {
                func_1242E8(&vector, &weapon->matrix, &D_0021FF88);
                Copy(&cone.pos, (Vec3 *)&vector);
                Negate(&cone.dir, &weapon->matrix.up);
                cone.radius = 0.05f;
                cone.spread = 0.2f;
                cone.speed = 0.8f;
                if (func_024D70(10, D_0020CC64->level))
                    cone.config = D_00220020;
                else
                    cone.config = D_0021FFF0;
                func_0FBA00(D_0021FF58, &cone, 1, 0.0f, 0.0f);
            }
        }
    }
}
