/* RAC5 role
 * Symbol: func_1293F8
 * Name: ParseConfigVector
 * Kind: descriptive
 * Subsystem: Config / Parser
 * Confidence: high
 * Behavior: Reads four decimal numbers from four texts into a vector, stores
 *   it and limits each component to the given range. Returns 1, or 0 when one
 *   of the texts does not hold a number. The context argument is not read.
 * Evidence: The format D_002613A0 is "%f". FRONTEND:0x01D5A0, which fills
 *   one configuration entry, calls it for entries of type 5 with their first
 *   four lines and gives every converter its context as an argument.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1293F8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1293F8 */
typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

extern char D_002613A0[];
extern int sscanf(const char *s, const char *fmt, ...);

int func_1293F8(const char *a, const char *b, const char *c, const char *d, Vec4 *out, int context, float lo, float hi)
{
    Vec4 v;
    int n;
    int m;

    n = sscanf(a, D_002613A0, &v.x);
    if (n != 1) {
        return 0;
    }
    m = sscanf(b, D_002613A0, &v.y);
    if (m != n) {
        return 0;
    }
    n = sscanf(c, D_002613A0, &v.z);
    if (n != m) {
        return 0;
    }
    if (sscanf(d, D_002613A0, &v.w) != n) {
        return 0;
    }
    *out = v;
    if (out->x < lo) {
        out->x = lo;
    }
    if (out->x > hi) {
        out->x = hi;
    }
    if (out->y < lo) {
        out->y = lo;
    }
    if (out->y > hi) {
        out->y = hi;
    }
    if (out->z < lo) {
        out->z = lo;
    }
    if (out->z > hi) {
        out->z = hi;
    }
    if (out->w < lo) {
        out->w = lo;
    }
    if (out->w > hi) {
        out->w = hi;
    }
    return 1;
}
