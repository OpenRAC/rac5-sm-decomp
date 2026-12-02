/*
 * Advance retained particles and write visible textured vertex pairs.
 * The division-padding profile produces 2540 of 2564 bytes, first
 * differing at +0x4. Reopen with the projection temporary lifetimes and
 * the split between culled and emitted records verified.
 */
typedef struct {
    float m[4][4];
} Matrix;

typedef struct {
    Matrix projection;
    unsigned char reserved_40[0x80];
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
    unsigned char reserved_00[0x44];
    float alpha_linear;
    float alpha_quadratic;
    float alpha_cubic;
    float red_base;
    float red_linear;
    float green_base;
    float green_linear;
    float blue_base;
    float blue_linear;
} ColorCurve;

typedef struct {
    float life;
    float decay;
    float position[3];
    float velocity[3];
    float size;
    unsigned int uv;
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
    ParticleBatch sentinel;
    unsigned char reserved_10[4];
    const ColorCurve *color;
    float center[3];
    float acceleration;
    float velocity_scale;
    const Matrix *transform;
} DrawBatch;

typedef struct {
    float texture[4];
    float color[4];
    float position[4];
} Vertex;

extern void func_0EA3E0(Matrix *out, const Matrix *transform, const Matrix *projection);

static __inline__ float project(const Matrix *m, const float *p, int column)
{
    return (p[0] * m->m[0][column] + p[1] * m->m[1][column]
           + p[2] * m->m[2][column]) + m->m[3][column];
}

static __inline__ unsigned int particle_color(const ColorCurve *curve, float life)
{
    float life2 = life * life;
    int alpha = (int)((curve->alpha_linear * life + curve->alpha_quadratic * life2)
                     + curve->alpha_cubic * (life2 * life));
    int red = (int)(curve->red_base + life * curve->red_linear);
    int green = (int)(curve->green_base + life * curve->green_linear);
    int blue = (int)(curve->blue_base + life * curve->blue_linear);

    if (alpha > 254)
        alpha = 255;
    return ((unsigned int)alpha << 24) | ((unsigned int)blue << 16)
         | ((unsigned int)green << 8) | (unsigned int)red;
}

static __inline__ void write_vertex(Vertex *out, unsigned int uv, unsigned int color,
                                     int x, int y, int z)
{
    out->texture[0] = (float)(uv & 0xFFFFu);
    out->texture[1] = (float)(uv >> 16);
    out->color[0] = (float)(color & 0xFFu) * 0.5f;
    out->color[1] = (float)((color >> 8) & 0xFFu) * 0.5f;
    out->color[2] = (float)((color >> 16) & 0xFFu) * 0.5f;
    out->color[3] = (float)(color >> 24) * 0.5f;
    out->position[0] = x;
    out->position[1] = y;
    out->position[2] = z;
    out->position[3] = 1.0f;
}

int func_128AA8(Vertex *output, int capacity, DrawBatch *group, const DrawContext *context)
{
    Vertex *out = output;
    Vertex *end = output + capacity;
    ParticleBatch *head = &group->sentinel;
    ParticleBatch *batch;
    Matrix projection;
    unsigned int s = context->s;
    unsigned int t = context->t;
    unsigned int uv_mask = s | (s >> 1) | (t << 16) | (t << 15);
    ColorCurve color = *group->color;
    float origin[3] = {group->center[0], group->center[1], group->center[2]};
    float acceleration = -group->acceleration;
    float damping = group->velocity_scale;
    float center_x = context->view->center[0];
    float center_y = context->view->center[1];
    float center_z = context->view->center[2];
    float limit_x = context->view->limit[0];
    float limit_y = context->view->limit[1];
    float scale_x = context->view->scale[0];
    float scale_y = context->view->scale[1];

    func_0EA3E0(&projection, group->transform, &context->view->projection);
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
            float life = particle->life;

            if (life < 0.0f) {
                --stop;
                *particle = *stop;
            } else {
                float dx = particle->position[0] - origin[0];
                float dy = particle->position[1] - origin[1];
                float dz = particle->position[2] - origin[2];
                float distance2 = dx * dx + dy * dy + dz * dz;
                float vx = particle->velocity[0];
                float vy = particle->velocity[1];
                float vz = particle->velocity[2];
                float depth;
                float x;
                float y;
                float z;
                float radius;

                particle->life = life - particle->decay;
                if (distance2 > 2.384185791015625e-7f) {
                    float force = acceleration * (1.0f / __builtin_sqrtf(distance2));

                    vx += dx * force;
                    vy += dy * force;
                    vz += dz * force;
                }
                particle->position[0] += vx;
                particle->position[1] += vy;
                particle->position[2] += vz;
                particle->velocity[0] = vx * damping;
                particle->velocity[1] = vy * damping;
                particle->velocity[2] = vz * damping;

                radius = particle->size;
                depth = project(&projection, particle->position, 3);
                x = project(&projection, particle->position, 0);
                y = project(&projection, particle->position, 1);
                z = project(&projection, particle->position, 2);
                if (!(depth < radius)) {
                    float inverse = 1.0f / depth;
                    float projected_radius = radius * inverse;
                    float half_width = scale_x * projected_radius;
                    float half_height = scale_y * projected_radius;
                    int left;
                    int bottom;
                    int right;
                    int top;
                    int screen_z;

                    x *= inverse;
                    y *= inverse;
                    left = (int)((center_x + x) - half_width);
                    bottom = (int)((center_y + y) - half_height);
                    right = (int)((center_x + x) + half_width);
                    top = (int)((center_y + y) + half_height);
                    screen_z = (int)(center_z + z * inverse);

                    if (!(limit_x < __builtin_fabsf(x) - half_width)
                        && !(limit_y < __builtin_fabsf(y) - half_height)) {
                        unsigned int rgba = particle_color(&color, life);

                        write_vertex(&out[0], particle->uv & uv_mask, rgba, left, bottom, screen_z);
                        write_vertex(&out[1], (particle->uv >> 2) & uv_mask, rgba, right, top, screen_z);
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
