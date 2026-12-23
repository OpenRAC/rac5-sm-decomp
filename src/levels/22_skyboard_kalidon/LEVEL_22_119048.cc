/* RAC5 role
 * Symbol: func_119048
 * Name: TessellateSpeedSurfaceSparks
 * Kind: descriptive
 * Subsystem: Speed surface / Particle geometry
 * Confidence: high
 * Behavior: Steps the sparks of the speed surfaces and draws each live one
 *   as a ribbon; returns the number of vertices written. The life of a spark
 *   counts down by 1, a spark is drawn only while its life is not above its
 *   visible time and is dropped at 0. Its place along the closed centre line
 *   moves by its speed, the texture row advances through 21 steps, and two
 *   pairs of colours are blended by age. For six cross sections behind the
 *   spark the point on the line is interpolated, moved by the offset of the
 *   spark and widened to both sides by a table factor, which gives 14 strip
 *   vertices of 48 bytes. When the output has no room for a block, the count
 *   of the block is cut to what fits.
 * Evidence: The accepted registration function at 0x1187D8 passes this
 *   address with a particle size of 0x40 bytes, and LEVEL_22:0x118848 fills
 *   the same 0x40-byte record (offset, place, side, state, life, visible time,
 *   width, length, four colours, phase). D_002E79B0 is the list of surfaces
 *   used by LEVEL_22:0x117D58; the six texture columns and the row height are
 *   read behind it. D_00178E88 holds the six width factors. func_14A630
 *   converts a float to unsigned.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x119048; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x119048 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float u;
    float v;
    float q;
    int pad0C;
    float r, g, b, a;
    float x;
    float y;
    float z;
    float w;
} Vertex;

typedef struct {
    Vec3 position;
    char pad0C[0x14];
} PathPoint;

typedef struct {
    char pad00[0x90];
    PathPoint *points;
    char pad94[4];
    Vec3 side;
    char padA4[0x24];
    unsigned int count;
} SurfaceState;

typedef struct {
    Vec3 offset;
    float place;
    float speed;
    SurfaceState *state;
    float life;
    float time_left;
    float width;
    float length;
    unsigned int colors[4];
    unsigned int phase;
    int pad3C;
} Spark;

typedef struct Block {
    struct Block *previous;
    struct Block *next;
    Spark *sparks;
    unsigned short first;
    unsigned short count;
} Block;

typedef struct {
    void *surfaces[128];
    int surface_count;
    char pad204[0x1C];
    unsigned int section_u[6];
    unsigned int section_v;
} SurfaceTable;

extern "C" {
extern const float D_00178E88[6];
extern SurfaceTable D_002E79B0;

extern float floorf(float x);
extern unsigned int func_14A630(float value);

int func_119048(Vertex *out, int capacity, Block *group, void *setup);
}

#define DROP(p, first, end) \
    if (p == first) {       \
        first++;            \
        p++;                \
    } else {                \
        end--;              \
        *p = *end;          \
    }

static inline float Half(unsigned int value)
{
    return value * 0.5f;
}

static inline float Texel(unsigned int value)
{
    return value * 3.0517578125e-05f;
}

#define SET_VERTEX(vertex, uv, color, point)            \
    do {                                                \
        Vertex *out = (vertex);                         \
        out->u = Texel((uv) & 0xFFFF);                  \
        out->v = Texel(((uv) >> 16) & 0xFFFF);          \
        out->q = 1.0f;                                  \
        out->r = Half((color) & 0xFF);                  \
        out->g = Half(((color) & 0xFF00) >> 8);         \
        out->b = Half(((color) & 0xFF0000) >> 16);      \
        out->a = Half(((color) & 0xFF000000) >> 24);    \
        out->x = (point).x;                             \
        out->y = (point).y;                             \
        out->z = (point).z;                             \
        out->w = 1.0f;                                  \
    } while (0)

static inline void Wrap(float *value, float low, float high)
{
    float x = *value;

    if (x < 0.0f)
        *value = high - (low - x);
    else if (high < x)
        *value = low + (x - high);
}

static inline void Lerp(Vec3 *out, const Vec3 *a, const Vec3 *b, float t)
{
    out->x = (b->x - a->x) * t + a->x;
    out->y = (b->y - a->y) * t + a->y;
    out->z = (b->z - a->z) * t + a->z;
}

static inline void Add(Vec3 *out, const Vec3 *a)
{
    out->x += a->x;
    out->y += a->y;
    out->z += a->z;
}

static inline void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static inline void SubtractScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->x = a->x - b->x * k;
    out->y = a->y - b->y * k;
    out->z = a->z - b->z * k;
}

static inline unsigned int MixColors(unsigned int a, unsigned int b, float t)
{
    float s = 1.0f - t;
    int c0 = (int)((a & 0xFF) * s + (b & 0xFF) * t);
    int c1 = (int)(((a >> 8) & 0xFF) * s + ((b >> 8) & 0xFF) * t);
    int c2 = (int)(((a >> 16) & 0xFF) * s + ((b >> 16) & 0xFF) * t);
    int c3 = (int)(((a >> 24) & 0xFF) * s + ((b >> 24) & 0xFF) * t);

    return (c3 << 24) | (c2 << 16) | (c1 << 8) | c0;
}

int func_119048(Vertex *out, int capacity, Block *group, void *setup)
{
    Vertex *vertex = out;
    Vertex *limit = out + capacity;
    Block *block;

    for (block = group->next; block != group; block = block->next) {
        int room = limit - vertex;

        if (room < block->count * 14) {
            block->count = room / 14;
            if (block->count == 0)
                continue;
        }
        Spark *first = block->sparks + block->first;
        Spark *end = first + block->count;
        Spark *spark = first;
        do {
            spark->life -= 1.0f;
            if (spark->life > spark->time_left) {
                spark++;
                continue;
            }
            if (spark->life <= 0.0f) {
                DROP(spark, first, end)
                continue;
            }
            float t = 1.0f - spark->life / spark->time_left;
            SurfaceState *state = spark->state;
            spark->phase = (spark->phase + 1) % 21;
            unsigned char used = 0;
            unsigned int slide = func_14A630(spark->phase * 32768.0f / 21.0f);
            unsigned int near_color = MixColors(spark->colors[2], spark->colors[3], t);
            unsigned int far_color = MixColors(spark->colors[0], spark->colors[1], t);
            spark->place += spark->speed;
            {
                float low = 0.0f;

                Wrap(&spark->place, low, state->count);
            }
            float step = spark->speed < 0.0f ? spark->length / 5.0f : -(spark->length / 5.0f);
            for (unsigned char i = 0; i < 6; i++) {
                float place = spark->place + i * step;

                {
                    float low = 0.0f;

                    Wrap(&place, low, state->count);
                }
                unsigned char from = (int)place;
                unsigned char to = (from + 1) % state->count;
                float fraction = place - floorf(place);
                Vec3 center;
                Lerp(&center, &state->points[from].position, &state->points[to].position, fraction);
                Add(&center, &spark->offset);
                float part = i / 5.0f;
                unsigned int color = MixColors(near_color, far_color, part);
                Vec3 edge;
                AddScaled(&edge, &center, &state->side, spark->width * D_00178E88[i]);
                SET_VERTEX(&vertex[used++], D_002E79B0.section_u[i] + slide, color, edge);
                if (i == 0)
                    SET_VERTEX(&vertex[used++], D_002E79B0.section_u[i] + slide, color, edge);
                SubtractScaled(&edge, &center, &state->side, spark->width * D_00178E88[i]);
                SET_VERTEX(&vertex[used++], (D_002E79B0.section_u[i] + slide) | (D_002E79B0.section_v << 16), color, edge);
                if (i == 5)
                    SET_VERTEX(&vertex[used++], (D_002E79B0.section_u[i] + slide) | (D_002E79B0.section_v << 16), color, edge);
            }
            vertex += 14;
            spark++;
        } while (spark != end);
        block->count = end - first;
        block->first = first - block->sparks;
    }
    return vertex - out;
}
