/* USA LEVEL_02.REL at 0x1A4BF8. 468 of 496 bytes linked. The first differing
 * word is +0x0. Recover the two quaternion stack slots and check camera
 * callback typing at the accepted setter.
 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Quat {
    float x, y, z, w;
} Quat;

typedef struct Matrix4 {
    Quat row[4];
} Matrix4;

typedef struct CameraParent {
    char reserved_00[0x20];
    Quat rotation;
    Vec3 position;
} CameraParent;

typedef struct CameraActor {
    Matrix4 matrix;
    char reserved_40[5];
    unsigned char state;
    char reserved_46[0xE];
    CameraParent *parent;
    char reserved_58[0x18];
    float elapsed;
} CameraActor;

typedef Matrix4 *(*CameraUpdate)(float *, float *, int, void *);

extern const Quat D_0023B4D8;
extern void func_129058(Quat *out, const Quat *start, const Quat *end, float time);
extern void func_129220(Matrix4 *matrix, const Quat *rotation);
extern void func_001088(int system, CameraUpdate update, void *data);
extern Matrix4 *func_003008(float *first, float *second, int system, void *data);
extern void func_082F58(void *actor, int notify);

Matrix4 *func_1A4BF8(float *first, float *second, int system, void *data)
{
    CameraActor *actor = data;
    CameraParent *parent = actor->parent;
    Vec3 relative;
    Quat rotation;

    if (actor->state == 1) {
        actor->elapsed += 1.0f;
        relative.x = actor->matrix.row[3].x;
        relative.y = actor->matrix.row[3].y;
        relative.z = actor->matrix.row[3].z;
        if (actor->elapsed <= 5.0f) {
            func_129058(&rotation, &parent->rotation, &D_0023B4D8, actor->elapsed / 5.0f);
            func_129220(&actor->matrix, &rotation);
        }
        if (actor->elapsed <= 12.0f) {
            actor->matrix.row[3].x = relative.x + parent->position.x;
            actor->matrix.row[3].y = relative.y + parent->position.y;
            actor->matrix.row[3].z = relative.z + parent->position.z;
        }
    } else if (actor->state == 3) {
        actor->elapsed += 1.0f;
        relative.x = actor->matrix.row[3].x;
        relative.y = actor->matrix.row[3].y;
        relative.z = actor->matrix.row[3].z;
        func_129058(&rotation, &D_0023B4D8, &parent->rotation, actor->elapsed / 15.0f);
        func_129220(&actor->matrix, &rotation);
        actor->matrix.row[3].x = relative.x + parent->position.x;
        actor->matrix.row[3].y = relative.y + parent->position.y;
        actor->matrix.row[3].z = relative.z + parent->position.z;
        if (15.0f <= actor->elapsed) {
            func_001088(0, func_003008, 0);
            func_082F58(actor, 1);
        }
    }

    return &actor->matrix;
}
