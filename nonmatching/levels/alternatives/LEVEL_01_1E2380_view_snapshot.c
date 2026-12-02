/*
 * Snapshot the view context for particle projection and vertex emission.
 * The pinned link produces 1488 of 1464 bytes, first differing at +0x0.
 * The view-field attempt measures closer.
 */
typedef struct {
    unsigned char reserved_00[4];
    float near_depth;
    float step;
    float elapsed;
} ParticleTiming;

typedef struct {
    float life;
    float position[3];
    const ParticleTiming *timing;
} Particle;

typedef struct ParticleBatch ParticleBatch;
struct ParticleBatch {
    ParticleBatch *previous;
    ParticleBatch *next;
    Particle *records;
    unsigned short first;
    unsigned short count;
};

typedef struct {
    float matrix[4][4];
    unsigned char reserved_40[0x30];
    float target[3];
    unsigned char reserved_7c[0x44];
    float center[3];
    float limit[2];
    float scale[2];
} View;

typedef struct {
    const View *view;
    unsigned short s;
    unsigned short t;
} DrawContext;

typedef struct {
    float texture[4];
    float color[4];
    float position[4];
} Vertex;

static __inline__ void write_vertex(Vertex *out, int x, int y, int z)
{
    out->position[0] = x;
    out->position[1] = y;
    out->position[2] = z;
    out->position[3] = 1.0f;
    out->color[0] = 128.0f;
    out->color[1] = 128.0f;
    out->color[2] = 128.0f;
    out->color[3] = 128.0f;
}

int func_1E2380(Vertex *output, int capacity, ParticleBatch *head,
                const DrawContext *context)
{
    Vertex *out = output;
    Vertex *end = output + capacity;
    const View view = *context->view;
    unsigned int s = context->s;
    unsigned int t = context->t;
    ParticleBatch *batch;

    for (batch = head->next; batch != head; batch = batch->next) {
        Particle *start;
        Particle *particle;
        Particle *stop;

        if (end - out < 2 * batch->count) {
            batch->count = (end - out) / 2;
            if (batch->count == 0)
                continue;
        }

        start = batch->records + batch->first;
        particle = start;
        stop = start + batch->count;

        do {
            const ParticleTiming *timing = particle->timing;
            float life = particle->life - timing->elapsed;

            if (life < 0.0f) {
                --stop;
                *particle = *stop;
            } else {
                float x = particle->position[0];
                float y = particle->position[1];
                float z = particle->position[2];
                float dx = view.target[0] - x;
                float dy = view.target[1] - y;
                float dz = view.target[2] - z;
                float distance2;
                float depth;
                float px;
                float py;
                float pz;

                particle->life = life;
                distance2 = dx * dx + dy * dy + dz * dz;
                if (distance2 > 2.384185791015625e-7f) {
                    float factor = timing->step * (1.0f / __builtin_sqrtf(distance2));

                    x += dx * factor;
                    y += dy * factor;
                    z += dz * factor;
                }

                depth = (x * view.matrix[0][3] + y * view.matrix[1][3]
                         + z * view.matrix[2][3]) + view.matrix[3][3];
                px = (x * view.matrix[0][0] + y * view.matrix[1][0]
                      + z * view.matrix[2][0]) + view.matrix[3][0];
                py = (x * view.matrix[0][1] + y * view.matrix[1][1]
                      + z * view.matrix[2][1]) + view.matrix[3][1];
                pz = (x * view.matrix[0][2] + y * view.matrix[1][2]
                      + z * view.matrix[2][2]) + view.matrix[3][2];

                if (!(depth < timing->near_depth)) {
                    float inverse = 1.0f / depth;
                    float size = timing->near_depth * inverse;
                    float half_width = view.scale[0] * size;
                    float half_height = view.scale[1] * size;
                    float center_x;
                    float center_y;
                    int left;
                    int bottom;
                    int right;
                    int top;
                    int screen_z;

                    px *= inverse;
                    py *= inverse;
                    pz *= inverse;
                    center_x = view.center[0] + px;
                    center_y = view.center[1] + py;
                    left = (int)(center_x - half_width);
                    bottom = (int)(center_y - half_height);
                    right = (int)(center_x + half_width);
                    top = (int)(center_y + half_height);
                    screen_z = (int)(view.center[2] + pz);

                    if (!(view.limit[0] < __builtin_fabsf(px) - half_width)
                        && !(view.limit[1] < __builtin_fabsf(py) - half_height)) {
                        out[0].texture[0] = 0.0f;
                        out[0].texture[1] = 0.0f;
                        write_vertex(&out[0], left, bottom, screen_z);
                        out[1].texture[0] = (float)s;
                        out[1].texture[1] = (float)t;
                        write_vertex(&out[1], right, top, screen_z);
                        out[1].texture[2] = 1.0f;
                        out += 2;
                    }
                }
                ++particle;
            }
        } while (particle != stop);

        batch->count = stop - start;
    }
    return out - output;
}
