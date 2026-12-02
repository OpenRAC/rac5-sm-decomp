/*
 * USA LEVEL_01.REL 0x164788 through 0x1649EC (exclusive).
 * Pinned -O2 -G0 isolated link: 596 of 612 bytes by size,
 * 139 differing words, first differing word at +0x8.
 * Map the local matrix/vector helper and the scale/data references across
 * modules before comparing switch and phase-transition lowering.
 */
/* Advances a four-phase envelope and emits two scaled records while active. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct Matrix4 Matrix4;

typedef struct {
    Matrix4 *matrix;
    unsigned int color;
    float rise;
    float fall;
    float level;
    float peak;
    float high_duration;
    float low_duration;
    float rate_scale;
    float elapsed;
    int phase;
    float size;
} Envelope;

extern const Vec3 D_0021FCF8;
extern unsigned int D_001F6474;
extern unsigned int D_00207554, D_00207558;

/* Transforms a three-component position by a 4x4 matrix. */
extern void func_125E78(Vec3 *, const Matrix4 *, const Vec3 *);
extern void func_08CD10(Vec3 *, unsigned int, float);
extern void func_09B350(Vec3 *, unsigned int, int, int, float, float);

void func_164788(Envelope *env)
{
    float scale;
    Vec3 position;
    unsigned int color;
    unsigned int alpha;

    if (env->phase == 1) {
        env->elapsed += 1.0f;
        if (env->elapsed >= env->high_duration) {
            env->elapsed = 0.0f;
            env->phase = 2;
        }
    } else if (env->phase == 0) {
        env->level += env->rise;
        if (env->level >= env->peak) {
            env->phase = 1;
            env->level = env->peak;
            env->elapsed = 0.0f;
        }
    } else if (env->phase == 2) {
        env->level -= env->fall;
        if (env->level <= 0.0f) {
            env->elapsed = 0.0f;
            env->phase = 3;
            env->level = 0.0f;
        }
    } else if (env->phase == 3) {
        env->elapsed += 1.0f;
        if (env->elapsed >= env->low_duration) {
            scale = 1.0f / env->rate_scale;
            env->phase = 0;
            env->elapsed = 0.0f;
            env->rise *= env->rate_scale;
            env->fall *= env->rate_scale;
            env->high_duration *= scale;
            env->low_duration *= scale;
        }
    }

    if (env->level > 0.01f) {
        func_125E78(&position, env->matrix, &D_0021FCF8);
        func_08CD10(&position, env->color, env->level);
        color = env->color;
        alpha = (unsigned char)(color >> 24);
        D_001F6474 = ~0u;
        color = (color & 0xffffff) | ((unsigned int)(int)((float)alpha * env->level / env->peak) << 24);
        func_09B350(&position, D_00207554, color, 0, env->size, env->size);
        func_09B350(&position, D_00207558, color, 0, env->size * 0.5f, env->size * 0.5f);
    }
}
