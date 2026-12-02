/* USA LEVEL_16.REL:0x16CCD8.
 * pinned/gnu-ee-trial, 248/268 linked bytes, 27 differing words, first at +0x0.
 * The legal form keeps the vector step and scalar height correction.
 * Recover a real consumer for the retail correction temporary or establish
 * why it survives before retrying.
 */
typedef struct {
    char pad00[0x44];
    float velocity[3];
    float height;
    char pad54[0xC];
    float floor;
} Motion;

typedef struct {
    char pad00[0x30];
    float position[3];
    char pad3C[9];
    unsigned char state;
    char pad46[0x12];
    Motion *motion;
} Actor;

static __inline__ void add_vector(float *to, const float *from)
{
    to[0] += from[0];
    to[1] += from[1];
    to[2] += from[2];
}

extern int func_18DE60(Actor *);
extern void func_16CB80(Actor *);

void func_16CCD8(Actor *actor)
{
    Motion *motion = actor->motion;
    float step[3];
    float *velocity = motion->velocity;

    step[0] = motion->velocity[0] * 0.033333335f;
    step[1] = velocity[1] * 0.033333335f;
    step[2] = velocity[2] * 0.033333335f;
    motion->height -= step[1];
    add_vector(actor->position, step);
    motion->velocity[1] += -0.32666668f;

    if (func_18DE60(actor) == 0 && motion->height >= motion->floor) {
        float correction = motion->height - motion->floor;
        actor->state = 2;
        actor->position[1] += correction;
        func_16CB80(actor);
    }
}
