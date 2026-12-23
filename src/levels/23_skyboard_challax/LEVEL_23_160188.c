/* RAC5 role
 * Symbol: func_160188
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
 * Evidence: func_1628A0 starts a beam from an offset, a velocity, a width,
 *   two colours and a texture, func_0F0050 emits particles from a cone record
 *   with position, axis and settings, func_116DB0 transforms the muzzle offset
 *   D_001DAFE8 by the weapon matrix, and func_022F40 is called with gadget
 *   slot 10 and the player level value. The accepted caller uses it for the
 *   flame of a weapon while ammunition is spent. The name of the weapon is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x160188; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x160188 */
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

extern Player *D_001C79E4;
extern int D_001DAFB8;
extern unsigned int D_001DAFBC;
extern float D_001DAFC0;
extern float D_001DAFC4;
extern float D_001DAFC8;
extern float D_001DAFCC;
extern float D_001DAFD0;
extern float D_001DAFD4;
extern float D_001DAFD8;
extern float D_001DAFDC;
extern float D_001DAFE0;
extern float D_001DAFE4;
extern Vec4 D_001DAFE8;
extern float D_001DAFF8;
extern float D_001DAFFC;
extern int D_001DB000;
extern int D_001DB004;
extern float D_001DB03C;
extern unsigned int D_001DB040;
extern char D_001DB050[];
extern char D_001DB080[];
extern Colours D_001F2B30;
extern unsigned int D_001F2B54;
extern char D_001F2B60[];

extern int func_022F40(int slot, int level);
extern void func_116DB0(Vec4 *dst, Matrix *matrix, Vec4 *vec);
extern void func_0F7480(void *a, void *b, void *c);
extern void func_0F0050(int emitter, Cone *cone, int count, float age, float age_step);
extern void func_1628A0(unsigned char kind, Weapon *source, Vec4 *offset, Vec3 *velocity, float speed, float frames, float width, unsigned int colour0, unsigned int colour1, unsigned char fade0, unsigned char fade1, float fade_time, int slot, int texture, float taper);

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

void func_160188(Weapon *weapon)
{
    Owner *owner = weapon->owner;
    Vec3 velocity;
    Vec4 offset;
    Vec4 vector;
    Vec4 muzzle;
    Cone cone;
    unsigned int i;

    D_001DAFFC -= 1.0f;
    if (D_001DAFFC <= 0.0f) {
        D_001DAFFC = D_001DAFF8;
        for (i = 0; i < D_001DAFBC; i++) {
            unsigned int colour;
            int frames;
            float taper;
            float width;
            int texture;
            int chance;
            int slot = 1;

            Copy4(&offset, &D_001DAFE8);
            texture = 0;
            colour = D_001F2B30.start;
            if (func_022F40(10, D_001C79E4->level))
                colour = D_001F2B54;
            taper = D_001DAFD8;
            frames = D_001DB000;
            if (RandomInt(3) == 0) {
                taper = D_001DAFDC;
                texture = 1;
                frames = D_001DB004;
                colour = 0xFFFFFFFF;
                offset.x += Random(-0.1f, 0.1f);
                offset.y += Random(-0.1f, 0.1f);
                offset.z += Random(-0.1f, 0.1f);
                velocity.x = Random(-D_001DAFC4, D_001DAFC4);
                velocity.y = Random(-D_001DAFC4, D_001DAFC4);
                velocity.z = Random(-D_001DAFC4, D_001DAFC4);
            } else {
                offset.x += Random(-0.2f, 0.2f);
                offset.y += Random(-0.2f, 0.2f);
                offset.z += Random(-0.2f, 0.2f);
                velocity.x = Random(-D_001DAFC0, D_001DAFC0);
                velocity.y = Random(-D_001DAFC0, D_001DAFC0);
                velocity.z = Random(-D_001DAFC0, D_001DAFC0);
            }
            width = D_001DAFD0;
            if (func_022F40(10, D_001C79E4->level))
                width = D_001DAFD4;
            func_1628A0(2, weapon, &offset, &velocity, owner->speed * 1.2f, frames, Random(D_001DAFCC, width), colour, D_001F2B30.end & 0xFFFFFF, 1, 0, Random(D_001DAFE0, D_001DAFE4) * 0.016667f * 30.0f, slot, texture, taper);
            if (D_001DB040 == 0) {
                Multiply((Vec3 *)&vector, &weapon->matrix.up, -D_001DB03C);
                vector.x += Random(-D_001DAFC8, D_001DAFC8);
                vector.y += Random(-10.0f, -1.0f);
                vector.z += Random(-D_001DAFC8, D_001DAFC8);
                Normalize((Vec3 *)&vector);
                func_116DB0(&muzzle, &weapon->matrix, &D_001DAFE8);
                func_0F7480(&muzzle, &vector, D_001F2B60);
            }
            Advance(&D_001DB040, 10);
            chance = func_022F40(10, D_001C79E4->level) ? 6 : 8;
            if (RandomInt(chance) == 0) {
                func_116DB0(&vector, &weapon->matrix, &D_001DAFE8);
                Copy(&cone.pos, (Vec3 *)&vector);
                Negate(&cone.dir, &weapon->matrix.up);
                cone.radius = 0.05f;
                cone.spread = 0.2f;
                cone.speed = 0.8f;
                if (func_022F40(10, D_001C79E4->level))
                    cone.config = D_001DB080;
                else
                    cone.config = D_001DB050;
                func_0F0050(D_001DAFB8, &cone, 1, 0.0f, 0.0f);
            }
        }
    }
}
