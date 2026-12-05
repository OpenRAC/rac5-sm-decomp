typedef struct Actor Actor;
typedef struct Class Class;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char unknown_00[0x28];
    void (*update)(Actor *);
} ClassMethods;

struct Class {
    char unknown_00[0x10];
    ClassMethods *methods;
};

typedef struct {
    char unknown_00[0x18];
    Actor *linked;
} ActorState;

struct Actor {
    char unknown_00[0x20];
    Vec3 direction;
    char unknown_2C[4];
    Vec3 position;
    char unknown_3C[4];
    Class *type;
    char unknown_44[0x14];
    ActorState *state;
};

extern void func_0804F8(void *, float *, int);
extern void func_1C8A38(float *position, float radius);
extern char *func_1C36F0(char *);

static __inline__ void Add3(Vec3 *out, const float *v, const Vec3 *w)
{
    out->x = v[0] + w->x;
    out->y = v[1] + w->y;
    out->z = v[2] + w->z;
}

static __inline__ void AddScaled3(Vec3 *out, const Vec3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}
