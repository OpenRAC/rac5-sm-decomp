/* USA LEVEL_15.REL:0x11CE70, 816 bytes.
 * Submit visible particle transforms to the 0x90-byte instance arena.
 * gnu-ee-trial-divpad links 752 bytes with 202 differing words from +0x0.
 * Recover the original scratch transform and sphere lifetimes. The full-arena branch advances to the next group.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 position;
    float radius;
} Sphere;

typedef struct {
    Vec3 axis[3];
    Vec3 position;
} Transform;

typedef struct {
    Transform transform;
    char pad30[0x30];
    float lifetime;
    float scale;
    float visible_at;
    char pad6C[0x18];
} Particle;

typedef struct Group {
    struct Group *next;
    char pad04[8];
    Particle *particles;
    int count;
} Group;

typedef struct {
    char pad00[8];
    Group *groups;
    char pad0C[0x10];
    char model_header[4];
    Vec3 center;
    float radius;
    char pad30[0x18];
    float divisor;
    char pad4C[0x80];
    int model[2];
    char padD4[0x18];
    Vec3 translation;
    char padF8[0x1C];
    float lifetime_scale;
} Emitter;

typedef struct Segment Segment;
typedef struct {
    int index;
    float t;
} Query;
typedef struct {
    Segment *segments;
    char pad04[8];
    Query query;
} CurveClock;

typedef struct {
    char data[0x90];
} Instance;

typedef struct {
    char pad00[0x1A9C];
    Instance *next;
    Instance *end;
} Arena;

extern CurveClock D_002A8B5C;
extern Arena D_0017B278;
extern int *D_0015B710;

extern float func_130100(CurveClock *clock, Query *query);
extern void func_0EC9F8(Transform *dest, void *context, const Transform *source,
                        float x, float y, float z);
extern void func_0ECE10(int flag, Transform *matrix, float x, float y, float z);
extern void func_0EABF0(Vec3 *out, const Transform *matrix, const Vec3 *v);
extern int func_060238(const Sphere *bounds);
extern void func_029CF8(Instance *dest, void *model, const Transform *matrix,
                        const Vec3 *position, int material, int visibility,
                        float inverse_scale);
extern void func_02AC00(int mode, Instance *first, int count, char *model_header,
                        int *model, int part, int flag);
extern float sqrtf(float x);
extern float fabsf(float x);

void func_11CE70(Emitter *emitter)
{
    float divisor = emitter->divisor;
    float reciprocal = 1.0f / divisor;
    float radius = emitter->radius;
    Vec3 center;
    float now;
    Instance *first, *next, *end;
    int material;
    int count;
    Group *group;

    center.x = reciprocal * emitter->center.x;
    center.y = reciprocal * emitter->center.y;
    center.z = reciprocal * emitter->center.z;
    now = func_130100(&D_002A8B5C, &D_002A8B5C.query);
    first = D_0017B278.next;
    end = D_0017B278.end;
    material = *D_0015B710;

    if (first >= end)
        return;
    next = first;
    for (group = emitter->groups; group != 0; group = group->next) {
        Particle *p = group->particles;
        Particle *last = p + group->count;

        for (; p != last; p++) {
            float lifetime = p->lifetime * emitter->lifetime_scale;
            float scale = p->scale *
                          ((lifetime + 1.0f) - fabsf(1.0f - lifetime)) * 0.5f;
            float offset = -scale;
            float matrix_scale = scale * divisor;
            Transform matrix;
            Sphere bounds;
            int visible;

            func_0EC9F8(&matrix, 0, &p->transform, offset * emitter->translation.x,
                        offset * emitter->translation.y, offset * emitter->translation.z);
            func_0ECE10(0, &matrix, matrix_scale, matrix_scale, matrix_scale);
            func_0EABF0(&bounds.position, &matrix, &center);
            bounds.radius = scale * radius;
            visible = func_060238(&bounds);
            if (visible != 0) {
                Vec3 axis = matrix.axis[2];
                float inverse_scale = 1.0f / sqrtf(axis.x * axis.x + axis.y * axis.y + axis.z * axis.z);

                p->visible_at = now;
                func_029CF8(next, emitter->model_header, &matrix, &matrix.position,
                            material, visible, inverse_scale);
                next++;
                if (next == end)
                    break;
            }
        }
    }
    count = next - first;
    D_0017B278.next += count;
    if (count > 0)
        func_02AC00(0, first, count, emitter->model_header, emitter->model, 0, 0);
}
