/* USA LEVEL_18.REL:0x1719D0.
 * Pinned -O2 -G0 SN link: 248/268 bytes, 63 differing words. First byte
 * differs at +0x0.
 * The timer is evaluated before the floor comparison. Recover the original
 * vector temporary lifetimes and alias boundaries before retrying.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x44];
    Vec3 velocity;
    float height;
    char pad_54[0x0c];
    float floor;
} FlightState;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
    char pad_3c[9];
    unsigned char state;
    char pad_46[0x12];
    FlightState *flight;
} Actor;

extern int func_18F300(Actor *actor);
extern void func_171878(Actor *actor);

void func_1719D0(Actor *actor)
{
    FlightState *flight = actor->flight;
    Vec3 step;

    step.x = flight->velocity.x * (1.0f / 30.0f);
    step.y = flight->velocity.y * (1.0f / 30.0f);
    step.z = flight->velocity.z * (1.0f / 30.0f);
    flight->height -= step.y;
    actor->position.x += step.x;
    actor->position.y += step.y;
    actor->position.z += step.z;
    flight->velocity.y += -0.32666668f;

    if (func_18F300(actor) == 0 && flight->floor <= flight->height) {
        actor->state = 2;
        actor->position.y += flight->height - flight->floor;
        func_171878(actor);
    }
}
