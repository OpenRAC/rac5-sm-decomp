/* RAC5 role
 * Symbol: func_0591E8
 * Name: EmitJet
 * Kind: descriptive
 * Subsystem: Player / Travel effects
 * Confidence: medium
 * Behavior: Emits one step of a jet at a position against a direction. It
 *   places up to three glowing particles with a small random offset near the
 *   source, then creates a beam from the source to a randomly spread end
 *   point, with a width and a life time from the ranges in the settings. On
 *   every other call it also creates a second beam that is twice as wide. All
 *   colours have their alpha multiplied by the last argument.
 * Evidence: func_0E1630 creates a glowing particle and func_0DFDE8 a beam
 *   between two points, whose callback is set to func_0591B0. The flag at
 *   offset 0x594 of the first argument is flipped at the end of each call and
 *   selects the second beam. What the jet belongs to in the game is taken only
 *   from its callers and is still open.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x059370
 */

/* LEVEL_09.REL:0x059370 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef union {
    unsigned int value;
    struct {
        unsigned char r;
        unsigned char g;
        unsigned char b;
        unsigned char a;
    } part;
} Color;

typedef struct {
    float speed;
    float spread;
    float wide_spread;
    float size[3];
    int texture[3];
    unsigned int color[3];
    float life;
    int beam_kind;
    int wide_beam_kind;
    float width_low;
    float width_high;
    float push;
    float beam_life_low;
    float beam_life_high;
    float taper;
    Color beam_color;
    Color wide_beam_color;
    unsigned short beam_tag;
    char pad5E[2];
    unsigned short wide_beam_tag;
} JetSettings;

typedef struct {
    char pad00[0x594];
    unsigned char wide;
} Player;

typedef struct {
    unsigned int color;
    Vec3 pos;
    float width;
} End;

typedef struct Beam {
    void (*update)(struct Beam *beam);
    char pad04[4];
    End end[2];
    Vec3 drift;
    short life;
    short tag;
} Beam;

extern Vec3 D_00201A78;

extern int rand(void);
extern void func_0591B0(Beam *beam);
extern Beam *func_0DFDE8(unsigned char group, const Vec3 *from, const Vec3 *to, float width, const Vec3 *drift, float life, unsigned int colorA, unsigned int colorB, unsigned char fadeA, unsigned char fadeB, int count, int kind, unsigned char flag, unsigned char first);
extern void func_0E1630(int blend, const Vec3 *position, const Vec3 *velocity, float size, float growth, float life, float fade, float turn, float spin, unsigned int color, float alpha, int layer, int texture, float drag, int a, int b, int c, unsigned int tint);
extern unsigned int func_1D50E0(float value);

static inline float RandomUnit(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static inline float RandomRange(float low, float high)
{
    float width = high - low;

    return low + width * RandomUnit();
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Scale(Vec3 *d, const Vec3 *s, float scale)
{
    d->x = scale * s->x;
    d->y = scale * s->y;
    d->z = scale * s->z;
}

static inline void Add(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static inline void AddTo(Vec3 *d, const Vec3 *s)
{
    d->x += s->x;
    d->y += s->y;
    d->z += s->z;
}

static inline unsigned int Fade(unsigned int color, float alpha)
{
    unsigned int rgb = color & 0xFFFFFF;

    return rgb | (func_1D50E0((float)(color >> 24) * alpha) << 24);
}

static inline void SpawnGlow(int blend, const Vec3 *position, const Vec3 *velocity, float size, float growth, float life, float fade, float turn, float spin, unsigned int color, float alpha, int layer, int texture, unsigned int tint)
{
    func_0E1630(blend, position, velocity, size, growth, life, fade, turn, spin, color, alpha, layer, texture, 0.0f, 1, 0, 0, tint);
}

void func_0591E8(Player *player, const Vec3 *position, const Vec3 *direction, const JetSettings *settings, float alpha)
{
    Vec3 start;
    Vec3 velocity;
    Vec3 end;
    Vec3 push;
    Vec3 point;
    Beam *beam;
    unsigned int color;

    Copy(&start, position);
    start.x += RandomRange(-0.1f, 0.1f);
    start.y += RandomRange(-0.1f, 0.1f);
    start.z += RandomRange(-0.1f, 0.1f);
    Scale(&velocity, direction, -settings->speed);
    velocity.x += RandomRange(-settings->spread, settings->spread);
    velocity.y += RandomRange(-settings->spread, settings->spread);
    velocity.z += RandomRange(-settings->spread, settings->spread);
    Add(&end, &start, &velocity);
    Scale(&push, direction, -settings->push);
    Copy(&point, position);
    point.x += RandomRange(-0.03f, 0.03f);
    point.y += RandomRange(-0.03f, 0.03f);
    point.z += RandomRange(-0.03f, 0.03f);
    color = settings->color[0];
    if (color >> 24)
        SpawnGlow(1, &point, &D_00201A78, settings->size[0], 0.0f, settings->life, 1.0f, (0.15f * STEP), -(3.0f / 50.0f), Fade(color, alpha), 1.0f, 3, settings->texture[0], 0xFFFFFFFF);
    color = settings->color[1];
    if (color >> 24)
        SpawnGlow(0, &point, &D_00201A78, settings->size[1], 0.0f, settings->life, 1.0f, -0.12f, -(3.0f / 50.0f), Fade(color, alpha), 1.0f, 1, settings->texture[1], 0xFFFFFFFF);
    AddTo(&point, &push);
    color = settings->color[2];
    if (color >> 24)
        SpawnGlow(0, &point, &D_00201A78, settings->size[2], 0.0f, settings->life, 1.0f, -(3.0f / 50.0f), -(3.0f / 50.0f), Fade(color, alpha), 1.0f, 1, settings->texture[2], 0xFFFFFFFF);
    beam = 0;
    if (settings->beam_color.part.a) {
        float width = RandomRange(settings->width_low, settings->width_high);
        float life = RandomRange(settings->beam_life_low, settings->beam_life_high);
        const Vec3 *to = &end;
        const Vec3 *drift = &D_00201A78;

        beam = func_0DFDE8(2, position, to, width, drift, life, Fade(settings->beam_color.value, alpha), settings->beam_color.value & 0xFFFFFF, 1, 1, 1, settings->beam_kind, 0, 0);
    }
    if (beam != 0) {
        beam->update = func_0591B0;
        beam->end[1].width = beam->end[0].width * settings->taper;
        beam->tag = settings->beam_tag;
    }
    if (player->wide) {
        Scale(&velocity, direction, -settings->speed * 0.8f);
        velocity.x += RandomRange(-settings->wide_spread, settings->wide_spread);
        velocity.y += RandomRange(-settings->wide_spread, settings->wide_spread);
        velocity.z += RandomRange(-settings->wide_spread, settings->wide_spread);
        Add(&end, position, &velocity);
        beam = 0;
        if (settings->wide_beam_color.part.a) {
            float width = RandomRange(settings->width_low, settings->width_high) * 2.0f;
            float life = RandomRange(settings->beam_life_low, settings->beam_life_high);
            const Vec3 *to = &end;
            const Vec3 *drift = &D_00201A78;

            beam = func_0DFDE8(2, position, to, width, drift, life, Fade(settings->wide_beam_color.value, alpha), settings->wide_beam_color.value & 0xFFFFFF, 1, 1, 1, settings->wide_beam_kind, 0, 0);
        }
        if (beam != 0) {
            beam->update = func_0591B0;
            beam->end[1].width = beam->end[0].width * settings->taper;
            beam->tag = settings->wide_beam_tag;
        }
    }
    player->wide ^= 1;
}
