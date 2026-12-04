/* LEVEL_01.REL:0x015A10 chooses an endpoint along a two-dimensional detour. */
typedef struct {
    float x, y;
} Vec2;

extern float sqrtf(float);

static inline float dot(const Vec2 *a, const Vec2 *b)
{
    return a->x * b->x + a->y * b->y;
}

static inline float distance(const Vec2 *a, const Vec2 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;

    return sqrtf(x * x + y * y);
}

void func_015A10(Vec2 *out, const Vec2 *from, const Vec2 *to, const Vec2 *origin,
                 const Vec2 *forward, const Vec2 *side, float length, float width)
{
    Vec2 center, plus, minus, step, far_plus, far_minus;
    float plus_length, minus_length;
    float side_limit;

    center.x = origin->x + forward->x * length;
    center.y = origin->y + forward->y * length;
    if (dot(&center, forward) <= dot(to, forward)) {
        out->x = to->x;
        out->y = to->y;
        return;
    }

    plus.x = center.x + side->x * width;
    plus.y = center.y + side->y * width;
    side_limit = dot(to, side);
    if (dot(&plus, side) <= side_limit) {
        out->y = plus.y;
        out->x = plus.x;
        return;
    }

    minus.x = center.x + side->x * -width;
    minus.y = center.y + side->y * -width;
    if (side_limit <= dot(&minus, side)) {
        out->y = minus.y;
        out->x = minus.x;
        return;
    }

    step.x = length * -2.0f * forward->x;
    step.y = length * -2.0f * forward->y;
    far_plus.x = plus.x + step.x;
    far_plus.y = plus.y + step.y;
    plus_length = distance(from, &plus);
    plus_length += distance(to, &far_plus);

    far_minus.x = minus.x + step.x;
    far_minus.y = minus.y + step.y;
    minus_length = distance(from, &minus);
    minus_length += distance(to, &far_minus);

    if (plus_length < minus_length) {
        out->x = plus.x;
        out->y = plus.y;
    } else {
        out->x = minus.x;
        out->y = minus.y;
    }
}

/* USA REL, gnu-ee-trial-divpad -O2 -G0. 14 isolated placements.
 * Representative body 716/716 bytes, 46 differing words, first difference +0x48.
 * Remaining work
 * Recover the shared detour step's component lifetimes and floating-point operand ordering
 * through the first distance calculation.
 */
