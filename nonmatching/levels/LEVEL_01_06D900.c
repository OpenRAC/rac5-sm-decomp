/* USA LEVEL_01.REL, 0x06D900. Write five pairs of strips in ring order. */
typedef struct {
    float x, y, z;
} Point3;

typedef struct {
    float x, y;
    float preserved[2];
    float r, g, b, a;
    Point3 point;
    float preserved_tail;
} StripVertex;

typedef struct {
    StripVertex vertex[3];
} StripRow;

typedef struct {
    unsigned short rgba;
    unsigned short reserved;
    float y;
    float direction_scale;
} StripStyle;

typedef struct {
    Point3 origin;
    unsigned char reserved[0x24 - 0xC];
    Point3 directions[5];
    StripStyle styles[0];
} StripInput;

static __inline__ void write_strip_vertex(StripVertex *vertex, float x,
                                          const StripInput *input,
                                          const StripStyle *style,
                                          const Point3 *direction)
{
    unsigned short color;
    float scale;

    vertex->x = x;
    vertex->y = style->y;
    color = style->rgba;
    vertex->r = (color & 15) * 16.0f;
    vertex->g = ((color >> 4) & 15) * 16.0f;
    vertex->b = ((color >> 8) & 15) * 16.0f;
    vertex->a = (color >> 12) * 8.0f;
    scale = style->direction_scale;
    vertex->point.x = input->origin.x + direction->x * scale;
    vertex->point.y = input->origin.y + direction->y * scale;
    vertex->point.z = input->origin.z + direction->z * scale;
}

StripRow *func_06D900(StripRow *rows, const StripInput *first,
                      const StripInput *second, unsigned char style_index,
                      float start)
{
    const StripStyle *first_style = &first->styles[style_index];
    const StripStyle *second_style = &second->styles[style_index];
    unsigned int odd = 9;
    unsigned int even = 8;
    unsigned int i;

    for (i = 0; i < 5; ++i) {
        StripRow *old_odd = &rows[odd % 10];
        StripRow *old_even = &rows[even % 10];
        StripRow *new_even = &rows[2 * i];
        float x = start + (float)i / 5.0f;

        write_strip_vertex(&new_even->vertex[0], x, first, first_style,
                           &first->directions[i]);
        write_strip_vertex(&new_even->vertex[1], x, second, second_style,
                           &second->directions[i]);

        new_even[1].vertex[2] = new_even->vertex[1];
        old_odd->vertex[0] = new_even->vertex[1];
        old_odd->vertex[1] = new_even->vertex[0];
        old_even->vertex[2] = new_even->vertex[0];

        if (old_odd == &rows[9]) {
            float wrap = start + 1.0f;

            old_odd->vertex[1].x = wrap;
            old_odd->vertex[0].x = wrap;
            old_even->vertex[2].x = wrap;
        }

        odd += 2;
        even += 2;
    }
    return rows + 10;
}

/* Local linked comparison at LEVEL_01: 1104 of 1104 bytes, 271 differing words, first at +0x0.
 * Compare the advancing row pointer and the register lifetimes with the caller.
 */
