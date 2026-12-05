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
