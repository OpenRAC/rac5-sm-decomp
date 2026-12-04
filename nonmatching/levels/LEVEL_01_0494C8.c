/* USA LEVEL_01.REL 0x0494C8, 692-byte retail body.
 * pinned, gnu-ee-trial, -quiet -O2 -G0.
 * Linked 516 bytes with 170 differing words,
 * first difference +0x0 in LEVEL_01.
 * Recover the retail planar-component lifetimes across the two direct calls
 * and the callback before reworking the shared height correction.
 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad0[0x30];
    Vec4 position;
    char pad40[0xc0];
    short state;
    char pad102[0x66];
    void *support;
    char pad16c[0x170];
    float stored_y[2];
    float vertical_speed;
    char pad2e8[0xc];
    Vec4 up;
    char pad304[0xce4];
    void (*adjust)(Vec4 *, Vec4 *);
} Actor;

extern int func_038A38(Actor *);
extern void func_01F5C8(Vec4 *, int, int, float);

void func_0494C8(Actor *actor, int layers, int filter, float distance,
                 float radius, float extra_radius)
{
    Vec4 test;
    float before, projected, height;
    Vec4 *up = &actor->up;

    test.x = actor->position.x + distance * up->x;
    test.y = actor->position.y + distance * up->y;
    test.z = actor->position.z + distance * up->z;
    test.w = radius;
    if (func_038A38(actor) == 0 && actor->support != 0)
        test.w += extra_radius;
    func_01F5C8(&test, layers, filter, test.w);
    if (actor->adjust != 0)
        actor->adjust(&test, up);

    before = (actor->position.x * up->x + actor->position.y * up->y)
            + actor->position.z * up->z;
    projected = (test.x * up->x + test.y * up->y) + test.z * up->z;
    actor->position.x = test.x - projected * up->x;
    actor->position.y = test.y - projected * up->y;
    actor->position.z = test.z - projected * up->z;

    height = before;
    if (actor->state != 0x1b) {
        float resolved = projected - distance;
        if (actor->support != 0) {
            height = resolved;
        } else if (before < resolved) {
            actor->position.x += resolved * up->x;
            actor->position.y += resolved * up->y;
            actor->position.z += resolved * up->z;
            actor->vertical_speed = 0.0f;
            actor->stored_y[1] = actor->position.y;
            actor->stored_y[0] = actor->position.y;
            return;
        }
    }
    actor->position.x += height * up->x;
    actor->position.y += height * up->y;
    actor->position.z += height * up->z;
}
