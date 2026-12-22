/* RAC5 role
 * Symbol: func_053290
 * Name: StartSurfaceSlide
 * Kind: inferred
 * Subsystem: Player / Movement
 * Confidence: medium
 * Behavior: Projects one stored vector of the object onto the plane given by
 *   the stored normal and saves the result, sets a blend value to 1.0 and sets
 *   a delay value to the given one when the model's current value is below the
 *   threshold, else to 0. It then calls func_053998 with the normal and
 *   applies the negated vector at 0x200, scaled by the factor at 0x23C.
 * Evidence: func_07D0C0 reads a float of the model's current slot, and
 *   func_053750 turns a scaled vector into the object's velocity and moves its
 *   position. That the stored normal belongs to a surface is inferred from the
 *   projection.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x053290; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x053290 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_000[0x200];
    Vec3 slide_force;
    char pad_20C[4];
    Vec3 slide_velocity;
    char pad_21C[0x23C - 0x21C];
    float force_scale;
    float delay;
    char pad_244[0x26C - 0x244];
    float blend;
    char pad_270[0x2F4 - 0x270];
    Vec3 surface_normal;
    char pad_300[0x59C - 0x300];
    void *model;
    char pad_5A0[0x974 - 0x5A0];
    Vec3 velocity;
} Player;

extern float func_07D0C0(void *model);
extern void func_053998(Player *player, Vec3 *normal);
extern void func_053750(Player *player, Vec3 *force, float scale);

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Negate(Vec3 *out, const Vec3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ void ProjectOnPlane(Vec3 *out, const Vec3 *v, const Vec3 *normal)
{
    Vec3 along;

    Scale(&along, normal, Dot(v, normal));
    Subtract(out, v, &along);
}

static __inline__ void ApplySlideForce(Player *player)
{
    Vec3 force;

    Negate(&force, &player->slide_force);
    func_053750(player, &force, player->force_scale);
}

void func_053290(Player *player, float threshold, float delay)
{
    float time = func_07D0C0(player->model);

    ProjectOnPlane(&player->slide_velocity, &player->velocity, &player->surface_normal);
    player->blend = 1.0f;
    player->delay = time < threshold ? delay : 0.0f;
    func_053998(player, &player->surface_normal);
    ApplySlideForce(player);
}
