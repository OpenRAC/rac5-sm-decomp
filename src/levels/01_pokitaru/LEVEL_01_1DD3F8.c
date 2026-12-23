/* RAC5 role
 * Symbol: func_1DD3F8
 * Name: UpdateAndDrawDecals
 * Kind: descriptive
 * Subsystem: Effects / Decals
 * Confidence: high
 * Behavior: Batch callback of the decals. It lowers the life of every decal
 *   by its rate and removes a finished one by moving the first index or by
 *   copying the last record over it. For the others it steps to the next stage
 *   of the settings when its time is over, computes the size and the four
 *   color parts from the start values and slopes of the stage, and writes a
 *   strip of six world-space vertices whose first and last vertex are
 *   invisible. A decal that sticks to an object is turned and moved with it,
 *   and is released when the flags of the object say that it is gone. Returns
 *   the number of vertices written.
 * Evidence: The accepted caller at 0x1DFE40 registers this address with a
 *   record size of 56 bytes, the step of the particle loop. func_125DE0
 *   multiplies the position and the two axes by the rows of the object matrix,
 *   and the busy test on the flags word is the one of the decal placement body
 *   at 0x1DD0A8. For a decal that has just been released no vertices are
 *   written although the output pointer advances.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1DD3F8; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1DD3F8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float start;
    unsigned int color;
    float size;
    float end;
    float growth;
    float red;
    float green;
    float blue;
    float alpha;
} Stage;

typedef struct {
    char pad_00[0x10];
    Stage *stages;
} Settings;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    char pad_40[0x24];
    unsigned int flags;
} Object;

typedef struct {
    Vec3 position;
    Vec3 side;
    Vec3 front;
} Frame;

typedef struct {
    float life;
    float rate;
    const Settings *settings;
    int stage;
    Frame frame;
    Object *object;
} Particle;

typedef struct Batch {
    struct Batch *previous;
    struct Batch *next;
    Particle *records;
    unsigned short first;
    unsigned short count;
} Batch;

typedef struct {
    float u, v, q, pad_0C;
    float red, green, blue, alpha;
    float x, y, z, w;
} Vertex;

typedef struct {
    unsigned char value;
} Flag;

extern void func_125DE0(float *out, const Object *matrix, const float *in, int count);

#define SET_TEXTURE(vertex, left, top) \
    (vertex)->u = (left); \
    (vertex)->v = (top); \
    (vertex)->q = 1.0f

#define SET_COLOR(vertex, color) \
    (vertex)->red = ((color) & 0xFF) * 0.5f; \
    (vertex)->green = (((color) & 0xFF00) >> 8) * 0.5f; \
    (vertex)->blue = (((color) & 0xFF0000) >> 16) * 0.5f; \
    (vertex)->alpha = (((color) & 0xFF000000) >> 24) * 0.5f

#define SET_POSITION(vertex, px, py, pz) \
    (vertex)->x = (px); \
    (vertex)->y = (py); \
    (vertex)->z = (pz); \
    (vertex)->w = 1.0f

/* Fills one visible 48-byte vertex. */
#define WRITE_CORNER(vertex, address, left, top, color, px, py, pz) \
    do { \
        (vertex) = (address); \
        SET_TEXTURE(address, left, top); \
        SET_COLOR(vertex, color); \
        SET_POSITION(vertex, px, py, pz); \
    } while (0)

/* Fills an invisible vertex that starts or ends a strip. */
#define WRITE_END(vertex, left, top, level, px, py, pz) \
    do { \
        SET_TEXTURE(vertex, left, top); \
        (vertex)->red = (level); \
        (vertex)->green = (level); \
        (vertex)->blue = (level); \
        (vertex)->alpha = (level); \
        SET_POSITION(vertex, px, py, pz); \
    } while (0)

static __inline__ void AddPosition(Vec3 *out, const Vec4 *offset)
{
    out->x += offset->x;
    out->y += offset->y;
    out->z += offset->z;
}

static __inline__ Flag IsBusy(unsigned int flags)
{
    Flag busy;

    busy.value = 0;
    if ((flags & 0x2E) || ((flags ^ 1) & 1))
        busy.value = 1;
    return busy;
}

