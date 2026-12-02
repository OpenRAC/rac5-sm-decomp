/* USA LEVEL_04.REL:1955D8. Tests the actor and viewer positions against two planes.
 * Measured with pinned and gnu-ee-trial.
 * LEVEL_04.REL:1955D8: 1032/1052 linked bytes,
 * 258 differing words, first difference +0x0.
 * Reopen when the following can be tested. Separate the two state-specific
 * plane intermediates and compare the transform output's stack location.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[16];
} Mat4;

struct Observer {
    char pad00[0x30];
    Vec3 position;
};

struct Obj {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x12];
    Mat4 *transform;
};

extern Vec3 D_0023C918;
extern Vec3 D_0023C928;
extern struct Observer D_0024F950;
extern struct Observer D_00231740;
extern char *func_000FE0(void);
extern void func_132058(Vec3 *out, Mat4 *transform, Vec3 *point);

static __inline__ float Side(const Vec3 *point, const Vec3 *origin, const Mat4 *transform)
{
    Vec3 delta;

    delta.x = point->x - origin->x;
    delta.y = point->y - origin->y;
    delta.z = point->z - origin->z;
    return delta.x * transform->m[8] + delta.y * transform->m[9] + delta.z * transform->m[10];
}

int func_1955D8(struct Obj *o)
{
    Vec3 localFirst = D_0023C918;
    Vec3 localSecond = D_0023C928;
    Vec3 sample;
    Vec3 view;
    Vec3 point;
    Mat4 *transform = o->transform;
    struct Observer *observer;

    sample.x = D_0024F950.position.x;
    sample.y = D_0024F950.position.y;
    sample.z = D_0024F950.position.z;
    if (func_000FE0() == 0)
        observer = &D_00231740;
    else
        observer = (struct Observer *)func_000FE0();
    view = observer->position;
    if (o->state == 4) {
        func_132058(&point, transform, &localFirst);
        if (0.0f < Side(&sample, &point, transform)) {
            if (0.0f < Side(&view, &point, transform))
                return 0;
        } else {
            func_132058(&point, transform, &localSecond);
            if (Side(&sample, &point, transform) < 0.0f) {
                if (Side(&view, &point, transform) < 0.0f)
                    return 0;
                return 1;
            }
        }
    } else {
        func_132058(&point, transform, &localFirst);
        if (0.0f < Side(&sample, &point, transform)) {
            if (!(Side(&view, &point, transform) < 0.0f))
                return 0;
        } else {
            func_132058(&point, transform, &localSecond);
            if (Side(&sample, &point, transform) < 0.0f && 0.0f < Side(&view, &point, transform))
                return 1;
            return 0;
        }
    }
    return 1;
}
