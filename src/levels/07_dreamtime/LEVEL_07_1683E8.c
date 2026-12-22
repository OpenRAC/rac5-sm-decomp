/* RAC5 role
 * Symbol: func_1683E8
 * Name: DrawShapesAlongDirection
 * Kind: descriptive
 * Subsystem: Effects / Oriented shapes
 * Confidence: medium
 * Behavior: Draws the oriented shapes held at +0xE4 of an object a quarter
 *   unit away from its position at +0xA0. The offset follows the direction
 *   stored at +0x10 of the third argument, scaled to length one, or the
 *   default direction at D_0022CB88 when that argument is null. The first
 *   argument is not read and nothing is returned.
 * Evidence: func_07A978 takes the distance, the shape record, a position, a
 *   direction and a mode, adds distance times direction to the position and
 *   draws up to two oriented shapes there; mode 2 selects its unlimited mask.
 *   What the third argument is (a hit or contact record) is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1683E8; one complete USA placement
 */

/* LEVEL_07.REL:0x1683E8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x10];
    Vec3 direction;
} Source;

extern Vec3 D_0022CB88;
extern float sqrtf(float x);
extern void func_07A978(float distance, void *object, float *position, float *direction, int mode);

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(Vec3 *v)
{
    return sqrtf(Dot(v, v));
}

static __inline__ void Scale(Vec3 *r, float k, Vec3 *v)
{
    r->x = k * v->x;
    r->y = k * v->y;
    r->z = k * v->z;
}

static __inline__ void Copy(Vec3 *r, Vec3 *v)
{
    r->x = v->x;
    r->y = v->y;
    r->z = v->z;
}

static __inline__ void Normalize(Vec3 *r, Vec3 *v)
{
    float k = 1.0f / Length(v);

    Scale(r, k, v);
}

void func_1683E8(void *unused, char *object, Source *source)
{
    Vec3 direction;

    if (source) {
        Normalize(&direction, &source->direction);
    } else {
        Copy(&direction, &D_0022CB88);
    }
    func_07A978(0.25f, object + 0xE4, (float *)(object + 0xA0), &direction.x, 2);
}
