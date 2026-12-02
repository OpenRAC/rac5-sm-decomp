/* USA LEVEL_16.REL:0x143270. Integrates and clamps the spring position.
 * Pinned GNU EE -O2 -G0: 112 of 112 bytes, with two differing words from +0x14.
 * The velocity and damping loads exchange positions. Revisit when their
 * original source lifetimes or compiler scheduling can be demonstrated.
 */
typedef struct {
    unsigned char pad00[0x18];
    float position;
    float velocity;
} SpringState;

struct Obj_142ED0 {
    unsigned char pad00[0x58];
    SpringState *spring;
};

extern float D_002E4A60;

void func_143270(struct Obj_142ED0 *obj, float dt)
{
    SpringState *spring = obj->spring;
    float position = spring->position;
    float velocity = spring->velocity;
    float acceleration = (1.0f - position) * 500.0f - D_002E4A60 * velocity;

    velocity += acceleration * dt;
    spring->velocity = velocity;
    spring->position = position + velocity * dt;
    if (spring->position < 0.1f) {
        spring->position = 0.1f;
    }
}
