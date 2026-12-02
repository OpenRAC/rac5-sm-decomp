/* USA Metalis and Dayni Moon, 220 bytes each.
 * The default pinned link is exact in Metalis and differs at +0x14 in
 * Dayni Moon. A placement-local binding to the accepted direction helper
 * reproduces both bodies. Reopen when the reviewed call row is integrated.
 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Axis;

typedef struct {
    Axis right;
    Axis up;
    Axis forward;
} Axes;

struct O;
extern int func_1BCFD0(struct O *object, float *distance, float *direction);

int func_1BD108(struct O *object)
{
    Axes *axes = (Axes *)object;
    float direction[2];
    float distance;
    float along;
    float across;

    if (func_1BCFD0(object, &distance, direction) == 0)
        return 0;
    if (distance <= 3.5f) {
        along = axes->forward.x * direction[0] + axes->forward.z * direction[1];
        if (along >= 0.70710677f)
            return 3;
        if (along < -0.5f)
            return 2;
        across = direction[0] * axes->right.x + direction[1] * axes->right.z;
        if (across > 0.0f)
            return 4;
        return 5;
    }
    return 1;
}
