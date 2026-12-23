/* RAC5 role
 * Symbol: func_0BBA90
 * Name: SimpleFlame_Update
 * Kind: descriptive
 * Subsystem: Particles / Flame
 * Confidence: high
 * Behavior: Updates one flame particle for a frame. It lowers the remaining
 *   life by 1/30 and releases the particle when the life is over; otherwise it
 *   moves it, shrinks it down to zero size, turns it by a fixed step angle,
 *   blends its alpha between two values and writes the drawn position, through
 *   the parent matrix when there is one. It returns nothing.
 * Evidence: func_07B7D8 releases a particle, and D_0014B018 holds the
 *   particle that is being updated and is cleared instead of released.
 *   func_0EAA88 transforms a point by a matrix. The same function in
 *   OpenRAC/rac-sac-decomp is named SimpleFlame_Update. The integer behind the
 *   life value is not read here and its meaning is unknown.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0BBA90, LEVEL_21.REL + 0x0BBA90; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0BBA90 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Mat4 {
    float m[16];
} Mat4;

typedef struct Motion {
    Vec3 pos;
    Vec3 vel;
    float life;
    float period;
    float sine;
    float cosine;
    int startAlpha;
    int endAlpha;
    float shrink;
    const Mat4 *matrix;
    float time;
    float step;
} Motion;

typedef struct Part {
    void (*update)(struct Part *part);
    int unk_04;
    unsigned int color;
    Vec3 pos;
    float size;
    float dirX;
    float dirY;
    Motion motion;
} Part;

extern Part *D_0014B018;

extern void func_07B7D8(Part *part);
extern void func_0EAA88(Vec3 *out, const Mat4 *matrix, const Vec3 *v);

/* Releases a particle and clears the pointer to it; the one being updated is only marked as released. */
#define RELEASE_PARTICLE(slot)             \
    do {                                   \
        if ((slot) != 0) {                 \
            if ((slot) == D_0014B018) {    \
                D_0014B018 = 0;            \
            } else {                       \
                func_07B7D8(slot);         \
            }                              \
        }                                  \
        (slot) = 0;                        \
    } while (0)

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ const float *Max(const float *a, const float *b)
{
    return *a < *b ? b : a;
}

/* Takes an amount from a value, down to zero. */
static __inline__ void Lower(float *value, float amount)
{
    float zero;

    *value -= amount;
    zero = 0.0f;
    *value = *Max(&zero, value);
}

static __inline__ void Rotate(Part *part, float sine, float cosine)
{
    float y = part->dirY;
    float x = part->dirX;

    part->dirY = cosine * y - sine * x;
    part->dirX = cosine * x + sine * y;
}

static __inline__ int Mix(int from, int to, float t)
{
    return (int)((float)(to - from) * t) + from;
}

void func_0BBA90(Part *part)
{
    Motion *m = &part->motion;

    m->life -= 0.033333335f;
    if (m->life <= 0.0f) {
        RELEASE_PARTICLE(part);
        return;
    }
    Add(&m->pos, &m->pos, &m->vel);
    Lower(&part->size, m->shrink);
    Rotate(part, m->sine, m->cosine);
    part->color = (part->color & 0xFFFFFF) | (Mix(part->motion.startAlpha, part->motion.endAlpha, m->time) << 24);
    if (m->matrix != 0) {
        func_0EAA88(&part->pos, m->matrix, &m->pos);
    } else {
        part->pos.x = m->pos.x;
        part->pos.y = m->pos.y;
        part->pos.z = m->pos.z;
    }
    m->time += m->step;
}
