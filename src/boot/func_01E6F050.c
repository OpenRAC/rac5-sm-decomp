/* RAC5 role
 * Symbol: func_01E6F050
 * Name: RatchetShipExhaust_UpdateAndTesselate
 * Kind: descriptive
 * Subsystem: Particles / Exhaust
 * Confidence: high
 * Behavior: Update and draw callback of the Ratchet ship exhaust. It ages
 *   every particle and drops the dead ones, turns and moves the others, and
 *   blends size and color with the age. A particle that falls below its ground
 *   height is put on the ground and gets a random new direction with a part of
 *   its speed. Each particle that lies inside the view is written as a turned
 *   square of six vertices. Returns the number of vertices written, and
 *   shortens a group when the vertex buffer is too small.
 * Evidence: The registration function of the Ratchet ship exhaust passes
 *   this address, and the emitter fills the same 68-byte records. A ground
 *   height of -100000 or less switches the bounce off. The bounce adds the
 *   cosine part to the vertical speed, as the code does. The name follows
 *   PAR_UpdateAndTesselate__F10DRAW_LayerT0Uib, which calls such callbacks,
 *   and is not a symbol of the game.
 * Scope: SCUS_976.15, BOOT 0x01E6F050, one placement
 */

/* USA boot 0x01E6F050, 4452 bytes. */
typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float m[16];
} MATRIX4;

