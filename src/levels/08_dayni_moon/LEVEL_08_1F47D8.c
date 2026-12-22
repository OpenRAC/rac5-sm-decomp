/* RAC5 role
 * Symbol: func_1F47D8
 * Name: DamagePlayerInBox
 * Kind: descriptive
 * Subsystem: Moby / ThresherA
 * Confidence: high
 * Behavior: Tests whether the player stands inside a box fixed to an object.
 *   The player position is taken into the space of the object and compared
 *   with the box between the two given corners. When it is inside, the player
 *   receives the damage of the current level and difficulty slot, with the
 *   point on the middle plane of the object as the hit point and the object as
 *   the source.
 * Evidence: The update of the class ThresherA (LEVEL_08_1F44A8) and that of
 *   ThresherB (LEVEL_08_1F4DC0) call it with two fixed corners. func_12B7C0 is
 *   the box test, and func_040D98 forwards damage, element 2, hit class 1,
 *   point and source for the player record D_002843D0. D_00263A80 is read by
 *   level number, by the slot from func_0288B8 and by column 2, as in
 *   LEVEL_08_1C1E88.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1F47D8; one complete USA placement
 */

/* LEVEL_08.REL:0x1F47D8 */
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
    char pad_00[0x20];
    float values[8][4][4];
} DamageTable;

extern Matrix D_002843D0;
extern DamageTable D_00263A80;
extern int D_00264470;

extern void func_137BB8(Matrix *out, Matrix *matrix, int part);
extern void func_137108(Vec4 *out, Matrix *matrix, Vec4 *point);
extern int func_12B7C0(Vec4 *point, Vec4 *center, Vec4 *half);
extern int func_0288B8(void);
extern int func_040D98(float damage, int element, int hit_class, const float *point, const float *direction, void *source);

static __inline__ float GetDamage(int column)
{
    return D_00263A80.values[D_00264470 - 1][func_0288B8()][column];
}

static __inline__ void Middle(Vec4 *r, float *a, float *b)
{
    r->x = (a[0] + b[0]) * 0.5f;
    r->y = (a[1] + b[1]) * 0.5f;
    r->z = (a[2] + b[2]) * 0.5f;
}

static __inline__ void Sub(Vec4 *r, float *a, Vec4 *b)
{
    r->x = a[0] - b->x;
    r->y = a[1] - b->y;
    r->z = a[2] - b->z;
}

static __inline__ unsigned char IsInBox(Vec4 *point, float *low, float *high)
{
    Vec4 center;
    Vec4 half;

    Middle(&center, low, high);
    Sub(&half, high, &center);
    return (unsigned char)func_12B7C0(point, &center, &half);
}

void func_1F47D8(Matrix *object, float *low, float *high)
{
    Matrix inverse;
    Vec4 local;
    Matrix *player = &D_002843D0;
    Vec4 *position = &player->position;

    func_137BB8(&inverse, object, 0);
    func_137108(&local, &inverse, position);
    if (IsInBox(&local, low, high)) {
        Vec4 point;

        point.w = 1.0f;
        local.x = 0.0f;
        func_137108(&point, object, &local);
        func_040D98(GetDamage(2), 2, 1, &point.x, 0, object);
    }
}
