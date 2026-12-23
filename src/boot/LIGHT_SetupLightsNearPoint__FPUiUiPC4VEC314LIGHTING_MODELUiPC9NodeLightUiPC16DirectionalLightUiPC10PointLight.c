/* RAC5 role
 * Symbol: LIGHT_SetupLightsNearPoint__FPUiUiPC4VEC314LIGHTING_MODELUiPC9NodeLightUiPC16DirectionalLightUiPC10PointLight
 * Name: LIGHT_SetupLightsNearPoint
 * Kind: recovered
 * Subsystem: Graphics / Lighting
 * Confidence: high
 * Behavior: Writes the lighting block of a display list for one position and
 *   returns the end of the block. Model 5 writes the ambient color only. Model
 *   0 writes one nearby dynamic light and the ambient color as fractions.
 *   Model 1 writes up to three node lights and fills the free places with
 *   dynamic lights in range. The other models collect up to 16 directional,
 *   point and dynamic lights, take the strongest first, join lights whose
 *   directions are close to each other, and write the direction and summed
 *   color of at most three groups. Unused places are cleared.
 * Evidence: The boot symbol table names this address, and the smaller
 *   overload appends the result to the current display list. The globals
 *   g_LIGHT_Ambient, G_nDynamicPointLights and g_DynamicPointLights are named
 *   in the same table. Light colors are clamped to 255 and halved intensities
 *   use the light radius and the distance to the position.
 * Scope: SCUS_976.15, BOOT 0x01E87120, one placement
 */

/* USA boot 0x01E87120, 6212 bytes. */
typedef unsigned int Quadword __attribute__((mode(TI)));

typedef struct {
    float x, y, z;
} Vec3;

/* Three light directions, one per column. */
typedef struct {
    float m[3][4];
} LightMatrix;

typedef struct {
    float r, g, b, a;
} LightColor;

typedef struct {
    signed char x, y, z;
    unsigned char pad3;
    unsigned char color[4];
} NodeLight;

typedef struct {
    Vec3 direction;
    float pad0c;
    unsigned int color;
} DirectionalLight;

typedef struct {
    Vec3 position;
    float pad0c;
    unsigned int color;
    float radius;
} PointLight;

typedef struct {
    Vec3 position;            /* 0x00 */
    float pad0c;
    unsigned int color;       /* 0x10 */
    float radius;             /* 0x14 */
    float pad18;
    float radius_squared;     /* 0x1C */
    float gain;               /* 0x20 */
    float falloff;            /* 0x24 */
} DynamicPointLight;

/* One light that may reach the position. */
typedef struct {
    unsigned char active;     /* 0x00 */
    Vec3 direction;           /* 0x04 */
    unsigned char color[3];   /* 0x10 */
    float intensity;          /* 0x14 */
} LightCandidate;

/* Candidates that share one hardware light. */
typedef struct {
    unsigned char count;      /* 0x00 */
    unsigned char index[32];  /* 0x01 */
    Vec3 direction;           /* 0x24 */
    float pad30;
} LightGroup;

typedef struct {
    unsigned int immediate : 16;
    unsigned int count : 8;
    unsigned int command : 8;
} VifCode;

typedef struct {
    unsigned int color;
} AmbientLight;

extern Quadword g_LIGHTcntTag;
extern AmbientLight g_LIGHT_Ambient;
extern unsigned int G_nDynamicPointLights;
extern DynamicPointLight g_DynamicPointLights[];
extern void *g_pLightTransform;
extern float g_LIGHT_MeshScaleValue;
extern float D_01EF58C0;               /* cosine above which two lights share a group */
extern unsigned char D_01EF5850;       /* grouping enabled */
extern LightCandidate D_01F79240[16];

extern void *memset(void *, int, unsigned int);
extern float sqrtf(float);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(Vec3 *, const void *, const Vec3 *);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Half(unsigned int value)
{
    return (float)(value >> 1);
}

static __inline__ void CopyVector(Vec3 *to, const Vec3 *from)
{
    *to = *from;
}