/* Writes a strip of two triangles between two invisible vertices. */
static __inline__ void WriteQuad(Vertex *out, const Frame *frame, float size, unsigned int color)
{
    float x = frame->position.x;
    float y = frame->position.y;
    float z = frame->position.z;
    float side_x = frame->side.x * size;
    float side_y = frame->side.y * size;
    float side_z = frame->side.z * size;
    float front_x = frame->front.x * size;
    float front_y = frame->front.y * size;
    float front_z = frame->front.z * size;
    float x0 = x - side_x - front_x;
    float y0 = y - side_y - front_y;
    float z0 = z - side_z - front_z;
    float x1 = x - side_x + front_x;
    float y1 = y - side_y + front_y;
    float z1 = z - side_z + front_z;
    float x2 = x + side_x - front_x;
    float y2 = y + side_y - front_y;
    float z2 = z + side_z - front_z;
    float x3 = x + side_x + front_x;
    float y3 = y + side_y + front_y;
    float z3 = z + side_z + front_z;
    float zero = 0.0f;
    Vertex *first;
    Vertex *corner;

    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 49 of 989 words differ */
        WRITE_END(out, zero, zero, zero, x0, y0, z0);

        first = out + 1;
        SET_TEXTURE(first, zero, zero);
        SET_COLOR(first, color);
        SET_POSITION(first, x0, y0, z0);

        WRITE_CORNER(corner, out + 2, zero, 1.0f, color, x1, y1, z1);
        WRITE_CORNER(corner, out + 3, 1.0f, zero, color, x2, y2, z2);
        WRITE_CORNER(corner, out + 4, 1.0f, 1.0f, color, x3, y3, z3);
        WRITE_END(out + 5, 1.0f, 1.0f, zero, x3, y3, z3);
    } while (0);
}

int func_1DD3F8(Vertex *vertices, int capacity, Batch *list, const void *context)
{
    Vertex *out = vertices;
    Vertex *end = vertices + capacity;
    Batch *batch;

    for (batch = list->next; batch != list; batch = batch->next) {
        Particle *first;
        Particle *particle;
        Particle *stop;

        if (end - out < batch->count * 6) {
            batch->count = (end - out) / 6;
            if (batch->count == 0) {
                continue;
            }
        }
        first = batch->records + batch->first;
        stop = first + batch->count;
        particle = first;
        do {
            float life = particle->life - particle->rate;

            if (life < 0.0f) {
                if (particle == first) {
                    first++;
                    particle++;
                } else {
                    stop--;
                    *particle = *stop;
                }
            } else {
                float age = 1.0f - life;
                Stage *stage;
                float time;
                float size;
                float red, green, blue, alpha;
                unsigned int packed;
                unsigned int color;
                Object *object;

                particle->life = life;
                stage = particle->settings->stages + particle->stage;
                if (age > stage->end) {
                    particle->stage++;
                    stage++;
                }
                time = age - stage->start;
                packed = stage->color;
                size = stage->size + stage->growth * time;
                red = (float)(packed & 0xFF) + stage->red * time;
                green = (float)(packed >> 8 & 0xFF) + stage->green * time;
                blue = (float)(packed >> 16 & 0xFF) + stage->blue * time;
                alpha = (float)(packed >> 24 & 0xFF) + stage->alpha * time;
                color = (int)alpha << 24 | (int)blue << 16 | (int)green << 8 | (int)red;
                object = particle->object;
                if (object != 0) {
                    if (IsBusy(object->flags).value) {
                        particle->object = 0;
                    } else {
                        Frame frame;

                        func_125DE0(&frame.position.x, object, &particle->frame.position.x, 3);
                        AddPosition(&frame.position, &object->position);
                        WriteQuad(out, &frame, size, color);
                    }
                } else {
                    WriteQuad(out, &particle->frame, size, color);
                }
                out += 6;
                particle++;
            }
        } while (particle != stop);
        batch->first = first - batch->records;
        batch->count = stop - first;
    }
    return out - vertices;
}
