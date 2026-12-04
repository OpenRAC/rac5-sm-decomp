/* USA LEVEL_08.REL 0x1B6580.
 * Profile gnu-ee-trial linked 852/896 bytes.
 * 169 differing words, starting at +0x10.
 * Next trial. Compare the exact lifetime of the random-vector temporaries and
 * whether the six fallback paths use division-profile padding.
 */

typedef struct {
    float right[3], right_w;
    float up[3], up_w;
    float forward[3], forward_w;
    float position[3], position_w;
    char pad40[0x18];
    float *rotation;
    char pad5C[0x14];
    float timer;
} Spawn;

extern float D_0026F55C;
extern Spawn *func_0844E0(void *, unsigned int, const void *, int);
extern void func_138660(float *, float *, float *, float *);
extern void func_135320(void *, float *, float);
extern int rand(void);
extern float cosf(float);
extern float sqrtf(float);

static inline void random_axis(float axis[3])
{
    float angle, x, y, scale;

    axis[2] = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239952907e-9f - 3.1415927410125732f;
    x = cosf(angle);
    y = sqrtf(1.0f - x * x);
    if (angle < 0.0f) {
        y = -y;
    }
    scale = sqrtf(1.0f - axis[2] * axis[2]);
    axis[0] = x * scale;
    axis[1] = y * scale;
}

Spawn *func_1B6580(void *class)
{
    Spawn *spawn = func_0844E0(class, 0x1AA45D34, 0, 0xFF);
    float *rotation;
    float axis[3];
    float spin;

    random_axis(spawn->forward);
    random_axis(spawn->up);
    func_138660(spawn->right, spawn->up, spawn->forward, spawn->up);
    rotation = spawn->rotation;
    spawn->position[1] = D_0026F55C + 60.0f;
    random_axis(axis);
    spin = (float)rand() * 4.656612873077393e-10f * 0.20943953096866608f
         + 0.20943953096866608f;
    func_135320(rotation, axis, spin);
    spawn->forward_w = 0.0f;
    spawn->timer = 1.0f;
    spawn->right_w = 0.0f;
    spawn->up_w = 0.0f;
    spawn->position_w = 1.0f;
    return spawn;
}
