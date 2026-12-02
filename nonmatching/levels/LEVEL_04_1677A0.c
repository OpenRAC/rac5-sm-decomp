/* USA LEVEL_04.REL [0x1677A0, 0x167958).
 * LEVEL_08.REL [0x16E468, 0x16E620) uses different local bindings.
 */
typedef struct Actor Actor;
typedef struct ActorHooks ActorHooks;

typedef struct {
    float x;
    float z;
} ContactVector;

typedef struct {
    Actor *owner;
} ActorLink;

typedef struct {
    float normal_sum;
    char pad_04[8];
    float tangent_length;
    ContactVector tangent;
    char pad_18[0x26];
    unsigned char phase;
} ContactState;

struct ActorHooks {
    char pad_00[8];
    float height;
};

struct Actor {
    char pad_00[0x20];
    float normal[3];
    char pad_2C[0x19];
    unsigned char state;
    char pad_46[2];
    ActorHooks *hooks;
    char pad_4C[8];
    ActorLink *link;
    ContactState *contact;
};

extern float D_00244A40;
extern float sqrtf(float value);
extern void func_1E5B18(Actor *actor, Actor *owner, Actor *other,
                       const ContactVector *point, float magnitude);

void func_1677A0(Actor *actor, Actor *other, const ContactVector *delta,
                 const ContactVector *point, int replay)
{
    ActorLink *link = actor->link;
    ContactState *contact = actor->contact;
    float projection;
    ContactVector tangent;
    float squared;
    float length = 0.0f;

    if (replay && contact->phase == 3 &&
        D_00244A40 <= actor->hooks->height && actor->state == 0) {
        func_1E5B18(actor, link->owner, other, point, 2.0f);
    }

    projection = actor->normal[0] * delta->x + actor->normal[2] * delta->z;
    contact->normal_sum += projection;
    tangent.x = delta->x + actor->normal[0] * -projection;
    tangent.z = delta->z + actor->normal[2] * -projection;
    contact->tangent.x = tangent.x + contact->tangent.x * contact->tangent_length;
    contact->tangent.z = tangent.z + contact->tangent.z * contact->tangent_length;
    squared = contact->tangent.x * contact->tangent.x +
              contact->tangent.z * contact->tangent.z;
    if (!(squared < 2.384185791015625e-7f)) {
        float inverse;
        length = sqrtf(squared);
        inverse = 1.0f / length;
        contact->tangent.x = inverse * contact->tangent.x;
        contact->tangent.z = inverse * contact->tangent.z;
    }
    contact->tangent_length = length;
}
