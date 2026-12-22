/* RAC5 role
 * Symbol: func_172D88
 * Name: FindNearestVisibleTarget
 * Kind: descriptive
 * Subsystem: Targeting / Selection
 * Confidence: medium
 * Behavior: Looks for objects around the second object within the given
 *   range and returns the closest one that passes the range and line-of-sight
 *   check, or zero. The first valid object is always kept. After that, once an
 *   object outside the list of the first object has been seen, only objects on
 *   that list can replace the current choice.
 * Evidence: func_01A9D8 returns up to 32 objects near the position,
 *   func_172EF8 checks range and traces a ray while writing the distance, and
 *   func_1730E0 reports whether the object is in the counted list of the first
 *   object. The reason for the list preference is not known.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x172D88; one complete USA placement
 */

/* LEVEL_24.REL:0x172D88 */
extern unsigned int func_01A9D8(void *out, int capacity, const void *position, int include, int exclude, float range, int filter, int shape);
extern int func_172EF8(float *out, char *a, char *b, float r1, float r2);
extern int func_1730E0(char *a0, char *item);

char *func_172D88(char *a0, char *a1, float range, float limit)
{
    char *list[32];
    float d;
    float bestd;
    char *best;
    char *item;
    unsigned int n;
    unsigned int i;
    int flag;
    int r;

    n = func_01A9D8(list, 0x20, (float *)(a1 + 0x30), 0x129, 0x101, range, 2, 1);
    if (n == 0) {
        return 0;
    }
    flag = 0;
    bestd = 1.0e30f;
    best = 0;
    for (i = 0; i < n; i++) {
        item = list[i];
        d = 0.0f;
        if (func_172EF8(&d, a1, item, range, limit) == 0) {
            continue;
        }
        if (best == 0) {
            best = item;
            bestd = d;
            continue;
        }
        r = func_1730E0(a0, item);
        if (flag != 0) {
            if (r == 0) {
                continue;
            }
        } else {
            flag = 0;
            if (r == 0) {
                flag = 1;
            }
        }
        if (d < bestd) {
            best = item;
            bestd = d;
        }
    }
    return best;
}
