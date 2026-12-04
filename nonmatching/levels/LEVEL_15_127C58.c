/* USA LEVEL_15.REL:0x127C58, 1012 bytes.
 * Advance particle phase transitions and compact expired cells.
 * gnu-ee-trial links 988 bytes with 242 differing words from +0x0.
 * Recover the original interpolation temporaries and aggregate copy lowering.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[3][3];
} Matrix3;

typedef struct {
    Matrix3 rotation;
    Vec3 position;
} Transform;

typedef struct {
    float age, opacity;
    Vec3 start, control;
    Matrix3 rotation;
    Vec3 position;
    Matrix3 rotation_step;
    float texture[12];
} Particle;

typedef struct Group {
    struct Group *next;
    char pad04[8];
    Particle *particles;
    int count;
} Group;

typedef struct {
    char pad00[8];
    float opacity;
    int texture_index;
} Settings;

typedef struct {
    char pad00[8];
    Group *groups;
    char pad0C[0xD8];
    const Settings *settings;
} Emitter;

typedef struct {
    char data[0xA0];
} Texture;

typedef struct {
    char pad00[0x44040];
    int state;
    char pad44044[0xC];
    Vec3 destination;
} LevelState;

extern LevelState D_002A8B58;
extern Transform D_002F3D98;
extern Vec3 D_00170D30;
extern Texture D_0015B5A0[];

extern void func_0EABF0(Vec3 *out, const Transform *matrix, const Vec3 *v);
extern void func_0E9E40(Matrix3 *out, const Matrix3 *a, const Matrix3 *b);
extern void func_0F5268(void);
extern void func_0D0450(float *dest, const Texture *src, int count);
extern void func_127C50(Particle *particle);

static __inline__ float ease(float t)
{
    if (t < 0.5f)
        return (t + t) * t;
    t = 1.0f - t;
    return 1.0f - (t + t) * t;
}

void func_127C58(Emitter *emitter)
{
    const Settings *settings = emitter->settings;
    Vec3 midpoint;
    Group *group;

    func_0EABF0(&midpoint, &D_002F3D98, &D_00170D30);
    for (group = emitter->groups; group != 0; group = group->next) {
        Particle *p = group->particles;
        Particle *end = p + group->count;

        do {
            float age = p->age + 1.0f;

            if (90.0f <= age) {
                if (age < 180.0f) {
                    float t = ease((age - 90.0f) * (1.0f / 90.0f));
                    float u = 1.0f - t;
                    float t2 = t * t;
                    float u2 = u * u;

                    p->position.x = p->start.x * u2 + (p->control.x + p->control.x) * u * t + midpoint.x * t2;
                    p->position.y = p->start.y * u2 + (p->control.y + p->control.y) * u * t + midpoint.y * t2;
                    p->position.z = p->start.z * u2 + (p->control.z + p->control.z) * u * t + midpoint.z * t2;
                } else {
                    float t, u;

                    if (p->age < 180.0f)
                        func_0F5268();
                    if (D_002A8B58.state == 2)
                        age = 180.0f;
                    t = (age - 180.0f) * (1.0f / 22.5f);
                    if (1.0f <= t) {
                        end--;
                        func_127C50(p);
                        *p = *end;
                        continue;
                    }
                    t = ease(t);
                    u = 1.0f - t;
                    p->opacity = (1.0f - settings->opacity) * t + settings->opacity;
                    p->position.x = midpoint.x * u + D_002A8B58.destination.x * t;
                    p->position.y = midpoint.y * u + D_002A8B58.destination.y * t;
                    p->position.z = midpoint.z * u + D_002A8B58.destination.z * t;
                }
            }

            p->age = age;
            func_0E9E40(&p->rotation, &p->rotation_step, &p->rotation);
            func_0D0450(p->texture, &D_0015B5A0[settings->texture_index], 2);
            p++;
        } while (p != end);

        group->count = end - group->particles;
    }
}
