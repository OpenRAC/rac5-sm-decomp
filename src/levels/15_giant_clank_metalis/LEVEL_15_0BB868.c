/* RAC5 role
 * Symbol: func_0BB868
 * Name: SpawnDriftingSprite
 * Kind: descriptive
 * Subsystem: Effects / Sprites
 * Confidence: high
 * Behavior: Creates one sprite of the given kind and texture. It sets the
 *   size, the color, the start position, the velocity as speed times
 *   direction, the life, the decay and the start and end alpha of the two
 *   colors, stores the sine and cosine of the turn angle and turns the sprite
 *   once by it. With a matrix the shown position is the start position
 *   transformed by it, else the start position itself. func_0BBA90 becomes the
 *   update function of the sprite.
 * Evidence: func_077848 returns a free sprite or zero, D_001AFE00 is the
 *   texture table and func_0EAA88 transforms a point by a matrix. The Agents
 *   rocket update uses it for exhaust particles. func_0BBA90 was read only as
 *   far as needed for the field names.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0BB868, LEVEL_21.REL + 0x0BB868; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0BB868 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct Sprite Sprite;

typedef struct {
    Vec3 position;
    Vec3 velocity;
    float time_left;
    float period;
    float sine;
    float cosine;
    unsigned int start_alpha;
    unsigned int end_alpha;
    float decay;
    const void *matrix;
    float fraction;
    float fraction_step;
} Motion;

struct Sprite {
    void (*update)(Sprite *sprite);
    int pad04;
    unsigned int color;
    Vec3 position;
    float size;
    float cosine;
    float sine;
    Motion motion;
};

extern int D_001AFE00[];

extern float cosf(float x);
extern float sqrtf(float x);
extern Sprite *func_077848(int kind, int mode, unsigned short texture, int flag, int unused);
extern void func_0BBA90(Sprite *sprite);
extern void func_0EAA88(Vec3 *out, const void *matrix, const Vec3 *in);

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(Vec3 *out, float scale, const Vec3 *in)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *sine = s;
    *cosine = c;
}

static __inline__ void Rotate(Sprite *sprite, const Motion *motion)
{
    float y = sprite->sine;
    float x = sprite->cosine;
    float s = motion->sine;
    float c = motion->cosine;
    float sine = c * y - s * x;
    float cosine = c * x + s * y;

    sprite->cosine = cosine;
    sprite->sine = sine;
}

static __inline__ float StepOf(const Motion *motion)
{
    float period = motion->period;

    return 0.03333333507180214f / period;
}

void func_0BB868(int kind, const Vec3 *position, const Vec3 *direction, unsigned int start, unsigned int end,
                 float speed, float size, float period, float decay, float angle,
                 const void *matrix, int count, int texture)
{
    Sprite *sprite = func_077848(kind, count, D_001AFE00[texture], 0, 0);
    Motion *motion;

    if (sprite == 0)
        return;
    motion = &sprite->motion;
    sprite->update = func_0BBA90;
    sprite->color = start;
    sprite->size = size;
    Copy(&motion->position, position);
    motion->period = period;
    Scale(&motion->velocity, speed, direction);
    SinCos(angle, &motion->sine, &motion->cosine);
    Rotate(sprite, motion);
    motion->start_alpha = start >> 24;
    motion->end_alpha = end >> 24;
    motion->decay = decay;
    motion->time_left = period;
    motion->fraction = 0.0f;
    motion->fraction_step = StepOf(motion);
    motion->matrix = matrix;
    if (matrix != 0) {
        func_0EAA88(&sprite->position, matrix, &motion->position);
    } else {
        sprite->position.x = motion->position.x;
        sprite->position.y = motion->position.y;
        sprite->position.z = motion->position.z;
    }
}
