/* Provisional C reconstruction.
 * LEVEL_10.REL 0x145E28 1132/1132 bytes, first differing word +0x0, 262 differing words.
 * Profile pinned, assembler gnu-ee-trial, -quiet -O2 -G0.
 * Revisit early live ranges and first divergent prologue word. The division-padding route made this source longer. Coordinate the pointer-result declaration separately.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 x, y, z, position;
} Matrix;

typedef struct {
    char pad00[0x24];
    unsigned int key;
    char pad28[0x44 - 0x28];
} ClassRecord;

typedef struct {
    char pad00[0x34];
    ClassRecord *classes;
    unsigned int classCount;
} Level;

typedef struct {
    Vec3 velocity;
    void *owner;
} LocalState;

typedef struct Moby {
    char pad00[0x58];
    LocalState *state;
    char pad5C[0x70 - 0x5C];
    float timer;
} Moby;

extern Level *D_0020F9F0;
extern Vec3 D_00220E08;
extern float D_00220DF8[];
extern int D_0020FE74, D_0020FE78, D_0020FE7C;

extern float func_026708(void);
extern Moby *func_07CB88(ClassRecord *, unsigned int, Matrix *, int);
extern void *memset(void *, int, unsigned int);
extern void func_0DE768(float, float, int, unsigned int, Moby *, Vec4 *, int,
                        float, float, float);
extern void func_0DC668(int, const Vec3 *, const float *, unsigned int,
                        unsigned int, float, float, float, float, float,
                        void *, int, int);

Moby *func_145E28(void *owner, Vec3 *position, Vec3 *direction)
{
    Matrix transform;
    Vec4 params;
    float rate, speed;
    ClassRecord *record = 0;
    unsigned int i;
    Moby *spawn;

    rate = 30.0f / func_026708();
    transform.x.x = D_00220E08.y * direction->z - D_00220E08.z * direction->y;
    transform.x.y = D_00220E08.z * direction->x - D_00220E08.x * direction->z;
    transform.x.z = D_00220E08.x * direction->y - D_00220E08.y * direction->x;
    transform.x.w = 0.0f;
    transform.y.x = D_00220E08.x;
    transform.y.y = D_00220E08.y;
    transform.y.z = D_00220E08.z;
    transform.y.w = 0.0f;
    transform.z.x = direction->x;
    transform.z.y = direction->y;
    transform.z.z = direction->z;
    transform.z.w = 0.0f;
    transform.position.x = position->x;
    transform.position.y = position->y;
    transform.position.z = position->z;
    transform.position.w = 1.0f;
    speed = 25.0f / rate;
    for (i = 0; i < D_0020F9F0->classCount; i++) {
        if (D_0020F9F0->classes[i].key == 0xB5E76E00U) {
            record = &D_0020F9F0->classes[i];
            break;
        }
    }
    if (record == 0) {
        return 0;
    }
    spawn = func_07CB88(record, 0xB5E76E00U, &transform, 0xFF);
    if (spawn == 0) {
        return 0;
    }

    spawn->state->velocity.x = speed * direction->x;
    spawn->state->velocity.y = speed * direction->y;
    spawn->state->velocity.z = speed * direction->z;
    spawn->timer = 0.0f;
    spawn->state->owner = owner;
    memset(&params, 0, sizeof(params));

    func_0DE768(0.5f, 0.3f, D_0020FE74, 0xFF4080FFU, spawn, &params, 0, -1.0f, 0.0f, 0.0f);
    func_0DE768(0.15f, 0.0f, D_0020FE78, 0xFFFFFFFFU, spawn, &params, 0, -1.0f, 0.0f, 0.0f);
    func_0DE768(0.25f, -0.6f, D_0020FE7C, 0xFF4080FFU, spawn, &params, 0, -1.0f, 0.0f, 0.0f);
    func_0DE768(0.25f, 0.6f, D_0020FE7C, 0xFF4080FFU, spawn, &params, 0, -1.0f, 0.0f, 0.0f);
    func_0DC668(0, position, D_00220DF8, 0xFF4080FFU, 0x204080U, 0.0f, 0.3f, 0.28f, 0.0f, 0.2f, 0, 1, 11);
    func_0DC668(0, position, D_00220DF8, 0xFF4080FFU, 0x204080U, 0.0f, 0.25f, 0.28f, 0.0f, -0.1f, 0, 1, 9);
    func_0DC668(0, position, D_00220DF8, 0xFF4080FFU, 0xFF4080FFU, 0.0f, 0.28f, 0.14f, 0.0f, 0.2f, 0, 1, 11);
    func_0DC668(1, position, D_00220DF8, 0xFF4080FFU, 0x204080U, 0.0f, 0.5f, 0.28f, 0.0f, -0.1f, 0, 3, 9);
    return spawn;
}
