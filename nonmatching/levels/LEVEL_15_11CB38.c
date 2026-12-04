/* USA LEVEL_15.REL:0x11CB38, 824 bytes.
 * Update particle rotations and motion and compact expired cells by moving the final cell.
 * pinned links 824 bytes with 192 differing words from +0x0.
 * Retry with the original loop and aggregate assignment lowering. The effect helper returns the live particle cursor.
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
    Transform transform;
    Matrix3 rotation_step;
    Vec3 velocity;
    float lifetime;
    char pad64[4];
    float born;
    unsigned int effect;
    void *effect_state;
    float effect_scale;
    Vec3 effect_position;
} Particle;

typedef struct Group {
    struct Group *next;
    char pad04[8];
    Particle *particles;
    int count;
} Group;

typedef struct {
    char pad00[0x1C];
    float acceleration_scale;
    float movement_scale;
} Settings;

typedef struct {
    char pad00[8];
    Group *groups;
    char pad0C[0xD8];
    const Settings *settings;
    char padE8[4];
    Vec3 effect_offset;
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

extern CurveClock D_002A8B5C;
extern Vec3 D_002F3DEC;

extern float func_130100(CurveClock *clock, Query *query);
extern void func_0E9E40(Matrix3 *out, const Matrix3 *a, const Matrix3 *b);
extern void func_0EABF0(Vec3 *out, const Transform *matrix, const Vec3 *v);
extern void *func_115BF8(unsigned int index, Vec3 *previous, Vec3 *current,
                         Transform *matrix, void *state);
extern void func_11CB10(Particle *particle);

void func_11CB38(Emitter *emitter)
{
    float now = func_130100(&D_002A8B5C, &D_002A8B5C.query);
    Group *group = emitter->groups;
    float movement = emitter->settings->movement_scale;
    float acceleration = emitter->settings->acceleration_scale;

    while (group != 0) {
        Particle *p = group->particles;
        Particle *end = p + group->count;

        do {
            int expired = p->lifetime < 0.0f;

            if (!expired) {
                p->lifetime -= 1.0f;
                expired = 15.0f < now - p->born;
            }
            if (expired) {
                end--;
                func_11CB10(p);
                *p = *end;
            } else {
                Vec3 movement_delta;

                func_0E9E40(&p->transform.rotation, &p->rotation_step,
                            &p->transform.rotation);
                p->velocity.x += D_002F3DEC.x * acceleration;
                p->velocity.y += D_002F3DEC.y * acceleration;
                p->velocity.z += D_002F3DEC.z * acceleration;
                movement_delta.x = movement * D_002F3DEC.x + p->velocity.x;
                movement_delta.y = movement * D_002F3DEC.y + p->velocity.y;
                movement_delta.z = movement * D_002F3DEC.z + p->velocity.z;
                p->transform.position.x += movement_delta.x;
                p->transform.position.y += movement_delta.y;
                p->transform.position.z += movement_delta.z;

                if (p->effect != 0xffffffffu) {
                    Vec3 local;
                    Vec3 world;

                    local.x = p->effect_scale * emitter->effect_offset.x;
                    local.y = p->effect_scale * emitter->effect_offset.y;
                    local.z = p->effect_scale * emitter->effect_offset.z;
                    func_0EABF0(&world, &p->transform, &local);
                    p->effect_state = func_115BF8(p->effect, &p->effect_position,
                                                &world, &p->transform, p->effect_state);
                    p->effect_position = world;
                }
                p++;
            }
        } while (p != end);

        group->count = end - group->particles;
        group = group->next;
    }
}
