/*
 * Refreshes a linked joint matrix and handles the state 7 sound, effect and transition.
 *
 * The pinned route links LEVEL_06 exactly.
 * The strict resolver leaves 19 differing words starting at +0x24
 * in LEVEL_10. Reviewed local bindings reproduce both bodies in isolation.
 *
 * Qualify the LEVEL_10 local helper and data bindings in the strict resolver
 * and replay both placements.
 */

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Mat {
    Vec4 row[4];
} Mat;

typedef struct {
    char pad[0x10];
    Mat *linkedMatrix;
    char pad14[0x24];
    unsigned char updateMatrix;
} State;

typedef struct Obj {
    Mat transform;
    char pad40[5];
    unsigned char mode;
    char pad46[0x12];
    State *state;
} Obj;

typedef struct Voice Voice;

typedef struct {
    char pad[0x14];
    float f14, f18, f1c, f20;
} SoundPreset;

typedef struct EffectConfig EffectConfig;

extern int D_001F7BBC;
extern unsigned int D_002141C0[];
extern int D_00214200[];
extern float D_002141E8[];
extern int D_00214210[];
extern float D_002141D0[];
extern EffectConfig D_00383C90;

extern void func_07A5B0(Obj *, int, Voice **, int, int, int, unsigned char, int,
                         float, float, float, float);
extern void func_195868(Obj *, unsigned int, const unsigned int *, const int *, int,
                         const float *, const int *, EffectConfig *, const float *);
extern void func_076268(Obj *, int);
extern float func_076A90(Obj *, Mat *, int);
extern void func_11B638(Mat *, const Mat *, const Mat *);

static inline void CopyVec3(Vec4 *dst, const Vec4 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline void CopyVec4(Vec4 *dst, const Vec4 *src)
{
    CopyVec3(dst, src);
    dst->w = src->w;
}

void func_199748(Obj *object)
{
    State *state = object->state;
    Mat matrix;
    Mat *linked;
    Vec4 row;
    const SoundPreset *sound;

    if (object->mode == 7) {
        sound = (const SoundPreset *)D_001F7BBC;
        if (sound != 0) {
            func_07A5B0(object, D_001F7BBC, 0, 0, 0, 0, 0, 1,
                        sound->f14, sound->f18, sound->f1c, sound->f20);
        }
        func_195868(object, 4, D_002141C0, D_00214200, 0, D_002141E8,
                    D_00214210, &D_00383C90, D_002141D0);
        func_076268(object, 1);
    } else if (state->linkedMatrix != 0 && state->updateMatrix != 0) {
        func_076A90(object, &matrix, 6);
        CopyVec4(&row, &matrix.row[1]);
        CopyVec3(&matrix.row[1], &matrix.row[2]);
        CopyVec3(&matrix.row[2], &matrix.row[0]);
        CopyVec3(&matrix.row[0], &row);

        linked = state->linkedMatrix;
        linked->row[2].x = object->transform.row[2].x;
        linked->row[2].y = object->transform.row[2].y;
        linked->row[2].z = object->transform.row[2].z;
        linked->row[2].w = object->transform.row[2].w;
        linked->row[0].x = object->transform.row[0].x;
        linked->row[0].y = object->transform.row[0].y;
        linked->row[0].z = object->transform.row[0].z;
        linked->row[0].w = object->transform.row[0].w;
        linked->row[1].x = object->transform.row[1].x;
        linked->row[1].y = object->transform.row[1].y;
        linked->row[1].z = object->transform.row[1].z;
        linked->row[1].w = object->transform.row[1].w;
        linked->row[3].x = object->transform.row[3].x;
        linked->row[3].y = object->transform.row[3].y;
        linked->row[3].z = object->transform.row[3].z;
        linked->row[3].w = object->transform.row[3].w;
        func_11B638(state->linkedMatrix, &matrix, &object->transform);
    }
}
