/* Drive the turret's four orientation accumulators toward its target. */
typedef struct Actor Actor;

typedef struct {
    float x, y, z, w;
} Direction;

typedef struct {
    float gain;
    float damping;
    float limit;
} Spring;

typedef struct {
    unsigned char pad00[0x0C];
    Actor *targets[9];
    unsigned char pad30[4];
    signed char selected;
    unsigned char pad35[3];
    Direction orientation;
    unsigned char pad48[0x4C];
    float target_height;
    Direction velocity;
} Turret;

struct Actor {
    unsigned char pad00[0x20];
    unsigned char pad20[0x10];
    Direction position;
    unsigned char pad40[5];
    unsigned char mode;
    unsigned char pad46[0x0E];
    Turret *turret;
};

extern float sqrtf(float value);
extern float tanf(float angle);
extern const Direction D_00206D08;
extern float D_001DE19C;
extern Spring D_00211C40;
extern void func_1198C8(float angle, Direction *out, const Direction *axis);

static __inline__ void advance(float *position, float *velocity, float target)
{
    int steps = (int)(D_001DE19C * 59.998802185058594f);
    float gain = D_00211C40.gain;
    float damping = D_00211C40.damping;
    float limit = D_00211C40.limit;
    int i;

    if (steps < 2)
        steps = 2;
    for (i = 0; i < steps; ++i) {
        *velocity = (target - *position) * gain - *velocity * damping;
        if (*velocity > limit)
            *velocity = limit;
        else if (*velocity < -limit)
            *velocity = -limit;
        *position += *velocity;
    }
}

void func_1820C8(Actor *actor)
{
    Turret *turret = actor->turret;
    int selected = turret->selected;
    Actor *target = turret->targets[selected + 1];
    Direction rotation;

    if (actor->mode >= 2 && selected != -1 && target != 0) {
        float dx = target->position.x - actor->position.x;
        float height = turret->target_height - target->position.y;
        float dz = target->position.z - actor->position.z;
        float distance = sqrtf(dx * dx + dz * dz);
        func_1198C8(tanf(height / distance), &rotation, &D_00206D08);
    } else {
        rotation.x = 0.0f;
        rotation.y = 0.0f;
        rotation.z = 0.0f;
        rotation.w = 1.0f;
    }

    advance(&turret->orientation.x, &turret->velocity.x, rotation.x);
    advance(&turret->orientation.y, &turret->velocity.y, rotation.y);
    advance(&turret->orientation.z, &turret->velocity.z, rotation.z);
    advance(&turret->orientation.w, &turret->velocity.w, rotation.w);
}
