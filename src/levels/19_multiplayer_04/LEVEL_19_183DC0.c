/* RAC5 role
 * Symbol: func_183DC0
 * Name: SweepCollisionSphere
 * Kind: descriptive
 * Subsystem: Collision / Sphere sweep
 * Confidence: high
 * Behavior: Moves a sphere, whose centre is stored in the space of an
 *   object, by a displacement and tests it against the level. On contact it
 *   adds the push-out correction to the displacement, copies the contact point
 *   and the contact record to the optional outputs and returns 1. Returns 0
 *   without contact or when the object hit has the model id that the settings
 *   ignore.
 * Evidence: func_104C00 transforms the centre by the object matrix and
 *   func_01D7F0 returns the closest point, the correction, the offset and the
 *   distance for a centre and a radius. Two parameters are passed by the
 *   callers and never read. The meaning of the mask 0x828 is not known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x183DC0; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x183DC0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x24];
    int w_24;
} Model;

typedef struct {
    char pad_00[0x40];
    Model *model_40;
} Object;

typedef struct {
    Vec3 point;
    int w_0C;
    Object *object_10;
    int kind_14;
} Hit;

typedef struct {
    char pad_00[0x1C];
    Vec3 center_1C;
    float radius_28;
    char pad_2C[0xC];
    int ignored_38;
} Cfg;

extern void func_104C00(Vec3 *out, const void *matrix, const Vec3 *point);
extern int func_01D7F0(Vec3 *position, Vec3 *point, Vec3 *correction, Vec3 *offset, float *distance, Hit *hit,
                       const Vec3 *center, int flags, int filter, int mode, float radius);

static __inline__ void AddVec3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

int func_183DC0(void *unused, Vec3 *move, float *unused_out, Vec3 *point_out, void *matrix, const Cfg *cfg, Hit *hit_out)
{
    Vec3 center;
    Vec3 position;
    Vec3 point;
    Vec3 offset;
    Vec3 correction;
    Hit hit;
    float distance;

    if (hit_out != 0) {
        hit_out->kind_14 = 0;
        hit_out->object_10 = 0;
    }
    func_104C00(&center, matrix, &cfg->center_1C);
    AddVec3(&position, &center, move);
    if (func_01D7F0(&position, &point, &correction, &offset, &distance, &hit, &position, 0x828, 0, 0,
                    cfg->radius_28) != 0) {
        move->x += correction.x;
        move->y += correction.y;
        move->z += correction.z;
        if (hit.kind_14 == 2 && hit.object_10->model_40->w_24 == cfg->ignored_38) {
            return 0;
        }
        if (point_out != 0) {
            point_out->x = hit.point.x;
            point_out->y = hit.point.y;
            point_out->z = hit.point.z;
        }
        if (hit_out != 0) {
            *hit_out = hit;
        }
        return 1;
    }
    return 0;
}
