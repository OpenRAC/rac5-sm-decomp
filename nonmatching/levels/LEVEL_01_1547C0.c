/* USA LEVEL_01.REL at 0x1547C0. Retained C candidate.
 * Pinned link: 308 of 300 bytes, 72 differing words, first at +0x0.
 * Reopen when this check is possible. Resolve the axis lifetimes across the trigonometric fallback and effect call.
 */
typedef struct {
    float x, y, z;
} Vec3;

extern int rand(void);
extern float cosf(float);
extern float sqrtf(float);
extern void func_127598(Vec3 *up, Vec3 *left, const Vec3 *dir);
extern void func_153FC0(int type, const Vec3 *position, const void *config,
                        const Vec3 *up, const Vec3 *left, const Vec3 *direction);
extern const char D_00217E58[];

void func_1547C0(int type, const Vec3 *position)
{
    Vec3 direction;
    Vec3 up;
    Vec3 left;
    Vec3 forward;
    float angle = ((float)rand() * 4.656612873077392578125e-10f) * 6.2831855f + -3.1415927f;
    float cosine = cosf(angle);
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    direction.x = sine;
    direction.y = 0.0f;
    direction.z = cosine;
    func_127598(&up, &left, &direction);
    forward = direction;
    func_153FC0(type, position, D_00217E58, &up, &left, &forward);
}
