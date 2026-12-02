/* USA LEVEL_01:0x08CF70. Lighting setup for the display-list append and
 * model-registration callers. Reconstructed from the retail level.

 *
 * The pinned default at -quiet -O2 -G0 emitted 6172 of 6212 retail bytes.
 * Diagnostic links at 20 REL placements differed in 1536 words per body.
 * The first differing word is at +0x0 (stack frame 0x210 versus 0x200).
 * The first memset moved from +0x158 to +0x3BC; the named import order agrees.
 * Retry with a REL-qualified route for quadword callee saves, then review
 * the packet stores and the lighting group's stack layout before comparison.
 */
typedef unsigned char U8;
typedef unsigned int U32;
typedef unsigned int Quadword __attribute__((mode(TI)));

typedef struct {
    float v[3];
} Vec3;

typedef struct {
    float m[3][4];
} Mat3;

typedef struct {
    signed char direction[3];
    U8 reserved;
    U8 color[4];
} NodeLight;

typedef struct {
    Vec3 direction;
    float reserved;
    U32 color;
} DirectionalLight;

typedef struct {
    Vec3 position;
    float reserved;
    U32 color;
    float radius;
} PointLight;

typedef struct {
    Vec3 position;
    float reserved;
    U32 color;
    float radius;
    float unused;
    float radius_squared;
    float gain;
    float falloff;
} SceneLight;

typedef struct {
    U8 active;
    Vec3 direction;
    U8 color[3];
    float intensity;
} CandidateLight;

typedef struct {
    U8 count;
    U8 index[16];
    float reserved[4];
    Vec3 direction;
    float weight;
} LightGroup;

typedef struct {
    unsigned short immediate;
    U8 count;
    U8 command;
} VifCode;

extern Quadword D_00240710;
extern int D_001F62E0;
extern U32 D_001F62D4;
extern float D_001F635C, D_001F6360;
extern U8 D_001F62A0;
extern Mat3 *D_001F62EC;
extern CandidateLight D_0023F080[16];
extern SceneLight D_0023F210[];
extern void *memset(void *, int, unsigned int);
extern float sqrtf(float);
extern U32 func_1EB278(float);
extern void func_125D40(Vec3 *, Mat3 *, Vec3 *);

static __inline__ Vec3 subtract(Vec3 a, Vec3 b)
{
    Vec3 difference;
    difference.v[0] = a.v[0] - b.v[0];
    difference.v[1] = a.v[1] - b.v[1];
    difference.v[2] = a.v[2] - b.v[2];
    return difference;
}

static __inline__ float dot(Vec3 a, Vec3 b)
{
    return (a.v[0] * b.v[0] + a.v[1] * b.v[1]) + a.v[2] * b.v[2];
}

static __inline__ void write_direction(Mat3 *matrix, U32 slot, Vec3 direction)
{
    if (slot == 1) {
        matrix->m[0][1] = direction.v[0];
        matrix->m[1][1] = direction.v[1];
        matrix->m[2][1] = direction.v[2];
    } else if (slot == 0) {
        matrix->m[0][0] = direction.v[0];
        matrix->m[1][0] = direction.v[1];
        matrix->m[2][0] = direction.v[2];
    } else if (slot == 2) {
        matrix->m[0][2] = direction.v[0];
        matrix->m[1][2] = direction.v[1];
        matrix->m[2][2] = direction.v[2];
    }
}

static __inline__ void write_color(float *color, float red, float green, float blue)
{
    color[0] = red;
    color[1] = green;
    color[2] = blue;
    color[3] = 0.0f;
}

static __inline__ void set_candidate(CandidateLight *candidate, Vec3 direction, U32 color,
                                     float intensity)
{
    candidate->active = 1;
    candidate->direction = direction;
    candidate->color[0] = color;
    candidate->color[1] = color >> 8;
    candidate->color[2] = color >> 16;
    candidate->intensity = intensity;
}

