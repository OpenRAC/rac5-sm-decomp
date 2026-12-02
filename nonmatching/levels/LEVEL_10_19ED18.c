typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, z;
} Vec2;

typedef struct Volume Volume;

typedef struct {
    float x, z;
    float velocity_x, velocity_z;
    Volume *volume;
} Steering;

typedef struct {
    unsigned char pad_000[0x5C];
    int action;
    float action_timer;
    unsigned char pad_064[4];
    float ticks;
    float base_height;
    float active_ticks;
    float height;
    unsigned char pad_078[4];
    Vec3 motion;
    unsigned char pad_088[0xC];
    float travel_timer;
    float travel;
    Vec3 direction;
    unsigned char pad_0A8[0x60];
    Vec2 heading;
    unsigned char pad_110[8];
    int heading_mode;
} State;

typedef struct {
    unsigned char pad_00[0x20];
    Vec3 facing;
    unsigned char pad_2C[4];
    Vec3 position;
    unsigned char pad_3C[9];
    unsigned char mode;
    unsigned char pad_46[0xE];
    Steering *steering;
    State *state;
    unsigned char pad_5C[0x14];
    float timer;
} Actor;

typedef struct {
    unsigned char pad_00[0x30];
    Vec3 position;
} PositionSource;

extern PositionSource D_0023E540;
extern float D_002167C0;
extern float D_0022E388[];
extern char D_0022E3B8[];
extern float D_0022E418[];

extern float func_19F240(Actor *actor);
extern int func_030D70(Steering *steering, float *position, int check);
extern void func_02FD88(float amount, char *out, char *actor, float *preset,
                        unsigned long flags);
extern int func_07D0E8(char *actor, int mode);
extern void func_19D420(float amount, Actor *actor, int action);
extern void func_19EAC8(Actor *actor);
extern int func_0305C0(Steering *steering, float *position, char *heading,
                       char *preset, int mode);
extern void func_013620(Actor *actor, float *velocity_x, float *velocity_z,
                        float *target, float *preset);
extern int func_084E90(Volume *volume, float *position);
extern void func_19F5F0(Actor *actor);
extern void func_0BD728(void);

void func_19ED18(Actor *actor)
{
    State *state = actor->state;
    Steering *steering = actor->steering;
    const float height_step = 0.20000002f;

    actor->timer -= 1.0f;
    state->ticks += 1.0f;
    state->active_ticks += 1.0f;
    state->action_timer -= 1.0f;
    state->travel_timer -= 1.0f;

    switch (actor->mode) {
    case 1:
    case 2:
        func_19F240(actor);
        break;
    case 3: {
        Vec3 target;
        target.x = D_0023E540.position.x;
        target.y = D_0023E540.position.y;
        target.z = D_0023E540.position.z;
        func_030D70(steering, &target.x, 0);
        steering->x = target.x;
        steering->z = target.z;
        func_02FD88(D_002167C0, (char *)steering, (char *)actor, D_0022E388, 0);
        break;
    }
    case 6:
    case 7:
    case 10:
        if (state->action == 0x1D && func_07D0E8((char *)actor, 0) != 0)
            func_19D420(0.15f, actor, 0x1E);
        if (func_19F240(actor) > 0.0f) {
            Vec3 target;
            float dx, dz, distance_squared;

            target.x = D_0023E540.position.x;
            target.y = D_0023E540.position.y;
            target.z = D_0023E540.position.z;
            dx = target.x - actor->position.x;
            dz = target.z - actor->position.z;
            distance_squared = dx * dx + dz * dz;
            if (distance_squared < 400.0f) {
                if (state->heading_mode != 2) {
                    state->heading_mode = 2;
                    state->heading.x = -actor->facing.x;
                    state->heading.z = -actor->facing.z;
                }
                func_19EAC8(actor);
            } else if (1225.0f < distance_squared) {
                if (state->heading_mode != 1) {
                    state->heading_mode = 1;
                    state->heading.x = actor->facing.x;
                    state->heading.z = actor->facing.z;
                }
                func_030D70(steering, &target.x, 0);
                steering->x = target.x;
                steering->z = target.z;
                func_0305C0(steering, &actor->position.x, (char *)&state->heading,
                            D_0022E3B8, 0);
            }
        }
        state->height += height_step;
        if (7.0f <= state->height)
            state->height = 7.0f;
        break;
    case 9: {
        float travel;
        Vec3 step;

        func_013620(actor, &steering->velocity_x, &steering->velocity_z,
                    &state->direction.x, D_0022E418);
        state->travel -= 0.04444445f;
        if (state->travel < 0.0f)
            state->travel = 0.0f;
        travel = -state->travel;
        step.x = travel * state->direction.x;
        step.y = travel * state->direction.y;
        step.z = travel * state->direction.z;
        actor->position.x += step.x;
        actor->position.y += step.y;
        actor->position.z += step.z;
        if (steering->volume != 0)
            func_084E90(steering->volume, &actor->position.x);
        state->height += height_step;
        if (7.0f <= state->height)
            state->height = 7.0f;
        func_19F5F0(actor);
        break;
    }
    case 11:
        func_19F240(actor);
        state->height -= height_step;
        if (state->height < 0.0f)
            state->height = 0.0f;
        break;
    case 12: {
        float fraction, minimum, maximum, height;
        const float *clamped;
        Vec3 position;

        func_19F240(actor);
        fraction = actor->timer / 30.0f;
        minimum = 0.0f;
        maximum = 1.0f;
        if (fraction < minimum)
            clamped = &minimum;
        else
            clamped = maximum < fraction ? &maximum : &fraction;
        height = *clamped * 20.0f;
        state->height = height - height * *clamped;
        position.x = actor->position.x + state->motion.x * 0.6666667f;
        position.y = actor->position.y + state->motion.y * 0.6666667f;
        position.z = actor->position.z + state->motion.z * 0.6666667f;
        func_030D70(steering, &position.x, 0);
        actor->position.x = position.x;
        actor->position.y = position.y;
        actor->position.z = position.z;
        break;
    }
    default:
        break;
    }

    actor->position.y = state->base_height + state->height;
    if (actor->mode != 0 && actor->mode != 13)
        func_0BD728();
}

/*
 * USA LEVEL_10.REL 0x19ED18 to 0x19F23C exclusive.
 * Pinned GNU EE trial, -O2 -G0, with the SN linker.
 * 1236 of 1316 code bytes, 326 differing words, first at +0x0.
 * Packed switch table has 12 differing words, first at +0x0.
 * Review the float return through the forwarding wrapper and the div.s scheduling in the qualified divide-padding route.
 */