/* Writes one dynamic light for the model without a direction matrix and counts it. */
#define PACK_POINT_LIGHT(out, light, counter)                 \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it the code is 32 bytes longer */ \
        (out)[0] = (light)->position.x;                       \
        (out)[1] = (light)->position.y;                       \
        (out)[2] = (light)->position.z;                       \
        (out)[3] = (light)->gain;                             \
        (out)[4] = (float)((light)->color & 0xFF);            \
        (out)[5] = (float)(((light)->color >> 8) & 0xFF);     \
        (out)[6] = (float)(((light)->color >> 16) & 0xFF);    \
        (counter)++;                                          \
    } while (0)

unsigned int *LIGHT_SetupLightsNearPoint__FPUiUiPC4VEC314LIGHTING_MODELUiPC9NodeLightUiPC16DirectionalLightUiPC10PointLight(
    unsigned int *dst, unsigned int capacity, const Vec3 *position, int model,
    unsigned int node_count, const NodeLight *node_lights,
    unsigned int directional_count, const DirectionalLight *directional_lights,
    unsigned int point_count, const PointLight *point_lights)
{
/* Writes a light direction into one column of the direction matrix. */
#define SET_DIRECTION(matrix, slot, vec)     \
    switch (slot) {                          \
    case 0:                                  \
        (matrix)->m[0][0] = (vec).x;         \
        (matrix)->m[1][0] = (vec).y;         \
        (matrix)->m[2][0] = (vec).z;         \
        break;                               \
    case 1:                                  \
        (matrix)->m[0][1] = (vec).x;         \
        (matrix)->m[1][1] = (vec).y;         \
        (matrix)->m[2][1] = (vec).z;         \
        break;                               \
    case 2:                                  \
        (matrix)->m[0][2] = (vec).x;         \
        (matrix)->m[1][2] = (vec).y;         \
        (matrix)->m[2][2] = (vec).z;         \
        break;                               \
    }

    unsigned int *packet = dst;
    VifCode *code;
    unsigned int candidates = 0;
    unsigned int used;
    LightMatrix *directions;
    float *packed;
    LightColor *colors;
    Vec3 vector;
    

    if (model == 8)
        model = 6;

    *(Quadword *)packet = g_LIGHTcntTag;
    packet += 4;
    *(Quadword *)packet = 0;
    code = (VifCode *)packet;
    code->immediate = 0x404;
    code->count = 0;
    code->command = 0x01;
    code++;
    code->immediate = 0x404;
    code->count = 0;
    code->command = 0x00;
    code++;
    code->immediate = 0x404;
    code->count = 0;
    code->command = 0x13;
    code++;
    used = node_count;
    if (model == 0) {
        code->immediate = 0x19;
        code->count = 3;
        code->command = 0x6C;
    } else {
        code->immediate = 0x15;
        code->count = 7;
        code->command = 0x6C;
    }
    packet += 4;

    directions = 0;
    packed = 0;
    colors = 0;
    if (model == 0) {
        packed = (float *)packet;
        packet += 12;
    } else {
        directions = (LightMatrix *)packet;
        packet += 12;
        memset(directions, 0, sizeof(*directions));
        colors = (LightColor *)packet;
        packet += 16;
        memset(colors, 0, 4 * sizeof(*colors));
    }

    if (model == 5) {
        unsigned int i;

        colors[3].r = (float)((g_LIGHT_Ambient.color & 0xFF) >> 1);
        colors[3].g = (float)(((g_LIGHT_Ambient.color >> 8) & 0xFF) >> 1);
        colors[3].b = (float)(((g_LIGHT_Ambient.color >> 16) & 0xFF) >> 1);
        colors[3].a = (float)(((g_LIGHT_Ambient.color >> 24) & 0xFF) >> 1);
        for (i = node_count; i < 3; i++) {
            colors[i].r = 0.0f;
            colors[i].g = 0.0f;
            colors[i].b = 0.0f;
            colors[i].a = 0.0f;
        }
        return packet;
    } else if (model == 0) {
        unsigned int i;

        packed[0] = 0.0f;
        packed[1] = 0.0f;
        packed[2] = 0.0f;
        packed[3] = 1.0f;
        packed[4] = 0.0f;
        packed[5] = 0.0f;
        packed[6] = 0.0f;
        packed[7] = g_LIGHT_MeshScaleValue;
        packed[8] = (float)(g_LIGHT_Ambient.color & 0xFF) / 255.0f;
        packed[9] = (float)((g_LIGHT_Ambient.color >> 8) & 0xFF) / 255.0f;
        packed[10] = (float)((g_LIGHT_Ambient.color >> 16) & 0xFF) / 255.0f;
        packed[11] = (float)((g_LIGHT_Ambient.color >> 24) & 0xFF) / 255.0f;
        for (i = 0; i < G_nDynamicPointLights && used == 0; i++) {
            const DynamicPointLight *light = &g_DynamicPointLights[i];
            float dx = light->position.x - position->x;
            float dy = light->position.y - position->y;
            float dz = light->position.z - position->z;

            if (dx * dx + dy * dy + dz * dz < light->radius_squared) {
                PACK_POINT_LIGHT(packed, light, used);
            }
        }
    } else if (model == 1) {
        int alpha;
        unsigned int count;
        unsigned int i;

        colors[3].r = (float)((g_LIGHT_Ambient.color & 0xFF) >> 1);
        colors[3].g = (float)(((g_LIGHT_Ambient.color >> 8) & 0xFF) >> 1);
        colors[3].b = (float)(((g_LIGHT_Ambient.color >> 16) & 0xFF) >> 1);
        alpha = ((g_LIGHT_Ambient.color >> 24) & 0xFF) >> 1;
        alpha = alpha == 0x7F ? 0x80 : alpha;
        colors[3].a = (float)alpha;
        count = node_count > 3 ? 3 : node_count;
        for (i = 0; i < count; i++) {
            const NodeLight *light = &node_lights[i];

            vector.x = (float)-light->x * (1.0f / 127.0f);
            vector.y = (float)-light->y * (1.0f / 127.0f);
            vector.z = (float)-light->z * (1.0f / 127.0f);
            SET_DIRECTION(directions, i, vector);
            colors[i].r = Half(light->color[0]);
            colors[i].g = Half(light->color[1]);
            colors[i].b = Half(light->color[2]);
            colors[i].a = 0.0f;
        }
        if (used < 3) {
            unsigned int i;

            for (i = 0; i < G_nDynamicPointLights; i++) {
                if (g_DynamicPointLights[i].radius > 0.01f) {
                    const DynamicPointLight *light = &g_DynamicPointLights[i];
                    float dx = light->position.x - position->x;
                    float dy = light->position.y - position->y;
                    float dz = light->position.z - position->z;
                    float distance_squared = dx * dx + dy * dy + dz * dz;

                    if (distance_squared < light->radius_squared) {
                        float scale = 1.0f / (Sqrt(distance_squared) + 0.1f);
                        float strength;
                        unsigned int r, g, b;
                        LightColor *out;

                        vector.x = (light->position.x - position->x) * scale;
                        vector.y = (light->position.y - position->y) * scale;
                        vector.z = (light->position.z - position->z) * scale;
                        strength = light->falloff * scale;
                        if (strength > 1.0f)
                            strength = 1.0f;
                        strength *= 0.5f;
                        r = (unsigned int)((float)(light->color & 0xFF) * strength);
                        g = (unsigned int)((float)((light->color >> 8) & 0xFF) * strength);
                        b = (unsigned int)((float)((light->color >> 16) & 0xFF) * strength);
                        out = &colors[used];
                        SET_DIRECTION(directions, used, vector);
                        out->r = (float)r;
                        out->g = (float)g;
                        out->b = (float)b;
                        out->a = 0.0f;
                        used++;
                        if (used >= 3)
                            break;
                    }
                }
            }
        }
    } else {
        LightGroup groups[4];
        unsigned int max_groups = 3;
        int r, g, b, a;
        unsigned int slot;
        unsigned int i;

        r = (g_LIGHT_Ambient.color & 0xFF) >> 1;
        g = ((g_LIGHT_Ambient.color >> 8) & 0xFF) >> 1;
        b = ((g_LIGHT_Ambient.color >> 16) & 0xFF) >> 1;
        a = ((g_LIGHT_Ambient.color >> 24) & 0xFF) >> 1;
        a = a == 0x7F ? 0x80 : a;
        colors[3].r = (float)r;
        colors[3].g = (float)g;
        colors[3].b = (float)b;
        colors[3].a = (float)a;

        if (model != 3 && model != 7) {
            unsigned int count = directional_count;
            unsigned int i;

            if (count > 2)
                count = 2;
            for (i = 0; i < count; i++) {
                D_01F79240[candidates].active = 1;
                D_01F79240[candidates].direction.x = directional_lights[i].direction.x;
                D_01F79240[candidates].direction.y = directional_lights[i].direction.y;
                D_01F79240[candidates].direction.z = directional_lights[i].direction.z;
                D_01F79240[candidates].intensity = 1000000.0f;
                D_01F79240[candidates].color[0] = directional_lights[i].color;
                D_01F79240[candidates].color[1] = directional_lights[i].color >> 8;
                D_01F79240[candidates].color[2] = directional_lights[i].color >> 16;
                candidates++;
                if (candidates >= 16)
                    break;
            }
        }
        if (model != 4 && candidates < 16) {
            unsigned int i;

            for (i = 0; i < point_count; i++) {
                const PointLight *light = &point_lights[i];
                float dx = light->position.x - position->x;
                float dy = light->position.y - position->y;
                float dz = light->position.z - position->z;
                float distance_squared = dx * dx + dy * dy + dz * dz;
                float reach = light->radius * 5.0f;

                if (distance_squared < reach * reach) {
                    float distance = Sqrt(distance_squared) + 0.1f;
                    float intensity;

                    vector.x = (light->position.x - position->x) / distance;
                    vector.y = (light->position.y - position->y) / distance;
                    vector.z = (light->position.z - position->z) / distance;
                    intensity = light->radius / (distance + distance);
                    D_01F79240[candidates].active = 1;
                    CopyVector(&D_01F79240[candidates].direction, &vector);
                    D_01F79240[candidates].intensity = intensity;
                    D_01F79240[candidates].color[0] = light->color;
                    D_01F79240[candidates].color[1] = light->color >> 8;
                    D_01F79240[candidates].color[2] = light->color >> 16;
                    candidates++;
                    if (candidates >= 16)
                        break;
                }
                if (candidates >= 16)
                    break;
            }
            if (candidates < 16 && model != 6 && model != 7) {
                unsigned int i;

                for (i = 0; i < G_nDynamicPointLights; i++) {
                    if (g_DynamicPointLights[i].radius > 0.1f) {
                        const DynamicPointLight *light = &g_DynamicPointLights[i];
                        float dx = light->position.x - position->x;
                        float dy = light->position.y - position->y;
                        float dz = light->position.z - position->z;
                        float distance_squared = dx * dx + dy * dy + dz * dz;
                        float reach = light->radius * 5.0f;

                        if (distance_squared < reach * reach) {
                            float distance = Sqrt(distance_squared) + 0.1f;

                            vector.x = (light->position.x - position->x) / distance;
                            vector.y = (light->position.y - position->y) / distance;
                            vector.z = (light->position.z - position->z) / distance;
                            D_01F79240[candidates].active = 1;
                            CopyVector(&D_01F79240[candidates].direction, &vector);
                            D_01F79240[candidates].intensity = light->radius / (distance + distance);
                            D_01F79240[candidates].color[0] = light->color;
                            D_01F79240[candidates].color[1] = light->color >> 8;
                            D_01F79240[candidates].color[2] = light->color >> 16;
                            candidates++;
                            if (candidates >= 16)
                                break;
                        }
                    }
                }
            }
        }

        groups[0].count = 0;
        groups[1].count = 0;
        groups[2].count = 0;
        groups[3].count = 0;
        for (i = 0; i < candidates; i++) {
            unsigned int best = 0;
            float strongest = 0.0f;
            int merged; 
            unsigned int j;

            for (j = 0; j < candidates; j++) {
                if (D_01F79240[j].active && D_01F79240[j].intensity > strongest) {
                    strongest = D_01F79240[j].intensity;
                    best = j;
                }
            }
            merged = 0;
            if (D_01EF5850) {
                unsigned int j;

                for (j = 0; j < max_groups; j++) {
                    if (groups[j].count) {
                        float dot = D_01F79240[best].direction.x * groups[j].direction.x
                                  + D_01F79240[best].direction.y * groups[j].direction.y
                                  + D_01F79240[best].direction.z * groups[j].direction.z;

                        if (dot > D_01EF58C0) {
                            float total;
                            unsigned int k;

                            groups[j].index[groups[j].count] = best;
                            groups[j].count++;
                            memset(&vector, 0, sizeof(vector));
                            total = 0.0f;
                            for (k = 0; k < groups[j].count; k++) {
                                total += D_01F79240[groups[j].index[k]].intensity;
                                vector.x += D_01F79240[groups[j].index[k]].direction.x * D_01F79240[groups[j].index[k]].intensity;
                                vector.y += D_01F79240[groups[j].index[k]].direction.y * D_01F79240[groups[j].index[k]].intensity;
                                vector.z += D_01F79240[groups[j].index[k]].direction.z * D_01F79240[groups[j].index[k]].intensity;
                            }
                            vector.x /= total;
                            vector.y /= total;
                            vector.z /= total;
                            D_01F79240[best].active = 0;
                            CopyVector(&groups[j].direction, &vector);
                            merged = 1;
                            break;
                        }
                    }
                }
            }
            if (!merged) {
                unsigned int j;

                for (j = node_count; j < max_groups; j++) {
                    LightGroup *group = &groups[j];

                    if (group->count == 0) {
                        const Vec3 *direction = &D_01F79240[best].direction;

                        groups[j].index[group->count] = best;
                        group->count++;
                        group->direction = *direction;
                        D_01F79240[best].active = 0;
                        break;
                    }
                }
            }
        }
        for (slot = node_count; slot < max_groups; slot++) {
            if (groups[slot].count) {
                LightColor *out;
                float red = 0.0f;
                float green = 0.0f;
                float blue = 0.0f;
                unsigned int r, g, b;
                unsigned int j;

                used++;
                for (j = 0; j < groups[slot].count; j++) {
                    float intensity = D_01F79240[groups[slot].index[j]].intensity;

                    if (intensity > 1.0f)
                        intensity = 1.0f;
                    red += (float)D_01F79240[groups[slot].index[j]].color[0] * intensity;
                    green += (float)D_01F79240[groups[slot].index[j]].color[1] * intensity;
                    blue += (float)D_01F79240[groups[slot].index[j]].color[2] * intensity;
                }
                if (red > 255.0f)
                    red = 255.0f;
                if (green > 255.0f)
                    green = 255.0f;
                if (blue > 255.0f)
                    blue = 255.0f;
                r = (unsigned int)red;
                g = (unsigned int)green;
                b = (unsigned int)blue;
                out = &colors[slot];
                groups[slot].count = 0;
                if (g_pLightTransform) {
                    VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&vector, g_pLightTransform, &groups[slot].direction);
                    SET_DIRECTION(directions, slot, vector);
                } else {
                    SET_DIRECTION(directions, slot, groups[slot].direction);
                }
                out->r = (float)r;
                out->g = (float)g;
                out->b = (float)b;
                out->a = 0.0f;
            }
        }
    }

    if (model != 0) {
        unsigned int i;

        for (i = used; i < 3; i++) {
            switch (i) {
            case 0:
                directions->m[0][0] = 0.0f;
                directions->m[1][0] = 0.0f;
                directions->m[2][0] = 0.0f;
                break;
            case 1:
                directions->m[0][1] = 0.0f;
                directions->m[1][1] = 0.0f;
                directions->m[2][1] = 0.0f;
                break;
            case 2:
                directions->m[0][2] = 0.0f;
                directions->m[1][2] = 0.0f;
                directions->m[2][2] = 0.0f;
                break;
            }
            colors[i].r = 0.0f;
            colors[i].g = 0.0f;
            colors[i].b = 0.0f;
            colors[i].a = 0.0f;
        }
    }
    return packet;
}
