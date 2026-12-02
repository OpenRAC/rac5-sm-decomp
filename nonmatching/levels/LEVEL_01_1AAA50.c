/* USA LEVEL_01.REL, gnu-ee-trial-divpad / gnu-ee-trial, -O2 -G0.
 * 640/652 linked bytes, 153 differing words, first difference +0x0.
 * Reopening condition: Test separating the per-element cursor from the bolt-state fields live across the damage call.
 */

/* ShieldChargerBolt update. A finished element can retire the bolt. */
typedef struct BoltPoint {
    float x;
    float y;
    float z;
} BoltPoint;

typedef struct BoltObject BoltObject;

typedef struct BoltCallbacks {
    char pad_00[0x20];
    int (*damage)(BoltObject *, int, int, BoltPoint *, BoltPoint *, BoltObject *, float);
} BoltCallbacks;

typedef struct BoltElement {
    char pad_00[0x30];
    signed char state;
    char pad_31[0xB];
} BoltElement;

typedef struct BoltState {
    BoltObject *owner;
    BoltObject *target;
    BoltElement element[3];
    BoltPoint position;
    BoltPoint target_point;
    unsigned char delivered;
} BoltState;

struct BoltObject {
    char pad_00[0x30];
    BoltPoint position;
    char pad_3C[4];
    BoltCallbacks *callbacks;
    char pad_44[0x14];
    BoltState *state;
};

typedef struct BoltDamage {
    int kind;
    float amount;
    int element;
    int hit_class;
} BoltDamage;

extern BoltDamage D_00218D58[];
extern int func_015D88(BoltObject *owner, int gadget, BoltObject *target, int result);
extern int func_0252D8(int gadget, int player);
extern void func_06DF88(BoltElement *element);
extern void func_07C670(BoltObject *object, int notify);
extern void func_0807B0(BoltObject *object, BoltPoint *point, int first, int second);
extern int func_1AACE0(BoltObject *object);
extern float sqrtf(float value);

void func_1AAA50(BoltObject *object)
{
    BoltState *state = object->state;
    BoltElement *element;
    unsigned int i;
    int upgrade;

    if (!func_1AACE0(state->target)) {
        if (!state->delivered)
            goto retire;
    } else if (!state->delivered) {
        func_0807B0(state->target, &state->target_point, 0, 0);
    }

    state->position.x = state->owner->position.x;
    state->position.y = state->owner->position.y;
    state->position.z = state->owner->position.z;
    state->position.y += 0.5f;
    upgrade = func_0252D8(7, -1);
    element = state->element;
    for (i = 0; i < 3; ++i, ++element) {
        func_06DF88(element);
        if (element->state == 1 && !state->delivered) {
            BoltPoint direction;
            BoltObject *target = state->target;
            float length_squared;
            int result = -1;

            direction.x = object->position.x - target->position.x;
            direction.y = object->position.y - target->position.y;
            direction.z = object->position.z - target->position.z;
            length_squared = direction.x * direction.x + direction.y * direction.y +
                             direction.z * direction.z;
            if (!(length_squared < 2.3841858e-7f)) {
                float inverse_length = 1.0f / sqrtf(length_squared);

                direction.x *= inverse_length;
                direction.z *= inverse_length;
                direction.y *= inverse_length;
            }

            target = state->target;
            if (target->callbacks->damage) {
                BoltDamage *entry = &D_00218D58[upgrade + 0xDF];
                float amount;

                if (entry->kind < 0)
                    amount = entry->amount;
                else if (entry->kind < 2)
                    amount = entry->amount;
                else if (entry->kind == 2)
                    amount = entry->amount * 0.5f;
                else
                    amount = entry->amount;
                result = target->callbacks->damage(target, entry->element, entry->hit_class,
                                                   &target->position, &direction, object, amount);
            }
            func_015D88(state->owner, 7, state->target, result);
            state->delivered = 1;
        } else if (element->state == 3) {
            goto retire;
        }
    }
    return;

retire:
    func_07C670(object, 1);
}
