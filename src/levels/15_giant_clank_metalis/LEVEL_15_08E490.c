/* RAC5 role
 * Symbol: func_08E490
 * Name: DrawPlainVectorShape
 * Kind: descriptive
 * Subsystem: Frontend / Vector graphics
 * Confidence: high
 * Behavior: Decodes packed vertex pairs of signed 12-bit coordinates into
 *   the scratchpad, one group of three floats per vertex. When an amount is
 *   given, vertices marked in their first word are blended with those of the
 *   next frame, which follows the first list. Each vertex is scaled, rotated
 *   by a cosine and sine with eleven fraction bits, moved by the given offset,
 *   and the strip is drawn with the current color. Returns the end of the
 *   vertex data.
 * Evidence: D_00150A76 tells whether a color word stands before each vertex,
 *   which is skipped here, and func_085890 receives the vertex count, the
 *   scratchpad address, the color word from func_0813C0 and the depth
 *   0xFFFFFF. The factor 0x800 is treated as one. func_081290 is called with 9
 *   and the bits 4 of D_00150A68 and D_00150A6C are updated when that state is
 *   not current.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x08E490, LEVEL_21.REL + 0x08E490; 21
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x08E490 */
#define SCRATCHPAD ((Vertex *)0x70000000)

typedef struct {
    float position[3];
} Vertex;

extern unsigned int D_00150A68;
extern unsigned int D_00150A6C;
extern unsigned char D_00150A76;

extern void func_081290(int mode);
extern unsigned int func_0813C0(void);
extern void func_085890(unsigned int count, Vertex *vertices, unsigned int color, unsigned int depth);

/* A coordinate is a signed 12-bit number. */
static __inline__ int Decode(unsigned int value)
{
    int low = value & 0xFFF;

    return value & 0x800 ? low | 0xFFFFF000 : low;
}

/* Factors have eleven fraction bits. */
static __inline__ int Multiply(int value, int factor)
{
    if (factor == 0x800)
        return value;
    return value * factor >> 11;
}

static __inline__ int Blend(int from, int to, int amount)
{
    return ((to - from) * amount >> 11) + from;
}

static __inline__ void Set(float *out, float x, float y, float z)
{
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static __inline__ void Rotate(float *out, int x, int y, int cosine, int sine)
{
    out[0] = (float)Multiply(x, cosine) - (float)Multiply(y, sine);
    out[1] = (float)Multiply(y, cosine) + (float)Multiply(x, sine);
    out[2] = 0.0f;
}

static __inline__ void Move(float *out, int x, int y)
{
    Set(out, out[0] + ((float)x + 0.0f), out[1] + ((float)y + 0.0f), 0.0f);
}

static __inline__ void ReadBlendedVertex(Vertex *vertex, unsigned int **stream, unsigned int **next, int offset_x, int offset_y,
                                         int scale_x, int scale_y, int cosine, int sine, int amount)
{
    float *out = vertex->position;

    if (**stream & 0x10000000) {
        int x;
        int y;
        int to;

        if (D_00150A76)
            (*next)++;
        x = Decode(**stream >> 16);
        to = Decode(**next >> 16);
        x = Multiply(Blend(x, to, amount), scale_x);
        y = Decode(**stream);
        to = Decode(**next);
        y = Multiply(Blend(y, to, amount), scale_y);
        (*stream)++;
        (*next)++;
        if (cosine != 0x800 || sine != 0) {
            out[0] = (float)Multiply(x, cosine) - (float)Multiply(y, sine);
            out[1] = (float)Multiply(y, cosine) + (float)Multiply(x, sine);
        } else {
            out[0] = (float)x;
            out[1] = (float)y;
        }
        Move(out, offset_x, offset_y);
    } else {
        int x;
        int y;

        x = Decode(**stream >> 16);
        x = Multiply(x, scale_x);
        y = Decode(*(*stream)++);
        y = Multiply(y, scale_y);
        if (cosine != 0x800 || sine != 0) {
            Rotate(out, x, y, cosine, sine);
        } else {
            out[0] = (float)x;
            out[1] = (float)y;
        }
        Move(out, offset_x, offset_y);
    }
}

unsigned int *func_08E490(unsigned int *stream, unsigned int count, int offset_x, int offset_y, int scale_x, int scale_y, int cosine, int sine,
                          int amount)
{
    Vertex *vertices;
    unsigned int *next;
    unsigned int words;

    if (!(D_00150A68 & 4) || (D_00150A6C & 4)) {
        func_081290(9);
        D_00150A6C &= ~4;
        D_00150A68 |= 4;
    }
    words = D_00150A76 ? 2 : 1;
    next = stream + words * count;
    vertices = SCRATCHPAD;
    if (amount == 0) {
        unsigned int i;

        for (i = 0; i < count; i++) {
            unsigned int *source;
            float *out;
            int x;
            int y;

            if (D_00150A76)
                stream++;
            out = vertices[i].position;
            source = stream;
            x = Decode(*source >> 16);
            x = Multiply(x, scale_x);
            y = Decode(*source);
            stream = source + 1;
            y = Multiply(y, scale_y);
            if (cosine != 0x800 || sine != 0) {
                Rotate(out, x, y, cosine, sine);
            } else {
                out[0] = (float)x;
                out[1] = (float)y;
            }
            Move(out, offset_x, offset_y);
        }
    } else {
        unsigned int i;

        for (i = 0; i < count; i++) {
            if (D_00150A76)
                stream++;
            ReadBlendedVertex(&vertices[i], &stream, &next, offset_x, offset_y, scale_x, scale_y, cosine, sine, amount);
        }
    }
    func_085890(count, SCRATCHPAD, func_0813C0(), 0xFFFFFF);
    return stream;
}
