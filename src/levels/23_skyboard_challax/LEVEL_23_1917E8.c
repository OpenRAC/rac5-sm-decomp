/* RAC5 role
 * Symbol: func_1917E8
 * Name: FadeNearPlayer
 * Kind: descriptive
 * Subsystem: Skyboard / Skyboarder01
 * Confidence: medium
 * Behavior: Sets the color word of an object from its distance to the
 *   player. The color stays white and solid when there is no active player or
 *   when the squared distance is above 12.25 (3.5 units). Closer than that,
 *   the opacity in the top byte falls with the squared distance and reaches
 *   zero at 2 units.
 * Evidence: LEVEL_03_1C1EC0, the update callback of the class Skyboarder01,
 *   calls it for its object. func_0011D8 returns the player record or null
 *   when its active byte is clear, and func_1BE6B8 converts a float to an
 *   unsigned word. That the top byte is an opacity follows from the constant
 *   0xFFFFFF in the other three bytes.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x1917E8; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x1917E8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[0x68 - 0x3C];
    unsigned int color;
} Object;

extern Object *func_0011D8(void);
extern unsigned int func_1BE6B8(float value);

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    return *value < *low ? low : *high < *value ? high : value;
}

static __inline__ float DistanceSquared(const Vec3 *a, const Vec3 *b)
{
    float x = b->x - a->x;
    float y = b->y - a->y;
    float z = b->z - a->z;

    return x * x + y * y + z * z;
}

void func_1917E8(Object *object)
{
    Object *player = func_0011D8();
    float distance;
    float alpha;
    float low;
    float high;

    if (player == 0) {
        object->color = 0xFFFFFFFF;
        return;
    }
    distance = DistanceSquared(&object->position, &player->position);
    if (distance > 12.25f) {
        object->color = 0xFFFFFFFF;
        return;
    }
    alpha = (distance - 4.0f) / 8.25f;
    low = 0.0f;
    high = 1.0f;
    alpha = *Clamp(&alpha, &low, &high);
    object->color = (func_1BE6B8(alpha * 255.0f) << 24) | 0xFFFFFF;
}
