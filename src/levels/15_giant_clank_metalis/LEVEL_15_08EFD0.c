/* RAC5 role
 * Symbol: func_08EFD0
 * Name: DecodeScaledTableEntry
 * Kind: descriptive
 * Subsystem: Table lookup / Packed values
 * Confidence: medium
 * Behavior: Looks up an entry of the loaded table by id. For an enabled
 *   entry of type 2, converts the supplied value to fixed point with 11
 *   fraction bits, decodes four outputs with it and returns 1. Returns 0 for a
 *   missing table, id or type.
 * Evidence: func_08EA78 decodes packed 12-bit fields into four outputs
 *   scaled by its last argument. The type is in the top three bits of the
 *   entry word. Several callers treat the outputs as a rectangle and most
 *   ignore the returned status. Callers pass the id, the output and the value
 *   in this order.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x08EFD0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x08EFD0 */
extern int *D_00150A8C;
extern unsigned char D_00150A76;
extern int *func_08EA78(int *src, int *o0, int *o1, int *o2, int *o3, float t);

static __inline__ int FracFixed(float v)
{
    int n;

    if (v != 0.0f) {
        n = (int)v;
        return (int)((v - (float)n) * 2047.0f) | (n << 11);
    }
    return 0;
}

static __inline__ int ToFixed(float v)
{
    if (v == 0.0f) {
        return 0;
    }
    if (v == 1.0f) {
        return 0x800;
    }
    return FracFixed(v);
}

int func_08EFD0(unsigned int id, int *out, float v)
{
    int *h;
    int *p;
    int flag;
    unsigned int w;
    unsigned int type;
    int n;
    int x;

    if (id == 0xFFFFFFFFu) {
        return 0;
    }
    h = D_00150A8C;
    if (h == 0) {
        return 0;
    }
    flag = h[1] & 1;
    D_00150A76 = flag;
    if ((h[1] & 2) == 0) {
        return 0;
    }
    p = D_00150A76 ? h + 5 : h + 4;
    n = *p++;
    p += n;
    p = D_00150A76 ? p + 1 : p;
    if (id >= *p++) {
        return 0;
    }
    p = (int *)p[id];
    p = D_00150A76 ? p + 1 : p;
    w = *p++;
    type = w >> 29;
    if ((w & 0x10000000) && type == 2) {
        x = ToFixed(v);
        func_08EA78(p, out, out + 1, out + 2, out + 3, (float)x);
        return 1;
    }
    return 0;
}
