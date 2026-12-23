/* RAC5 role
 * Symbol: func_108310
 * Name: CreateDriftingEffect
 * Kind: descriptive
 * Subsystem: Effects / Creation
 * Confidence: high
 * Behavior: Creates one effect record at a position with a velocity, a
 *   settings block and an owner. The rate comes from the settings' duration in
 *   seconds at 30 steps per second; the size and the two spins are random
 *   within the settings' limits. Nothing happens when no record is free.
 * Evidence: func_099608 returns the record and the number granted for the
 *   handle D_0021AD48. The random values come from rand scaled to a range.
 *   Which effect this is in the game is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x108310; one complete USA placement
 */

/* LEVEL_07.REL:0x108310 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float duration;
    float scale;
    float size_min;
    float size_max;
    int pad_10;
    int spin_x;
    int spin_y;
} Settings;

typedef struct {
    float age;
    float rate;
    float scale;
    float size;
    Vec3 position;
    void *owner;
    Vec3 velocity;
    const Settings *settings;
    int spin_x;
    int spin_y;
} Effect;

extern int D_0021AD48;
extern Effect *func_099608(int *count, int handle, int requested);
extern int rand(void);

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.656613e-10f);
}

static __inline__ int Random(int count)
{
    return count ? rand() % count : 0;
}

static __inline__ int RandomInt(int low, int high)
{
    return low + Random(high - low);
}

void func_108310(const Vec3 *position, const Vec3 *velocity, const Settings *settings, void *owner)
{
    int count;
    Effect *effect = func_099608(&count, D_0021AD48, 1);

    if (count == 0)
        return;
    Copy(&effect->position, position);
    Copy(&effect->velocity, velocity);
    effect->scale = settings->scale;
    effect->settings = settings;
    effect->age = 0.0f;
    effect->rate = 1.0f / (settings->duration * 30.0f);
    effect->size = RandomFloat(settings->size_min, settings->size_max);
    effect->spin_x = RandomInt(-settings->spin_x, settings->spin_x);
    effect->spin_y = RandomInt(-settings->spin_y, settings->spin_y);
    effect->owner = owner;
}
