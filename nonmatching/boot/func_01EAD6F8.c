/*
 * Scalar 16-bit YUV span callback for the plain 16-bit blitter.
 *
 * USA boot body at 0x01EAD6F8, 356 bytes. The pinned GNU EE compiler at
 * -O2 -G0 and the pinned GNU assembler link a 360-byte function.
 * The first difference is at +0x00, with an 80-byte frame instead of 64.
 * Revisit when the luma cursor lifetime and extra saved register are
 * explained by a measured source or scheduling difference.
 */

typedef struct {
    unsigned short *destination;
    unsigned short *next_destination;
    const unsigned char *luma;
    const unsigned char *next_luma;
    const unsigned char *chroma_u;
    const unsigned char *chroma_v;
} YuvSpanState;

typedef struct {
    int first_component_from_u[256];
    int green_from_v[256];
    int green_from_u[256];
    int third_component_from_v[256];
} YuvConversionTables;

extern YuvSpanState S;
extern YuvConversionTables YUVTables;
extern int *ytable;
extern unsigned int *clamp_r;
extern unsigned int *clamp_g;
extern unsigned int *clamp_b;

void func_01EAD6F8(unsigned int x, int count)
{
    while (count--) {
        const unsigned char *u = S.chroma_u;
        const unsigned char *luma;
        const unsigned char *v;
        unsigned int u_sample;
        unsigned int v_sample;
        int y, r, g, b;
        unsigned short pixel;
        unsigned short *destination;

        ++x;
        luma = S.luma;
        v = S.chroma_v;
        u_sample = *u;
        v_sample = *v;
        y = ytable[*luma];
        g = YUVTables.green_from_u[u_sample] + YUVTables.green_from_v[v_sample];
        r = YUVTables.first_component_from_u[u_sample];
        b = YUVTables.third_component_from_v[v_sample];

        S.luma = luma + 1;
        pixel = (unsigned short)(clamp_r[256 + y + r] |
                                 clamp_g[256 + y + g] |
                                 clamp_b[256 + y + b]);
        destination = S.destination;
        *destination = pixel;
        S.destination = destination + 1;

        if ((x & 1) == 0) {
            S.chroma_u = u + 1;
            S.chroma_v = v + 1;
        }
    }
}
