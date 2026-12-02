/* USA FRONTEND.REL:0x00F4D8. pinned links 1128 of 1512 bytes.
 * 376 differing words, first at +0x0. No matching credit.
 * Compare fixed-point conversion and stream cursor lifetimes in the two rendering paths.
 */

typedef struct {
    float x, y, z;
} Vertex;

extern unsigned int D_0002FDE8;
extern unsigned int D_0002FDEC;
extern unsigned char D_0002FE01;
extern void func_005DB8(int);
extern int func_005E98(void);
extern void func_009D28(unsigned int, const Vertex *, int, int);

static __inline__ int signed_coordinate(unsigned int bits)
{
    bits &= 0xfff;
    return bits & 0x800 ? (int)(bits | 0xfffff000u) : (int)bits;
}

static __inline__ int multiply_fixed(int value, int factor)
{
    return (int)((unsigned int)value * (unsigned int)factor) >> 11;
}

static __inline__ int interpolate(int start, int end, int factor)
{
    return (int)((unsigned int)multiply_fixed(end - start, factor) + (unsigned int)start);
}

static __inline__ void orient(Vertex *out, int x, int y, int cosine, int sine)
{
    if (cosine == 0x800 && sine == 0) {
        out->x = (float)x;
        out->y = (float)y;
    } else {
        int xc = cosine == 0x800 ? x : multiply_fixed(x, cosine);
        int yc = cosine == 0x800 ? y : multiply_fixed(y, cosine);
        int xs = sine == 0x800 ? x : multiply_fixed(x, sine);
        int ys = sine == 0x800 ? y : multiply_fixed(y, sine);
        out->x = (float)xc - (float)ys;
        out->y = (float)yc + (float)xs;
    }
}

const unsigned int *func_00F4D8(const unsigned int *source, unsigned int count,
                                int offset_x, int offset_y, int scale_x, int scale_y,
                                int cosine, int sine, int fraction)
{
    const unsigned int *next;
    Vertex *vertices = (Vertex *)0x70000000;
    unsigned int i;

    if (!(D_0002FDE8 & 4u) || (D_0002FDEC & 4u)) {
        func_005DB8(9);
        D_0002FDEC &= ~4u;
        D_0002FDE8 |= 4u;
    }
    next = source + (D_0002FE01 ? 2u : 1u) * count;

    if (fraction == 0) {
        Vertex *out = vertices;
        for (i = 0; i < count; ++i, ++out) {
            unsigned int word;
            int x, y;

            if (D_0002FE01) {
                ++source;
            }
            word = *source++;
            x = signed_coordinate(word >> 16);
            y = signed_coordinate(word);
            if (scale_x != 0x800) {
                x = multiply_fixed(x, scale_x);
            }
            if (scale_y != 0x800) {
                y = multiply_fixed(y, scale_y);
            }
            orient(out, x, y, cosine, sine);
            out->z = 0.0f;
            out->x = out->x + (float)offset_x + 0.0f;
            out->y = out->y + (float)offset_y + 0.0f;
        }
    } else {
        for (i = 0; i < count; ++i) {
            unsigned int word;
            int x, y;
            Vertex *out = &vertices[i];

            if (D_0002FE01) {
                ++source;
            }
            word = *source++;
            x = signed_coordinate(word >> 16);
            y = signed_coordinate(word);
            if (word & 0x10000000u) {
                unsigned int other;
                if (D_0002FE01) {
                    ++next;
                }
                other = *next++;
                x = interpolate(x, signed_coordinate(other >> 16), fraction);
                y = interpolate(y, signed_coordinate(other), fraction);
            }
            if (scale_x != 0x800) {
                x = multiply_fixed(x, scale_x);
            }
            if (scale_y != 0x800) {
                y = multiply_fixed(y, scale_y);
            }
            orient(out, x, y, cosine, sine);
            out->z = 0.0f;
            out->x = out->x + (float)offset_x + 0.0f;
            out->y = out->y + (float)offset_y + 0.0f;
        }
    }

    func_009D28(count, vertices, func_005E98(), 0xffffff);
    return source;
}
