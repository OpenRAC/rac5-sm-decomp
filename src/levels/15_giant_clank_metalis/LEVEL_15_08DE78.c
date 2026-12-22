/* RAC5 role
 * Symbol: func_08DE78
 * Name: DrawVectorShapeVertices
 * Kind: descriptive
 * Subsystem: Frontend / Vector graphics
 * Confidence: medium
 * Behavior: Decodes the packed vertices of a vector shape into the
 *   scratchpad and draws them as a strip. Each vertex has a color, sometimes
 *   one more word, and one word with two signed 12-bit coordinates. The
 *   coordinates are scaled, rotated and moved with factors of eleven fraction
 *   bits; when an amount is given, marked vertices are blended with those of
 *   the next frame. Returns the end of the vertex data.
 * Evidence: The scratchpad address is written directly, func_085428 gets the
 *   vertex count and draws them, the flag D_00150A76 adds one word per vertex,
 *   and bit 28 of the coordinate word marks a vertex that has a second
 *   position.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x08DE78, LEVEL_21.REL + 0x08DE78; 21
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x08DE78 */
#define SCRATCHPAD ((unsigned int *)0x70000000)

extern unsigned int D_00150A68;
extern unsigned int D_00150A6C;
extern unsigned char D_00150A76;

extern void func_081290(int mode);
extern void func_085428(unsigned int count, unsigned int *vertices, unsigned int depth);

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

static __inline__ void ReadColor(unsigned int *vertex, unsigned int **stream)
{
    vertex[0] = *(*stream)++;
    if (D_00150A76)
        (*stream)++;
}

static __inline__ void ReadBlendedVertex(unsigned int *vertex, unsigned int **stream, unsigned int **next, int offset_x, int offset_y,
                                         int scale_x, int scale_y, int cosine, int sine, int amount)
{
    float *out = (float *)&vertex[1];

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

unsigned int *func_08DE78(unsigned int *stream, unsigned int count, int offset_x, int offset_y, int scale_x, int scale_y, int cosine, int sine,
                          int amount)
{
    unsigned int *vertices;
    unsigned int *next;
    unsigned int words;

    if (!(D_00150A68 & 4) || (D_00150A6C & 4)) {
        func_081290(9);
        D_00150A6C &= ~4;
        D_00150A68 |= 4;
    }
    words = D_00150A76 ? 3 : 2;
    next = stream + words * count;
    vertices = SCRATCHPAD;
    if (amount == 0) {
        unsigned int i;

        for (i = 0; i < count; i++) {
            unsigned int *vertex = vertices + i * 4;
            unsigned int *source;
            float *out;
            int x;
            int y;

            vertex[0] = *stream;
            stream++;
            if (D_00150A76)
                stream++;
            out = (float *)&vertex[1];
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
            unsigned int *vertex = vertices + i * 4;

            ReadColor(vertex, &stream);
            ReadBlendedVertex(vertex, &stream, &next, offset_x, offset_y, scale_x, scale_y, cosine, sine, amount);
        }
    }
    func_085428(count, SCRATCHPAD, 0xFFFFFF);
    return stream;
}
