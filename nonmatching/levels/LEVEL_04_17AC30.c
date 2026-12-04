/* USA LEVEL_04.REL [0x17AC30, 0x17ADD8).
 * Also at LEVEL_08.REL [0x1862F0, 0x186498).
 */
typedef struct Actor Actor;

typedef struct {
    float x;
    float z;
} ContactVector;

typedef struct {
    float normal_sum;
    char pad_04[8];
    float tangent_length;
    ContactVector tangent;
} ContactState;

struct Actor {
    char pad_00[0x20];
    float normal[3];
    char pad_2C[0x19];
    unsigned char state;
    char pad_46[0x12];
    ContactState *contact;
    char pad_5C[0x14];
    float state_timer;
};

extern float sqrtf(float value);

void func_17AC30(Actor *actor, Actor *other, const ContactVector *delta,
                 const ContactVector *point, int replay)
{
    ContactState *contact = actor->contact;
    float projection;
    ContactVector tangent;
    float squared;
    float length = 0.0f;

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

    if (replay) {
        if (actor->state == 4)
            actor->state = 0;
    } else if (actor->state != 3) {
        if (contact->normal_sum < 0.0f) {
            actor->state = 0;
        } else {
            actor->state = 1;
            actor->state_timer = 15.0f;
        }
    }
}
