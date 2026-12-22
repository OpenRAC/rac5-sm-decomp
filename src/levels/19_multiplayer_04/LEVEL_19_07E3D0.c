/* RAC5 role
 * Symbol: func_07E3D0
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
 *   15. LEVEL_01 0x08C940 sets the counter D_001A5490 to 0. That the entries
 *   are point lights is inferred from the squared range and the reciprocal;
 *   the reader of the table is not identified here.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x07E3D0; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x07E3D0 */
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

extern unsigned int D_001A5490;
extern Light D_001F5810[128];

static __inline__ void Copy(Vec3 *out, const Vec3 *a)
{
    *out = *a;
}

void func_07E3D0(const Vec3 *position, unsigned int color, float size)
{
    if (D_001A5490 < 128) {
        Copy(&D_001F5810[D_001A5490].position, position);
        D_001F5810[D_001A5490].color = color;
        D_001F5810[D_001A5490].size = size;
        D_001F5810[D_001A5490].range = size * 5.0f;
        D_001F5810[D_001A5490].range_squared = D_001F5810[D_001A5490].range * D_001F5810[D_001A5490].range;
        D_001F5810[D_001A5490].two_over_size = 2.0f / size;
        D_001F5810[D_001A5490].half_size = size * 0.5f;
        D_001A5490++;
    }
}
