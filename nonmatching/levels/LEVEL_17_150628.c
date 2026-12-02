/* USA LEVEL_17.REL:0x150628. */
typedef struct Vec {
    float x, y, z;
} Vec;

typedef struct Class {
    char pad00[0x24];
    unsigned int id;
} Class;

typedef struct Actor Actor;
typedef struct Motion {
    Actor *target;
    char pad04[4];
    float speed;
    float speed_step;
    char pad10[8];
    float heading_x, heading_z;
    float heading_step_x, heading_step_z;
    Vec normal;
    char pad34[0xC];
    float dt;
} Motion;

struct Actor {
    char pad00[0x30];
    Vec position;
    char pad3C[4];
    Class *class_info;
    char pad44;
    unsigned char mode;
    char pad46[0x12];
    Motion *motion;
    char pad5C[8];
    unsigned int flags;
};

extern float sqrtf(float);
extern void func_150B48(Actor *, unsigned char, unsigned char);
extern void func_14DBD8(Actor *, Vec *);
extern float D_001C6E20[3];
extern float D_001C6E30[3];

static __inline__ void adjust(float *value, float *rate, float goal, const float *settings,
                              float frame_time)
{
    float gain = settings[0];
    float damping = settings[1];
    float limit = settings[2];
    int frame_steps = (int)(frame_time * 59.998802f);
    int max_steps = 2;
    int i = *(frame_steps > 1 ? &max_steps : &frame_steps);

    if (i > 0) {
        do {
            *rate = (goal - *value) * gain - *rate * damping;
            if (*rate > limit)
                *rate = limit;
            else if (*rate < -limit)
                *rate = -limit;
            *value += *rate;
        } while (--i);
    }
}

void func_150628(float dt, Actor *actor)
{
    Motion *motion = actor->motion;
    Actor *target = motion->target;
    float x, z, along_normal;

    if (!target) {
        adjust(&motion->speed, &motion->speed_step, 0.0f, D_001C6E20, motion->dt);
        if (actor->mode == 1)
            actor->position.y -= dt + dt;
    } else {
        Vec destination;
        float dx, dz, length_sq;

        if (!(target->flags & 1)) {
            func_150B48(actor, actor->mode, 1);
            return;
        }
        if (target->class_info->id == 0xC9B607EEU)
            func_14DBD8(target, &destination);
        else {
            destination.x = target->position.x;
            destination.z = target->position.z;
        }
        dx = destination.x - actor->position.x;
        dz = destination.z - actor->position.z;
        length_sq = dx * dx + dz * dz;
        if (length_sq >= 2.3841858e-7f) {
            float factor = 1.0f / sqrtf(length_sq);

            dx *= factor;
            dz *= factor;
        }
        adjust(&motion->speed, &motion->speed_step, 5.0f, D_001C6E20, motion->dt);
        adjust(&motion->heading_x, &motion->heading_step_x, dx, D_001C6E30, motion->dt);
        adjust(&motion->heading_z, &motion->heading_step_z, dz, D_001C6E30, motion->dt);
        actor->position.y -= dt + dt;
    }
    x = motion->speed * dt * motion->heading_x;
    z = motion->speed * dt * motion->heading_z;
    along_normal = motion->normal.x * x + motion->normal.y * 0.0f + motion->normal.z * z;
    actor->position.x += x - motion->normal.x * along_normal;
    actor->position.y += 0.0f - motion->normal.y * along_normal;
    actor->position.z += z - motion->normal.z * along_normal;
}

/* USA linked trial with gnu-ee-trial-divpad and gnu-ee-trial (-quiet -O2 -G0).
 * 1248/1308 bytes and 321 differing words. First difference at +0x4.
 * Recover the parameter field lifetimes and the original projection temporary layout.
 */
