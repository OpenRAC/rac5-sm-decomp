/* USA LEVEL_16.REL 0x171B40, 808-byte body.
 * Measured pinned links 680 bytes with 200 differing words.
 * The first differing byte is at +0x0.
 * Recover the original vector normalization and transformation helpers so their live temporaries and fallback scheduling can be measured.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Obj Obj;
typedef struct Emitter Emitter;

typedef struct {
    Obj *target;
    char padding04[0xc];
    unsigned char spawned;
} State;

typedef struct {
    char padding00[4];
    void *templateData;
} Config;

struct Obj {
    Vec4 basis[3];
    Vec4 position;
    char padding40[0x14];
    Config *config;
    State *data;
};

extern Vec3 D_001CCD48;
extern Vec3 D_001D7988, D_001D7998;
extern float sqrtf(float lengthSquared);
extern void func_1044F0(Vec4 *out, Obj *obj, Vec3 *local);
extern Emitter *func_172340(void *parent, Obj *source, void *templateData);

void func_171B40(Obj *obj)
{
    State *state = obj->data;
    Obj *target = state->target;
    Config *config = obj->config;
    Vec4 matrix[4];
    const float minimum = 2.384185791015625e-7f;
    float x, z, lengthSquared;

    if (target) {
        float dx = target->position.x - obj->position.x;
        float dy = target->position.y - obj->position.y;
        float dz = target->position.z - obj->position.z;
        float horizontal = sqrtf(dx * dx + dz * dz);
        x = horizontal * obj->basis[2].x;
        z = horizontal * obj->basis[2].z;
        lengthSquared = x * x + dy * dy + z * z;
        if (!(lengthSquared < minimum)) {
            float scale = 1.0f / sqrtf(lengthSquared);
            x *= scale;
            z *= scale;
        }
    } else {
        x = obj->basis[2].x;
        z = obj->basis[2].z;
    }

    matrix[0].x = D_001CCD48.y * z - D_001CCD48.z * 0.0f;
    matrix[0].y = D_001CCD48.z * x - D_001CCD48.x * z;
    matrix[0].z = D_001CCD48.x * 0.0f - D_001CCD48.y * x;
    lengthSquared = matrix[0].x * matrix[0].x + matrix[0].y * matrix[0].y +
                    matrix[0].z * matrix[0].z;
    if (!(lengthSquared < minimum)) {
        float scale = 1.0f / sqrtf(lengthSquared);
        matrix[0].x *= scale;
        matrix[0].y *= scale;
        matrix[0].z *= scale;
    }
    matrix[0].w = 0.0f;
    matrix[1].x = matrix[0].z * 0.0f - z * matrix[0].y;
    matrix[1].y = z * matrix[0].x - x * matrix[0].z;
    matrix[1].z = x * matrix[0].y - matrix[0].x * 0.0f;
    matrix[1].w = 0.0f;
    matrix[2].x = x;
    matrix[2].y = 0.0f;
    matrix[2].z = z;
    matrix[2].w = 0.0f;
    matrix[3].w = 1.0f;

    func_1044F0(&matrix[3], obj, &D_001D7988);
    func_172340(matrix, obj, config->templateData);
    func_1044F0(&matrix[3], obj, &D_001D7998);
    func_172340(matrix, obj, config->templateData);
    state->spawned = 1;
}