U32 *func_08CF70(U32 *dst, U32 capacity, const Vec3 *position, int model,
                 U32 node_count, const NodeLight *node_lights,
                 U32 directional_count, const DirectionalLight *directional,
                 U32 point_count, const PointLight *point)
{
    VifCode *codes;
    float (*colors)[4];
    Mat3 *directions;
    U32 i, j, count, next_slot;
    Vec3 vector;
    float distance_squared, scale;
    U32 color;

    if (model == 8)
        model = 6;
    *(Quadword *)dst = D_00240710;
    dst += 4;
    *(Quadword *)dst = 0;
    codes = (VifCode *)dst;
    codes[0].command = 1;
    codes[0].immediate = 0x404;
    codes[1].immediate = 0x404;
    codes[2].immediate = 0x404;
    codes[2].command = 0x13;
    if (model == 0) {
        codes[3].immediate = 0x19;
        codes[3].count = 3;
        codes[3].command = 0x6c;
    } else {
        codes[3].immediate = 0x15;
        codes[3].command = 0x6c;
        codes[3].count = 7;
    }
    dst += 4;

    if (model == 0) {
        float *packed_light = (float *)dst;
        dst += 12;
        packed_light[0] = 0.0f;
        packed_light[1] = 0.0f;
        packed_light[2] = 0.0f;
        packed_light[3] = 1.0f;
        packed_light[4] = 0.0f;
        packed_light[5] = 0.0f;
        packed_light[6] = 0.0f;
        packed_light[7] = D_001F635C;
        color = D_001F62D4;
        for (i = 0; i < 4; i++)
            packed_light[8 + i] = (float)((color >> (8 * i)) & 0xff) / 255.0f;

        for (i = 0; i < (U32)D_001F62E0 && node_count == 0; i++) {
            const SceneLight *light = &D_0023F210[i];
            vector = subtract(light->position, *position);
            if (dot(vector, vector) < light->radius_squared) {
                packed_light[0] = light->position.v[0];
                packed_light[1] = light->position.v[1];
                packed_light[2] = light->position.v[2];
                packed_light[3] = light->gain;
                packed_light[4] = (float)(light->color & 0xff);
                packed_light[5] = (float)((light->color >> 8) & 0xff);
                packed_light[6] = (float)((light->color >> 16) & 0xff);
                node_count++;
            }
        }
        return dst;
    }

    directions = (Mat3 *)dst;
    dst += 12;
    colors = (float (*)[4])dst;
    dst += 16;
    memset(directions, 0, sizeof(*directions));
    memset(colors, 0, 4 * sizeof(*colors));
    color = D_001F62D4;
    colors[3][0] = (float)((color & 0xff) >> 1);
    colors[3][1] = (float)((color >> 9) & 0x7f);
    colors[3][2] = (float)((color >> 17) & 0x7f);
    colors[3][3] = (float)((model != 5 && color >> 25 == 0x7f) ? 0x80 : color >> 25);

    if (model == 5) {
        for (i = node_count; i < 3; i++)
            write_color(colors[i], 0.0f, 0.0f, 0.0f);
        return dst;
    }

    next_slot = node_count;
    if (model == 1) {
        count = next_slot < 3 ? next_slot : 3;
        for (i = 0; i < count; i++) {
            const NodeLight *light = &node_lights[i];
            vector.v[0] = -(float)light->direction[0] * (1.0f / 127.0f);
            vector.v[1] = -(float)light->direction[1] * (1.0f / 127.0f);
            vector.v[2] = -(float)light->direction[2] * (1.0f / 127.0f);
            write_direction(directions, i, vector);
            write_color(colors[i], light->color[0] >> 1, light->color[1] >> 1, light->color[2] >> 1);
        }
        for (i = 0; i < (U32)D_001F62E0 && next_slot < 3; i++) {
            const SceneLight *light = &D_0023F210[i];
            U32 red, green, blue;
            if (!(light->radius > 0.01f))
                continue;
            vector = subtract(light->position, *position);
            distance_squared = dot(vector, vector);
            if (!(distance_squared < light->radius_squared))
                continue;
            scale = 1.0f / (sqrtf(distance_squared) + 0.1f);
            vector = subtract(light->position, *position);
            vector.v[0] *= scale;
            vector.v[1] *= scale;
            vector.v[2] *= scale;
            scale *= light->falloff;
            if (scale > 1.0f)
                scale = 1.0f;
            scale *= 0.5f;
            color = light->color;
            red = func_1EB278((float)(color & 0xff) * scale);
            green = func_1EB278((float)((color >> 8) & 0xff) * scale);
            blue = func_1EB278((float)((color >> 16) & 0xff) * scale);
            write_direction(directions, next_slot, vector);
            write_color(colors[next_slot++], (float)red, (float)green, (float)blue);
        }
    } else {
        LightGroup groups[4];
        count = 0;
        if (model != 3 && model != 7) {
            if (directional_count > 2)
                directional_count = 2;
            for (i = 0; i < directional_count; i++) {
                set_candidate(&D_0023F080[count++], directional[i].direction,
                              directional[i].color, 1000000.0f);
            }
        }
        if (model != 4) {
            for (i = 0; i < point_count && count < 16; i++) {
                float reach = point[i].radius * 5.0f;
                vector = subtract(point[i].position, *position);
                distance_squared = dot(vector, vector);
                if (distance_squared < reach * reach) {
                    scale = sqrtf(distance_squared) + 0.1f;
                    vector = subtract(point[i].position, *position);
                    vector.v[0] /= scale;
                    vector.v[1] /= scale;
                    vector.v[2] /= scale;
                    set_candidate(&D_0023F080[count++], vector, point[i].color,
                                  point[i].radius / (scale + scale));
                }
            }
            if (model != 6 && model != 7) {
                for (i = 0; i < (U32)D_001F62E0 && count < 16; i++) {
                    const SceneLight *light = &D_0023F210[i];
                    float reach = light->radius * 5.0f;
                    if (!(light->radius > 0.1f))
                        continue;
                    vector = subtract(light->position, *position);
                    distance_squared = dot(vector, vector);
                    if (distance_squared < reach * reach) {
                        scale = sqrtf(distance_squared) + 0.1f;
                        vector = subtract(light->position, *position);
                        vector.v[0] /= scale;
                        vector.v[1] /= scale;
                        vector.v[2] /= scale;
                        set_candidate(&D_0023F080[count++], vector, light->color,
                                      light->radius / (scale + scale));
                    }
                }
            }
        }

        groups[0].count = groups[1].count = groups[2].count = groups[3].count = 0;
        for (i = 0; i < count; i++) {
            U32 best = 0;
            float strongest = 0.0f;
            CandidateLight *candidate;
            for (j = 0; j < count; j++) {
                if (D_0023F080[j].active && strongest < D_0023F080[j].intensity) {
                    strongest = D_0023F080[j].intensity;
                    best = j;
                }
            }
            candidate = &D_0023F080[best];
            if (D_001F62A0) {
                for (j = 0; j < 3; j++) {
                    LightGroup *group = &groups[j];
                    if (group->count && dot(candidate->direction, group->direction) > D_001F6360) {
                        U32 member;
                        float weight = 0.0f;
                        group->index[group->count++] = best;
                        memset(&vector, 0, sizeof(vector));
                        for (member = 0; member < group->count; member++) {
                            const CandidateLight *other = &D_0023F080[group->index[member]];
                            weight += other->intensity;
                            vector.v[0] += other->direction.v[0] * other->intensity;
                            vector.v[1] += other->direction.v[1] * other->intensity;
                            vector.v[2] += other->direction.v[2] * other->intensity;
                        }
                        vector.v[0] /= weight;
                        vector.v[1] /= weight;
                        vector.v[2] /= weight;
                        candidate->active = 0;
                        group->direction = vector;
                        break;
                    }
                }
                if (j < 3)
                    continue;
            }
            for (j = node_count; j < 3; j++) {
                if (!groups[j].count) {
                    groups[j].index[0] = best;
                    groups[j].count = 1;
                    groups[j].direction = candidate->direction;
                    candidate->active = 0;
                    break;
                }
            }
        }

        for (i = node_count; i < 3; i++) {
            LightGroup *group = &groups[i];
            float red = 0.0f, green = 0.0f, blue = 0.0f;
            U32 r, g, b;
            if (!group->count)
                continue;
            next_slot++;
            for (j = 0; j < group->count; j++) {
                const CandidateLight *member = &D_0023F080[group->index[j]];
                scale = member->intensity;
                if (scale > 1.0f)
                    scale = 1.0f;
                red += member->color[0] * scale;
                green += member->color[1] * scale;
                blue += member->color[2] * scale;
            }
            if (red > 255.0f)
                red = 255.0f;
            if (green > 255.0f)
                green = 255.0f;
            if (blue > 255.0f)
                blue = 255.0f;
            r = func_1EB278(red);
            g = func_1EB278(green);
            b = func_1EB278(blue);
            group->count = 0;
            if (D_001F62EC) {
                func_125D40(&vector, D_001F62EC, &group->direction);
                write_direction(directions, i, vector);
            } else {
                write_direction(directions, i, group->direction);
            }
            write_color(colors[i], (float)r, (float)g, (float)b);
        }
    }
    vector.v[0] = vector.v[1] = vector.v[2] = 0.0f;
    for (i = next_slot; i < 3; i++) {
        write_direction(directions, i, vector);
        write_color(colors[i], 0.0f, 0.0f, 0.0f);
    }
    return dst;
}
