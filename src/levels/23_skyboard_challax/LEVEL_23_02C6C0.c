/* RAC5 role
 * Symbol: func_02C6C0
 * Name: StepBounceBody
 * Kind: descriptive
 * Subsystem: Physics / Bodies
 * Confidence: medium
 * Behavior: Does nothing while the body's time value is positive. Otherwise
 *   it sets a flag, integrates the position and velocity over that time with
 *   gravity and lets func_02C1D0 respond to the contact. It counts contacts on
 *   surfaces with a steep enough normal and stops the body when its speed is
 *   below the rest limit; else it either marks the body as resting on a normal
 *   that points straight up and stores the time value from the vertical speed,
 *   or keeps it bouncing and stores another value.
 * Evidence: The integration adds half the gravity times the squared time to
 *   the height, and the contact counter is compared with a limit in the
 *   parameter block. The exact meaning of the stored value at 0x24 and of
 *   flags 2, 0x20 and 0x18 is still unknown.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x02C6C0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x02C6C0 */
extern float sqrtf(float x);
extern float fabsf(float x);

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    unsigned char flags;
    unsigned char contacts;
    char pad02[2];
    Vec3 velocity;
    char pad10[0x14];
    float f24;
    Vec3 normal;
    float time;
} Body;

typedef struct {
    float gravity;
    char pad04[0x14];
    float restSpeed;
    float f1C;
    float f20;
    float f24;
    int maxContacts;
    char pad2C[4];
    float f30;
    char pad34[0x1C];
    float f50;
} Params;

extern void func_02C1D0(Body *body, Params *params, float scale);

static __inline__ void Integrate(Vec3 *pos, Vec3 *vel, Params *params, float t)
{
    float vx = vel->x;
    float vy = vel->y;
    float vz = vel->z;
    float g = params->gravity;
    float x = pos->x + vx * t;
    float y = pos->y + vy * t + g * 0.5f * t * t;
    float z = pos->z + vz * t;

    vy = vy + g * t;
    pos->x = x;
    pos->y = y;
    pos->z = z;
    vel->x = vx;
    vel->y = vy;
    vel->z = vz;
}

static __inline__ float Length(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void SetVec3(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void func_02C6C0(Body *body, Vec3 *pos, Params *params, float scale)
{
    float t;
    float speed;

    t = body->time;
    if (t > 0.0f) {
        return;
    }
    body->flags |= 0x20;
    Integrate(pos, &body->velocity, params, t);
    func_02C1D0(body, params, scale);
    if (body->normal.y > params->f20 && t < params->f24) {
        body->contacts++;
    } else {
        body->contacts = 0;
    }
    speed = Length(&body->velocity);
    if (speed < params->restSpeed) {
        body->flags |= 4;
        SetVec3(&body->velocity, 0.0f, 0.0f, 0.0f);
        return;
    }
    if ((body->flags & 2) || body->velocity.y * body->normal.y > speed * params->f1C
        || body->contacts >= params->maxContacts) {
        float x;

        body->flags |= 2;
        x = 2.0f * body->velocity.y * params->f50;
        body->time = (x + fabsf(x)) * 0.5f;
        SetVec3(&body->normal, 0.0f, 1.0f, 0.0f);
    } else {
        float x;

        body->flags &= 0xE7;
        x = body->velocity.y * params->f50;
        body->f24 = (params->f30 + x + fabsf(x - params->f30)) * 0.5f;
    }
}
