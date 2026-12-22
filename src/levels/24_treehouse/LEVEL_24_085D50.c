/* RAC5 role
 * Symbol: func_085D50
 * Name: AddPointLight
 * Kind: descriptive
 * Subsystem: Rendering / Point lights
 * Confidence: medium
 * Behavior: Appends one entry to a table of 128 while the count is below the
 *   limit, otherwise it does nothing. The entry holds the position, a color
 *   and the size, together with values derived from the size: five times the
 *   size and its square, two divided by the size and half the size.
 * Evidence: The callers are explosion and effect functions that pass an
 *   object position, a color with an alpha byte of 0xFF and a size of 10 or
 *   15. LEVEL_01 0x08C940 sets the counter D_001C6F60 to 0. That the entries
 *   are point lights is inferred from the squared range and the reciprocal;
 *   the reader of the table is not identified here.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x085D50; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x085D50 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 position;
    int pad_0C;
    unsigned int color;
    float size;
    float range;
    float range_squared;
    float two_over_size;
    float half_size;
} Light;

extern unsigned int D_001C6F60;
extern Light D_0020B110[128];

static __inline__ void Copy(Vec3 *out, const Vec3 *a)
{
    *out = *a;
}

void func_085D50(const Vec3 *position, unsigned int color, float size)
{
    if (D_001C6F60 < 128) {
        Copy(&D_0020B110[D_001C6F60].position, position);
        D_0020B110[D_001C6F60].color = color;
        D_0020B110[D_001C6F60].size = size;
        D_0020B110[D_001C6F60].range = size * 5.0f;
        D_0020B110[D_001C6F60].range_squared = D_0020B110[D_001C6F60].range * D_0020B110[D_001C6F60].range;
        D_0020B110[D_001C6F60].two_over_size = 2.0f / size;
        D_0020B110[D_001C6F60].half_size = size * 0.5f;
        D_001C6F60++;
    }
}
