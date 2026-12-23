/* RAC5 role
 * Symbol: func_1619C8
 * Name: Drone01::update
 * Kind: inferred
 * Subsystem: Actors / Drone
 * Confidence: medium
 * Behavior: Per-frame update of a drone's effects. It takes the matrix of
 *   bone 0, draws a trail of sprites along it with a color blend that follows
 *   the tick counter, and calls func_161C50 with the same matrix. When the
 *   flag at 0x68 is set it throws up to three pieces from three bones, each in
 *   a random direction, stops early when a piece cannot be created, and starts
 *   one more object at the first of these bones.
 * Evidence: The accepted activate function of the Drone01 class installs
 *   this function as the update callback. func_162B90 is the accepted sprite
 *   trail, func_1BFB10 spawns an object from two parameter records and a key,
 *   and func_1629A8 launches an object in a random direction. What func_161C50
 *   draws was not examined.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1619C8; one complete USA placement
 */

/* LEVEL_03.REL:0x1619C8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    char pad_00[0x66];
    unsigned char reversed;
    unsigned char tick;
    unsigned char exploded;
} DroneState;

typedef struct {
    Matrix matrix;
    char pad_40[0x18];
    DroneState *state;
} Drone;

extern int D_00238F58[];
extern int D_00238F68[];
extern char D_00238F78[];
extern char D_00238F90[];

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern float func_07CC90(Drone *drone, Matrix *out, int bone);
extern float func_07CD98(Drone *drone, Matrix *out, int bone);
extern void func_123310(Matrix *out, Matrix *a, Matrix *b);
extern void func_161C50(Drone *drone, Matrix *matrix);
extern void func_1629A8(int drone, int matrix);
extern void func_162B90(void *drone, float *direction, float *start, float blend, int reversed);
extern void *func_1BFB10(char *config, char *parameters, int key, Matrix *matrix, Vec3 *direction);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void RandomDirection(Vec3 *out)
{
    float angle;
    float cosine;
    float sine;
    float radius;

    out->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.9258361651867267e-09f - 3.1415927410125732f;
    cosine = cosf(angle);
    sine = Sqrt(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    radius = Sqrt(1.0f - out->z * out->z);
    out->x = cosine * radius;
    out->y = sine * radius;
}

void func_1619C8(Drone *drone)
{
    DroneState *state = drone->state;
    Matrix matrix;
    Matrix piece;
    Vec3 direction;
    unsigned int i;

    func_07CD98(drone, &matrix, 0);
    func_162B90(drone, &matrix.right.x, &matrix.position.x, state->tick / 30.0f, state->reversed != 0);
    func_161C50(drone, &matrix);
    if (state->exploded) {
        for (i = 0; i < 3; i++) {
            func_07CC90(drone, &piece, D_00238F68[i]);
            func_123310(&piece, &piece, &drone->matrix);
            RandomDirection(&direction);
            if (!func_1BFB10(D_00238F90, D_00238F78, D_00238F58[i], &piece, &direction))
                break;
        }
        func_07CC90(drone, &piece, D_00238F68[0]);
        func_123310(&piece, &piece, &drone->matrix);
        func_1629A8((int)drone, (int)&piece);
    }
}
