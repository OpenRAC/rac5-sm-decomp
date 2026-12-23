/* RAC5 role
 * Symbol: func_0D3EC8
 * Name: EmitTexturedQuad
 * Kind: descriptive
 * Subsystem: Particles / Textured quad
 * Confidence: high
 * Behavior: Creates one particle of the given profile between two points. It
 *   stores its start and end size, speed, scale, alpha from the duration and
 *   the fade time, a color without alpha and the texture corners in texels,
 *   mirrored in each direction on request. It does nothing when no particle is
 *   free.
 * Evidence: func_087B10 returns a free particle and a success flag,
 *   func_087D60 gives the texture word of the profile and func_089818 the size
 *   of that texture. The shield charger uses it for its sparks. The meaning of
 *   the speed and scale values is taken from the argument names of that
 *   caller.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0D3EC8; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0D3EC8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float age;
    float rate;
    Vec3 start;
    Vec3 end;
    unsigned int color;
    float size;
    float growth;
    float speed;
    float scale;
    float alpha;
    unsigned int from;
    unsigned int to;
} Particle;

extern void *func_087B10(int *ok, int profile, int extra);
extern int func_087D60(int profile);
extern void func_089818(int *width, int *height, int texture);

static __inline__ unsigned int Pack(int u, int v)
{
    return u | v << 16;
}

void func_0D3EC8(int profile, const Vec3 *start, const Vec3 *end, float endSize, float startSize, float speed,
                 float duration, float fade, unsigned int color, int flipX, int flipY, float scale)
{
    int ok;
    int width;
    int height;
    int texture;
    int right_edge;
    int bottom_edge;
    int left;
    int right;
    int top;
    int bottom;
    Particle *p = func_087B10(&ok, profile, 1);

    if (!ok) {
        return;
    }
    texture = ((unsigned int)func_087D60(profile) >> 16) & 0x7FF;
    func_089818(&width, &height, texture);
    right_edge = width;
    bottom_edge = height;
    if (flipX) {
        left = right_edge;
        right = 0;
    } else {
        left = 0;
        right = right_edge;
    }
    if (flipY) {
        top = bottom_edge;
        bottom = 0;
    } else {
        top = 0;
        bottom = bottom_edge;
    }
    p->age = 1.0f;
    p->rate = 1.0f / duration;
    p->start = *start;
    p->end = *end;
    p->color = color & 0xFFFFFF;
    p->size = startSize;
    p->growth = endSize - startSize;
    p->speed = speed;
    p->scale = scale;
    p->alpha = duration / fade * 255.9f;
    p->from = Pack(left, top);
    p->to = Pack(right, bottom);
}
