/* Chooses a visible candidate using distance and a latched membership test.
 * USA LEVEL_24.REL at 0x172D88. pinned/gnu-ee-trial with -O2 -G0.
 * LEVEL_24.REL at 0x172D88, 356/364 bytes, 83 differing words, first at
 * +0x8.
 * The query uses seven integer or pointer inputs and the range in the first
 * FP argument. Reopen with the pointer-return contract and the allocation of
 * the membership flag across iterations.
 */
typedef struct Obj172EF8 {
    char pad0[0x30];
    float position[3];
} Obj172EF8;

struct Obj22;

extern unsigned int func_01A9D8(Obj172EF8 **out, int capacity, float *position,
                               int filter, int mask, int kind, int enabled, float range);
extern int func_172EF8(float *distance, Obj172EF8 *origin, Obj172EF8 *candidate,
                        float range, float minimum);
extern int func_1730E0(struct Obj22 *owner, int candidate);

int func_172D88(int owner, void *object, float range, float minimum)
{
    Obj172EF8 *origin = object;
    Obj172EF8 *candidates[32];
    unsigned int count = func_01A9D8(candidates, 32, origin->position,
                                     0x129, 0x101, 2, 1, range);
    unsigned int i;
    Obj172EF8 *best = 0;
    float bestDistance = 1.0e30f;
    int prefer = 0;

    if (count == 0)
        return 0;
    for (i = 0; i < count; ++i) {
        Obj172EF8 *candidate = candidates[i];
        float distance = 0.0f;
        int listed;

        if (func_172EF8(&distance, origin, candidate, range, minimum) == 0)
            continue;
        if (best == 0) {
            best = candidate;
            bestDistance = distance;
            continue;
        }
        listed = func_1730E0((struct Obj22 *)owner, (int)candidate);
        if (prefer == 0) {
            if (listed == 0)
                prefer = 1;
        } else if (listed == 0) {
            continue;
        }
        if (distance < bestDistance) {
            best = candidate;
            bestDistance = distance;
        }
    }
    return (int)best;
}
