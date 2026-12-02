/* LEVEL_04:0x17CCB0, 532 retail bytes. Apply a two-axis contact impulse.
 * Resume with a pinned link, checking square-root fallback, division
 * spacing and the local threshold and helper bindings in both placements. */
typedef struct Vec2 {
    float x, y;
} Vec2;

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Obj Obj;

typedef struct OwnerLink {
    Obj *owner;
} OwnerLink;

typedef struct ModelState {
    unsigned char reserved_00[8];
    float height;
} ModelState;

typedef struct ContactState {
    float speed;
    unsigned char reserved_04[8];
    float impulse_length;
    Vec2 direction;
    unsigned char reserved_18[0x26];
    unsigned char phase;
} ContactState;

struct Obj {
    unsigned char reserved_00[0x20];
    Vec3 axis;
    unsigned char reserved_2c[0x19];
    unsigned char state;
    unsigned char reserved_46[2];
    ModelState *model;
    unsigned char reserved_4c[8];
    OwnerLink *link;
    ContactState *contact;
    unsigned char reserved_5c[0x14];
    float timer;
};

extern const float D_00244A40;
extern void func_1E5B18(Obj *actor, Obj *owner, Obj *other,
                        const Vec2 *point, float weight);
extern float sqrtf(float);

void func_17CCB0(Obj *actor, Obj *other, const Vec2 *impulse,
                 const Vec2 *point, int begin)
{
    OwnerLink *link = actor->link;
    ContactState *contact = actor->contact;
    Vec2 lateral;
    float axial;
    float length_squared;
    float length;

    if (begin) {
        if (contact->phase == 3 && D_00244A40 <= actor->model->height &&
            actor->state != 3) {
            func_1E5B18(actor, link->owner, other, point, 1.0f);
        }
        if (actor->state == 4) {
            actor->state = 0;
        }
    } else if (actor->state != 3) {
        if (contact->speed < 0.0f) {
            actor->state = 0;
        } else {
            actor->state = 1;
            actor->timer = 15.0f;
        }
    }

    axial = actor->axis.x * impulse->x + actor->axis.z * impulse->y;
    contact->speed += axial;
    lateral.x = impulse->x + actor->axis.x * -axial;
    lateral.y = impulse->y + actor->axis.z * -axial;
    contact->direction.x = lateral.x + contact->direction.x * contact->impulse_length;
    contact->direction.y = lateral.y + contact->direction.y * contact->impulse_length;
    length_squared = contact->direction.x * contact->direction.x
                   + contact->direction.y * contact->direction.y;
    length = 0.0f;
    if (!(length_squared < 2.384185791015625e-07f)) {
        float inverse;

        length = sqrtf(length_squared);
        inverse = 1.0f / length;
        contact->direction.x = inverse * contact->direction.x;
        contact->direction.y = inverse * contact->direction.y;
    }
    contact->impulse_length = length;
}
