/* RAC5 role
 * Symbol: func_176CA8
 * Name: EmitBurnerFlames
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Walks the object list between D_001BF58C and D_001BF590. For
 *   every object with flag bits 0x201 whose data is active and burning, it
 *   places four emission points from D_001D87B8 at the object's scale and
 *   emits one rising orange particle at each. One time in five it also emits
 *   two longer lived grey particles, the second one with a slightly shifted
 *   position.
 * Evidence: func_0D3B68 is the line particle emitter and receives the colors
 *   0xFF4080FF, 0xFF808080 and 0x80808080, and D_001CDF48 supplies the
 *   direction that is scaled to a random speed. The list limits are globals
 *   that another function fills from a table entry with a fixed key. The kind
 *   of object is not identified by name.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x178060
 */

/* LEVEL_19.REL:0x178060 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad_00[0x8];
    float scale;
    char pad_0C[0x30];
    int active;
    char pad_40[4];
    unsigned char burning;
} BurnerData;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    char pad_40[0x18];
    BurnerData *data;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[0x18];
} Moby;

extern Moby *D_001BF58C;
extern Moby *D_001BF590;
extern Vec4 D_001CDF48;
extern const Vec4 D_001D87B8[4];

extern int rand(void);
extern void func_0D3B68(int blend, const Vec4 *position, const Vec4 *velocity, float size, float growth, float life, float fade,
                        float roll, float spin, unsigned int color, float alpha, int layer, int kind, float drag,
                        int a, int b, int c, unsigned int tint);

static inline float RandomUnit(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * RandomUnit();
}

static inline const Vec4 *GetUp(void)
{
    return &D_001CDF48;
}

static inline int RandomBelow(int limit)
{
    return limit ? rand() % limit : 0;
}

static inline void AddScaled(Vec4 *out, const Vec4 *base, const Vec4 *offset, float scale)
{
    float x = offset->x * scale;
    float y = offset->y * scale;
    float z = offset->z * scale;

    out->x = base->x + x;
    out->y = base->y + y;
    out->z = base->z + z;
}

static inline void Set(Vec4 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void Scale(Vec4 *out, float scale, const Vec4 *v)
{
    Set(out, scale * v->x, scale * v->y, scale * v->z);
}

static inline void Emit(int blend, const Vec4 *position, const Vec4 *velocity, float size, float growth, float life, float fade,
                        float roll, float spin, unsigned int color, float alpha, int layer, int kind)
{
    func_0D3B68(blend, position, velocity, size, growth, life, fade, roll, spin, color, alpha, layer, kind, 0.0f, 1, 0, 0, 0xFFFFFFFF);
}

void func_176CA8(void)
{
    Moby *moby;

    for (moby = D_001BF58C; moby != D_001BF590; moby++) {
        if ((moby->flags & 0x201) == 0x201) {
            BurnerData *data = moby->data;

            if (data->active && data->burning) {
                unsigned int i;

                for (i = 0; i < 4; i++) {
                    Vec4 position;
                    Vec4 velocity;
                    float speed;
                    float life;
                    float size;
                    const Vec4 *direction = &velocity;

                    AddScaled(&position, &moby->position, &D_001D87B8[i], data->scale);
                    speed = RandomRange(0.032f, 0.064f);

                    life = RandomBelow(3) + 5;
                    size = RandomRange(0.05f, 0.15f);
                    Scale(&velocity, speed, GetUp());
                    Emit(0, &position, direction, 0.15f, 0.0f, life, life * 0.5f, -(0.10000000894069672f * STEP), -0.024f, 0xFF4080FF, 1.0f, 1, 0x17);

                    if (RandomBelow(5) == 0) {
                        unsigned int extra = RandomBelow((int)life);

                        Emit(2, &position, direction, size, 0.0f, life + extra, life * 0.666f, -(0.10000000894069672f * STEP), 0.012f, 0xFF808080, 1.0f, 3, 0);
                        {
                            Vec4 other;
                            Vec4 jitter = { 0.0f };

                            jitter.x = position.x + RandomRange(-0.05f, 0.05f);
                            jitter.y = position.y + RandomRange(-0.05f, 0.05f);
                            jitter.z = position.z + RandomRange(-0.05f, 0.05f);
                            other = jitter;
                            Emit(1, &other, direction, size, 0.0f, life + extra, life * 0.666f, (0.05000000447034836f * STEP), 0.012f, 0x80808080, 1.0f, 1, 0);
                        }
                    }
                }
            }
        }
    }
}
