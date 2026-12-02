/* USA LEVEL_07.REL 0x19EB08, 420-byte candidate.
 * pinned/gnu-ee-trial at -O2 -G0 linked 328 bytes with
 * 105 differing words, first at +0x0.
 * Recover the 1034E0 record declaration and the pointer-based induction before retrying the repeated component stores.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 forward;
    float pad0C;
    Vec3 left;
    float pad1C;
    Vec3 up;
    float pad2C;
    Vec3 pos;
} Basis;

typedef struct {
    Vec3 position;
    float scale;
    float a, b, c;
    const void *data;
} Emission;

typedef struct Manager Manager;
extern const Vec3 D_00239BB0[21];
extern const char D_003AC768[];
extern Manager *D_003AC7A0;
extern void func_1034E0(Manager *manager, Emission *emission, int count, float a, float b);

void func_19EB08(Basis *basis)
{
    Emission request;
    const Vec3 *offset = D_00239BB0;
    unsigned int i;

    request.scale = 0.1f;
    request.c = 1.0f;
    request.b = -1.0f;
    request.data = D_003AC768;
    request.a = 1.0f;

    for (i = 0; i < 21; ++i, ++offset) {
        float x = offset->x;
        float y = offset->y;
        float z = offset->z;

        request.position.x = basis->pos.x + basis->forward.x * x;
        request.position.y = basis->pos.y + basis->forward.y * x;
        request.position.z = basis->pos.z + basis->forward.z * x;

        request.position.x += basis->left.x * y;
        request.position.y += basis->left.y * y;
        request.position.z += basis->left.z * y;

        request.position.x += basis->up.x * z;
        request.position.y += basis->up.y * z;
        request.position.z += basis->up.z * z;
        func_1034E0(D_003AC7A0, &request, 3, 0.0f, 0.0f);
    }
}
