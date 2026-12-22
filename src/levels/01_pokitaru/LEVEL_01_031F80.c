/* RAC5 role
 * Symbol: func_031F80
 * Name: UpdatePathSegmentForPoint
 * Kind: inferred
 * Subsystem: Path following / Segment search
 * Confidence: medium
 * Behavior: Copies a four-float point, finds its path segment from the index
 *   stored in the object with func_032AD0, passes the point and the segment to
 *   func_033008, then hands the segment and the last argument to func_032020.
 *   Returns 1 when func_033008 returned 0 and 0 when it returned 1.
 * Evidence: func_032AD0 walks the segment tables of the path from a given
 *   index, which here is the byte at +0x2C. What func_033008 tests is not
 *   established, so the meaning of the returned flag is open.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x031F80; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_01:0x031F80 -- copies four floats into a local array, runs two helpers on it, and returns the inverted result of the second. */
struct P031F80 {
    char pad0[0x2C];
    unsigned char b2C;
};

extern int func_032AD0(void *a, float *b, int c);
extern int func_033008(void *a, float *b, int c);
extern void func_032020(void *a, float *b, int c, int d);

int func_031F80(struct P031F80 *p, float *v, int x)
{
    float loc[4];
    int r;
    int s;

    loc[0] = v[0];
    loc[1] = v[1];
    loc[2] = v[2];
    loc[3] = v[3];
    r = func_032AD0(p, loc, p->b2C);
    s = func_033008(p, loc, r);
    func_032020(p, loc, r, x);
    return (s ^ 1) & 0xFF;
}
