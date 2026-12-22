/* RAC5 role
 * Symbol: func_01D2D0
 * Name: ComputeSpherePushOut
 * Kind: descriptive
 * Subsystem: Collision / Resolution
 * Confidence: high
 * Behavior: Collects up to six contacts of a sphere. Without contacts it
 *   returns 0 and leaves the output unchanged. Otherwise it writes the sum of
 *   all contact vectors, each multiplied by one minus the radius divided by
 *   the root of its fourth component, and returns 1.
 * Evidence: func_01D0D8 runs the sphere query and returns the number of
 *   contacts; position, three query words and the radius are passed on to it
 *   unchanged. The formula shows that the fourth component is a squared
 *   distance. What the three query words select is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x01D2D0, LEVEL_21.REL + 0x01D2D0; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x01D2D0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

extern float sqrtf(float x);
extern int func_01D0D8(Vec4 *out, float *pos, int a, int b, int c, float radius);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Clear(Vec3 *out)
{
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
}

static __inline__ void Scale(Vec3 *out, float factor, const Vec3 *in)
{
    out->x = factor * in->x;
    out->y = factor * in->y;
    out->z = factor * in->z;
}

static __inline__ void AddTo(Vec3 *out, const Vec3 *in)
{
    out->x += in->x;
    out->y += in->y;
    out->z += in->z;
}

int func_01D2D0(Vec3 *out, float *pos, int a, int b, int c, float radius)
{
    Vec4 contacts[6];
    Vec3 push;
    Vec4 *contact;
    Vec4 *end;
    int count;

    count = func_01D0D8(contacts, pos, a, b, c, radius);
    if (count == 0)
        return 0;
    Clear(out);
    end = contacts + count;
    for (contact = contacts; contact != end; contact++) {
        float distance = Sqrt(contact->w);
        float factor = 1.0f - radius / distance;

        Scale(&push, factor, (Vec3 *)contact);
        AddTo(out, &push);
    }
    return 1;
}
