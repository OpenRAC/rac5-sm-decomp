/* RAC5 role
 * Symbol: func_12AD68
 * Name: Level01SkyController_Update
 * Kind: descriptive
 * Subsystem: Sky / Controller
 * Confidence: high
 * Behavior: Update callback of the Pokitaru sky controller. It advances the
 *   sky angle by a fixed step, builds a rotation matrix scaled by 0.01, gives
 *   the matrix to sky slot 1 and a zero position to every other slot, and
 *   queues the draw function for the object.
 * Evidence: The body is the update callback of the class
 *   Level01SkyController in the class callback table. func_013EB8 and
 *   func_013F78 write a matrix and a position into a sky slot, func_013EA8
 *   returns the slot count, and func_0735D0 queues func_12AE58 with the
 *   object.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x12AD68; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x12AD68 */
typedef struct {
    float m[16];
} Matrix;

typedef struct {
    float f_00;
    float f_04;
    float f_08;
    float f_0C;
    float f_10;
    float f_14;
    float f_18;
    float f_1C;
    float f_20;
    float f_24;
    float f_28;
} Mat;

typedef struct {
    float f[16];
} Block;

typedef struct {
    float f0;
    float f4;
    float f8;
} S;

typedef struct {
    float basis[3][4];
    S translation;
    float w;
} SkyTransform;

typedef union {
    Matrix matrix;
    Mat scale_rows;
    Block block;
    SkyTransform transform;
} SkyMatrix;

typedef struct {
    char pad00[4];
    float angle;
} State;

typedef struct Object {
    char pad00[0x54];
    State *state;
} Object;

extern void func_0FD030(Matrix *matrix, float angle);
extern void func_0FFDF0(int unused, Mat *matrix, float x, float y, float z);
extern unsigned int func_013EA8(void);
extern void func_013EB8(unsigned int slot, Block *matrix);
extern void func_013F78(unsigned int slot, S *position);
extern int func_0735D0(unsigned int first, unsigned int second, unsigned int third);
extern void func_12AE58(void);

void func_12AD68(Object *object)
{
    SkyMatrix matrix;
    int count;
    int i;
    float angle = object->state->angle + 0.0005555666866712272f;

    object->state->angle = angle;
    func_0FD030(&matrix.matrix, angle);
    func_0FFDF0(0, &matrix.scale_rows, 0.01f, 0.01f, 0.01f);
    matrix.transform.translation.f0 = 0.0f;
    matrix.transform.translation.f4 = 0.0f;
    matrix.transform.translation.f8 = 0.0f;
    count = func_013EA8();
    for (i = 0; i < count; ++i) {
        if (i == 1)
            func_013EB8(i, &matrix.block);
        else
            func_013F78(i, &matrix.transform.translation);
    }
    func_0735D0((unsigned int)object, (unsigned int)func_12AE58, 0);
}
