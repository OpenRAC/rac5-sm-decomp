/*
 * USA LEVEL_02.REL 0x1818D8. pinned GCC, GNU EE assembler, SN linker, -quiet -O2
 * -G0.
 * 676 of 776 bytes, 191 differing words, first changed byte +0x0.
 * Collision response uses the two actor pointers, a delta output and two FP
 * inputs. Contact comparison selects the first actor and tries the other on
 * rejection. The first epsilon literal is 1e-5f.
 * Recover the two original contact clears and their storage lifetimes. Recheck
 * ordered memset and sqrtf imports and movement callback inputs.
 */

typedef struct Body Body;
typedef struct {
    char pad00[0x28];
    void (*moved)(Body *);
} Callbacks;

typedef struct {
    char pad00[0x10];
    Callbacks *callbacks;
} Model;

struct Body {
    char pad00[0x20];
    float axis[3];
    char pad2c[4];
    float position[4];
    Model *model;
};

typedef struct {
    Body *body;
    unsigned char *contact;
} Pair;

extern void *memset(void *, int, unsigned int);
extern float sqrtf(float);
extern int func_031128(unsigned char *, float *, int, float);

void func_1818D8(Pair *first, Pair *second, float delta[2], float distance_sq, float separation)
{
    float first_delta[2], second_delta[2];
    float first_sq, second_sq;
    float shift_x, shift_z, distance, factor;
    float position[4];
    Pair *other;
    Body *body;
    void (*moved)(Body *);

    memset(first_delta, 0, sizeof(first_delta));
    first_delta[0] = ((float *)first->contact)[0] - first->body->position[0];
    first_delta[1] = ((float *)first->contact)[1] - first->body->position[2];
    first_sq = first_delta[0] * first_delta[0] + first_delta[1] * first_delta[1];

    memset(second_delta, 0, sizeof(second_delta));
    second_delta[0] = ((float *)second->contact)[0] - second->body->position[0];
    second_delta[1] = ((float *)second->contact)[1] - second->body->position[2];
    second_sq = second_delta[0] * second_delta[0] + second_delta[1] * second_delta[1];

    if (distance_sq > 1e-5f) {
        distance = sqrtf(distance_sq);
        factor = (separation - distance) / distance;
        delta[1] *= factor;
        delta[0] *= factor;
    } else {
        delta[0] = separation * first->body->axis[0];
        delta[1] = separation * first->body->axis[2];
    }

    if (first_sq < second_sq) {
        shift_x = delta[0];
        shift_z = delta[1];
        other = first;
        first = second;
    } else {
        shift_x = -delta[0];
        shift_z = -delta[1];
        other = second;
    }

    body = first->body;
    position[0] = body->position[0] + shift_x;
    position[1] = body->position[1];
    position[2] = body->position[2] + shift_z;
    position[3] = body->position[3];
    if (func_031128(first->contact, position, 1, 0.75f)) {
        body = first->body;
        body->position[0] = position[0];
        body->position[1] = position[1];
        body->position[2] = position[2];
        body->position[3] = position[3];
        moved = body->model->callbacks->moved;
        if (moved != 0)
            moved(body);
        return;
    }

    body = other->body;
    position[0] = body->position[0] - shift_x;
    position[1] = body->position[1];
    position[2] = body->position[2] - shift_z;
    position[3] = body->position[3];
    if (func_031128(other->contact, position, 1, 0.75f)) {
        body = other->body;
        body->position[0] = position[0];
        body->position[1] = position[1];
        body->position[2] = position[2];
        body->position[3] = position[3];
        moved = body->model->callbacks->moved;
        if (moved != 0)
            moved(body);
    }
}
