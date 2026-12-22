/* RAC5 role
 * Symbol: func_130FE8
 * Name: BuildRibbonVertices
 * Kind: descriptive
 * Subsystem: Rendering / Particle and trail geometry
 * Confidence: high
 * Behavior: Builds two triangles for every segment of a ribbon given as
 *   pairs of points. Every vertex receives the same color, unpacked from a 4
 *   bit per channel value whose alpha comes from a separate argument. The
 *   first texture coordinate starts at 1 and steps down evenly to 0, and the
 *   second one is chosen by the side of the ribbon.
 * Evidence: Each vertex is 48 bytes with two texture coordinates, four color
 *   floats and a position, and the fourth and fifth vertices repeat the second
 *   and third, which is the usual triangle list for a quad. The callers are
 *   not reviewed.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x130FE8, LEVEL_02.REL + 0x137398,
 *   LEVEL_03.REL + 0x12F3B0 and 14 more placements of this source; 17 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x130FE8 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float r;
    float g;
    float b;
    float a;
} Color;

typedef struct {
    float s;
    float t;
    float pad_08[2];
    Color color;
    Vec4 pos;
} Vertex;

static __inline__ void UnpackColor(Color *dst, unsigned short packed)
{
    dst->r = (float)(packed & 0xF) * 16.0f;
    dst->g = (float)((packed >> 4) & 0xF) * 16.0f;
    dst->b = (float)((packed >> 8) & 0xF) * 16.0f;
    dst->a = (float)(packed >> 12) * 8.0f;
}

#define SET_VERTEX(vertex, point, packed, s_value, t_value) \
    {                                                       \
        Vertex *v = &(vertex);                              \
                                                            \
        UnpackColor(&v->color, packed);                     \
        v->pos.x = (point).x;                               \
        v->pos.y = (point).y;                               \
        v->pos.z = (point).z;                               \
        v->s = s_value;                                     \
        v->t = t_value;                                     \
    }

void func_130FE8(Vertex *vertices, Vec4 *points, unsigned int segments, unsigned char alpha, unsigned short color,
                 float right, float left)
{
    unsigned int i;
    float s = 1.0f;
    float step = 1.0f / (float)segments;
    unsigned short packed = color | (alpha << 12);

    for (i = 0; i < segments * 2; i += 2) {
        Vertex *quad = &vertices[i * 3];
        float next = s - step;

        SET_VERTEX(quad[0], points[i], packed, s, left)
        SET_VERTEX(quad[1], points[i + 1], packed, s, right)
        SET_VERTEX(quad[2], points[i + 2], packed, next, left)
        quad[3] = quad[1];
        quad[4] = quad[2];
        SET_VERTEX(quad[5], points[i + 3], packed, next, right)
        s = next;
    }
}
