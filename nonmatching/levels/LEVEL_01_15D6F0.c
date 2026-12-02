/*
 * USA LEVEL_01.REL 0x15D6F0 through 0x15D9D0 (exclusive).
 * Pinned -O2 -G0 isolated link: 684 of 736 bytes by size,
 * 181 differing words, first differing word at +0x0.
 * Trace the descriptor dispatch and compare the retained sphere
 * initialization and collision position copy with accepted 1CDDB8.
 */
/* Rotates active fragments and advances them until their bounce or settling ends. */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, position;
} Matrix4;

typedef struct {
    Vec4 right, up, forward;
} Matrix3;

typedef struct Part Part;
typedef struct {
    Part *parts[8];
    Vec4 velocity[8];
    Vec4 axis[8];
    float threshold[8];
    unsigned char flags[8];
    unsigned int count;
} FragmentState;

struct Part {
    Matrix4 matrix;
    unsigned char gap_40[0x14];
    FragmentState *state;
};

extern void func_124090(void *, float *, float);
extern void func_1259F0(Matrix4 *, const Matrix4 *, const Matrix3 *);
extern int func_013F00(Vec4 *, Vec4 *, int, int, float);
extern void *memset(void *, int, unsigned int);
extern int rand(void);

void func_15D6F0(Part *parent)
{
    FragmentState *state = parent->state;
    unsigned int i;

    for (i = 0; i < state->count; ++i) {
        unsigned char flags = state->flags[i];
        Part *part;
        Matrix3 rotation;
        float old_y;

        if (!(flags & 2))
            continue;
        part = state->parts[i];
        old_y = part->matrix.forward.y;
        func_124090(&rotation, &state->axis[i].x, 0.41887906193733215f);
        func_1259F0(&part->matrix, &part->matrix, &rotation);
        if (flags & 8) {
            float new_y = part->matrix.forward.y;
            float threshold = state->threshold[i];
            if ((threshold <= new_y && old_y < threshold) ||
                (new_y <= threshold && threshold < old_y))
                state->flags[i] = 0;
        } else {
            Vec4 position;
            Vec4 sphere;
            int hit;
            memset(&sphere, 0, sizeof(sphere));
            sphere.x = part->matrix.position.x;
            sphere.y = part->matrix.position.y;
            sphere.z = part->matrix.position.z;
            sphere.w = 0.2f;
            position = sphere;
            hit = func_013F00(&position, &state->velocity[i], 0x38, 0, 0.02666667103767395f);
            part->matrix.position.x = position.x;
            part->matrix.position.y = position.y;
            part->matrix.position.z = position.z;
            if (!hit) {
                if (20.0f < parent->matrix.position.y - part->matrix.position.y)
                    state->flags[i] = 0;
            } else if (!(flags & 4)) {
                state->flags[i] |= 4;
                state->velocity[i].x *= 0.5f;
                state->velocity[i].y *= -0.4f;
                state->velocity[i].z *= 0.5f;
            } else {
                state->flags[i] |= 8;
                state->threshold[i] = rand() * 4.656612873077393e-10f + -0.5f;
            }
        }
    }
}
