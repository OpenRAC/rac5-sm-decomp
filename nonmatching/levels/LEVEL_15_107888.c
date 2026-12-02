/* USA LEVEL_15 and LEVEL_21 at 0x107888. Measured 2 December 2026.
 * gnu-ee-trial-divpad, gnu-ee-trial assembler, -quiet -O2 -G0.
 * Linked 708 of 732 bytes at each placement.
 * 174 differing words, first at +0x8.
 * Reopen after the following review.
 * Establish the storage identity of the two scaling values, then compare
 * the three vector stack slots and the normalization schedule.
 */

/* Updates a moving object's direction and transform and advances its timer. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 x, y, z, position;
} Matrix;

typedef struct {
    char pad00[0x18];
    float maxSpeed;
    float acceleration;
    char padAcceleration[0x10];
    float progressStep;
    char padStep[4];
    float spinScale;
} Config;

typedef struct {
    char pad00[8];
    unsigned char mode;
    char pad09;
    unsigned char flags;
    char pad0B;
    Vec3 travel;
    float progress;
    float speed;
    float timer;
    char pad24[0x18];
    Matrix frame;
    Matrix local;
    Matrix model;
    Matrix scaledModel;
    Matrix effectModel;
    char padMatrix[0x128];
    Vec3 targetDirection;
    float scale;
    char padScale[8];
    void *active;
    char padActive[4];
    Vec3 previousDirection;
    char padDirection[0x1B0];
    Config *config;
    char padConfig[0x148];
    float spin;
} Object;

extern Matrix D_002F3D98;
extern Vec3 D_0016FC58;
extern float D_002ED188;
extern float D_002ED9A8;
extern float sqrtf(float);
extern void func_0EABF0(Vec3 *out, Matrix *matrix, Vec3 *position);
extern void func_0E5BB8(Vec3 *out, Vec3 *prior, Vec3 *current, float weight, float damping);
extern void func_0EB9C8(Vec3 *x, Vec3 *y, Vec3 *z, Vec3 *up, Vec3 *fallback);
extern void func_0EC3A0(Matrix *out, Matrix *left, Matrix *right);
extern void func_0ECE10(int flags, Matrix *matrix, float x, float y, float z);
extern void func_0EC9F8(Matrix *out, void *unused, const Matrix *source,
                        float x, float y, float z);
extern void func_0ECD00(Matrix *out, void *unused, Matrix *source,
                        float x, float y, float z);

void func_107888(Object *obj)
{
    Config *cfg = obj->config;
    Matrix *world = &D_002F3D98;
    Vec3 travel;
    Vec3 desiredPosition;
    Vec3 delta;
    float lengthSquared;
    float progress;
    float speed;
    float scale;
    float effectScale;

    progress = obj->progress + cfg->progressStep;
    obj->progress = progress;
    travel.x = progress * obj->travel.x;
    travel.y = progress * obj->travel.y;
    travel.z = progress * obj->travel.z;
    func_0EABF0(&desiredPosition, world, &travel);

    delta.x = desiredPosition.x - obj->model.position.x;
    delta.y = desiredPosition.y - obj->model.position.y;
    delta.z = desiredPosition.z - obj->model.position.z;
    lengthSquared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    if (!(lengthSquared < 0.0000002384185791015625f)) {
        float inv = 1.0f / sqrtf(lengthSquared);
        obj->targetDirection.x = inv * delta.x;
        obj->targetDirection.y = inv * delta.y;
        obj->targetDirection.z = inv * delta.z;
    }

    func_0E5BB8(&obj->frame.z, &obj->previousDirection, &obj->targetDirection, 0.033333335f, D_002ED188);
    func_0EB9C8(&obj->frame.x, &obj->frame.y, &obj->frame.z, &world->y, &obj->frame.x);
    speed = obj->speed + cfg->acceleration;
    speed = (speed + cfg->maxSpeed - __builtin_fabsf(cfg->maxSpeed - speed)) * 0.5f;
    obj->speed = speed;
    obj->frame.position.x += obj->frame.z.x * speed;
    obj->frame.position.y += obj->frame.z.y * speed;
    obj->frame.position.z += obj->frame.z.z * speed;
    obj->spin = obj->speed * cfg->spinScale * 0.5f;

    func_0EC3A0(&obj->model, &obj->local, &obj->frame);
    scale = obj->scale;
    func_0ECE10(0, &obj->model, scale, scale, scale);
    func_0EC9F8(&obj->scaledModel, 0, &obj->model,
                D_0016FC58.x, D_0016FC58.y, D_0016FC58.z);
    effectScale = D_002ED9A8;
    func_0ECD00(&obj->effectModel, 0, &obj->scaledModel,
                effectScale, effectScale, effectScale);

    obj->timer -= 1.0f;
    if ((obj->flags & 2) && obj->timer < 0.0f) {
        obj->active = 0;
        obj->mode = 1;
    }
}