typedef struct {
    float s, t, q, pad_0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

typedef struct {
    VEC3 pos;
    VEC3 velocity;
    float age;
    float rate;
    float turn;
    float spin;
    float size;
    float size_end;
    unsigned int color;
    unsigned int color_end;
    float pull;
    float ground;
    float bounce;
} Particle;

typedef struct Unit {
    struct Unit *previous;
    struct Unit *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Unit;

typedef struct {
    MATRIX4 transform;
    char pad40[0x30];
    VEC3 position;
    char pad7C[0x44];
    VEC3 center;
    float limit_x;
    float limit_y;
    float scale_x;
    float scale_y;
} View;

typedef struct {
    const View *view;
    unsigned short width;
    unsigned short height;
} Context;

extern float fmodf(float x, float y);
extern float sqrtf(float x);
extern float cosf(float x);
extern float sinf(float x);
extern float fabsf(float x);
extern int rand(void);

static inline float WrapAngle(float angle)
{
    angle = fmodf(angle, 6.2831854820251465f);
    if (angle < -3.1415927410125732f)
        angle += 6.2831854820251465f;
    else if (angle >= 3.1415927410125732f)
        angle -= 6.2831854820251465f;
    return angle;
}

static inline unsigned int BlendColor(unsigned int from, unsigned int to, float t)
{
    float s = 1.0f - t;
    int r = (from & 0xFF) * s + (to & 0xFF) * t;
    int g = ((from >> 8) & 0xFF) * s + ((to >> 8) & 0xFF) * t;
    int b = ((from >> 16) & 0xFF) * s + ((to >> 16) & 0xFF) * t;
    int a = ((from >> 24) & 0xFF) * s + ((to >> 24) & 0xFF) * t;

    return (a << 24) | (b << 16) | (g << 8) | r;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * (rand() * 4.656612873077393e-10f);
}

static inline float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void SetLength(VEC3 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.384185791015625e-7f)) {
        float current = sqrtf(square);
        float scale = length / current;

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

/* Statement macro: one corner of a quad. The texture coordinates are packed in two halves of 16 bits. */
#define SET_VERTEX(vertex_, st_, color_, x_, y_, z_)                  \
    do {                                                              \
        Vertex *corner = (vertex_);                                   \
                                                                      \
        corner->s = (st_) & 0xFFFF;                                   \
        corner->t = ((st_) >> 16) & 0xFFFF;                           \
        corner->q = 1.0f;                                             \
        corner->r = ((color_) & 0xFF) * 0.5f;                         \
        corner->g = (((color_) & 0xFF00) >> 8) * 0.5f;                \
        corner->b = (((color_) & 0xFF0000) >> 16) * 0.5f;             \
        corner->a = (((color_) & 0xFF000000) >> 24) * 0.5f;           \
        corner->x = (x_);                                             \
        corner->y = (y_);                                             \
        corner->z = (z_);                                             \
        corner->w = 1.0f;                                             \
    } while (0)

int func_01E6F050(Vertex *vertices, int capacity, const Unit *group, const Context *context)
{
    Vertex *vertex = vertices;
    Vertex *limit = vertices + capacity;
    const View *view = context->view;
    unsigned int st10 = context->width;
    unsigned int st01 = context->height << 16;
    unsigned int st11 = st10 | st01;
    float center_x = view->center.x;
    float center_y = view->center.y;
    float center_z = view->center.z;
    float limit_x = view->limit_x;
    float limit_y = view->limit_y;
    float scale_x = view->scale_x;
    float scale_y = view->scale_y;
    float m0 = view->transform.m[0];
    float m1 = view->transform.m[1];
    float m2 = view->transform.m[2];
    float m3 = view->transform.m[3];
    float m4 = view->transform.m[4];
    float m5 = view->transform.m[5];
    float m6 = view->transform.m[6];
    float m7 = view->transform.m[7];
    float m8 = view->transform.m[8];
    float m9 = view->transform.m[9];
    float m10 = view->transform.m[10];
    float m11 = view->transform.m[11];
    float m12 = view->transform.m[12];
    float m13 = view->transform.m[13];
    float m14 = view->transform.m[14];
    float m15 = view->transform.m[15];
    Unit *unit;

    for (unit = group->next; unit != group; unit = unit->next) {
        Particle *first;
        Particle *end;
        Particle *p;
        int space = limit - vertex;

        if (space < unit->count * 6) {
            unit->count = space / 6;
            if (unit->count == 0)
                continue;
        }
        first = unit->particles + unit->first;
        end = first + unit->count;
        p = first;
        do {
            float age;
            float size;
            unsigned int color;
            VEC3 position;
            float cosine, sine;
            float x, y, z, w;
            float inverse, radius, width, height;
            float px, py, pz;
            float ax, ay, bx, by;
            float sx, sy;
            float over_x, over_y;
            int x0, y0, x1, y1, x2, y2, x3, y3, depth;

            p->age += p->rate;
            if (p->age > 1.0f) {
                if (p == first) {
                    first++;
                    p++;
                } else {
                    end--;
                    *p = *end;
                }
                continue;
            }
            p->turn += p->spin;
            p->turn = WrapAngle(p->turn);
            Add(&p->pos, &p->pos, &p->velocity);
            age = p->age;
            size = p->size + (p->size_end - p->size) * age;
            color = BlendColor(p->color, p->color_end, age);
            if (p->ground > -100000.0f && p->pos.y <= p->ground) {
                float speed;
                float angle;

                p->pos.y = p->ground;
                speed = Length(&p->velocity) * p->bounce;
                p->velocity.y = 0.0f;
                angle = RandomRange(-3.1415927410125732f, 3.1415927410125732f);
                p->velocity.x += sinf(angle) * speed;
                p->velocity.y += cosf(angle) * speed;
            }
            position.x = p->pos.x;
            position.y = p->pos.y;
            position.z = p->pos.z;
            if (p->pull != 0.0f) {
                VEC3 step;

                Subtract(&step, &context->view->position, &position);
                SetLength(&step, p->pull);
                Add(&position, &position, &step);
            }
            cosine = cosf(p->turn);
            sine = sinf(p->turn);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 16 bytes longer */
                x = position.x * m0 + position.y * m4 + position.z * m8 + m12;
                y = position.x * m1 + position.y * m5 + position.z * m9 + m13;
                z = position.x * m2 + position.y * m6 + position.z * m10 + m14;
                w = position.x * m3 + position.y * m7 + position.z * m11 + m15;
                if (w < size)
                    goto hidden;
                inverse = 1.0f / w;
                radius = size * inverse;
                px = x * inverse;
                py = y * inverse;
                pz = z * inverse;
                width = scale_x * radius;
                height = scale_y * radius;
                ax = cosine * width;
                bx = sine * width;
                ay = sine * height;
                by = cosine * height;
                over_x = fabsf(px) - fabsf(ax) - fabsf(bx);
                over_y = fabsf(py) - fabsf(ay) - fabsf(by);
                sx = center_x + px;
                sy = center_y + py;
                x0 = sx - ax - bx;
                y0 = sy - ay + by;
                x1 = sx - ax + bx;
                y1 = sy - ay - by;
                x2 = sx + ax - bx;
                y2 = sy + ay + by;
                x3 = sx + ax + bx;
                y3 = sy + ay - by;
                depth = center_z + pz;
                if (limit_x < over_x || limit_y < over_y)
                    goto hidden;
            } while (0);
            /* The strip starts and ends with a transparent copy of its first and last corner. */
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 17 of 1113 words differ */
                Vertex *quad = vertex;

                SET_VERTEX(&quad[0], 0u, 0u, x0, y0, depth);
                SET_VERTEX(&quad[1], 0u, color, x0, y0, depth);
                SET_VERTEX(&quad[2], st01, color, x1, y1, depth);
                SET_VERTEX(&quad[3], st10, color, x2, y2, depth);
                SET_VERTEX(&quad[4], st11, color, x3, y3, depth);
                SET_VERTEX(&quad[5], st11, 0u, x3, y3, depth);
            } while (0);
            vertex += 6;
        hidden:
            p++;
        } while (p != end);
        unit->count = end - first;
        unit->first = first - unit->particles;
    }
    return vertex - vertices;
}
