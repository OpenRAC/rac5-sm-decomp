/* RAC5 role
 * Symbol: func_0C2B80
 * Name: DrawMapPlayerArrow
 * Kind: descriptive
 * Subsystem: User interface / Map
 * Confidence: medium
 * Behavior: Draws the direction arrow on the map page at a screen position.
 *   The angle comes from the forward direction in D_00313198 and is mirrored
 *   when the mirrored mode is on. The arrow is drawn in both colors of the
 *   animated value from func_0AFD68 with the size of D_001EA978, and the
 *   drawing state is then restored. The size and the two colors in the last
 *   three arguments are not read.
 * Evidence: func_029258 tests a bit of the game settings, atan2f gives the
 *   angle, func_0AA540 draws a turned picture by its number and func_0A6358
 *   resets the clip rectangle. The caller draws the map picture first and
 *   passes the position of the marker on it.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0C2B80; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0C2B80 */
typedef struct Vec4 { float x, y, z, w; } Vec4;
extern Vec4 D_00313198;
extern float D_001EA978;
extern unsigned short D_001EA990;
extern char D_001EA928[];
extern float atan2f(float y, float x);
extern int func_029258(int n);
extern int func_0AFD68(void *p);
extern void func_0AA540(int id, int a, int b, unsigned int c, unsigned int d,
                        int e, int f, int g, int h, float p, float q, float r);
extern void func_0A6358(void);

void func_0C2B80(short a, short b, int size, unsigned int back, unsigned int front)
{
    float v[4];
    float *p = v;
    float ang;
    float sc;
    int h;
    v[0] = D_00313198.x;
    p[1] = D_00313198.y;
    p[2] = D_00313198.z;
    p[3] = D_00313198.w;



    if (func_029258(4) != 0)
        ang = atan2f(v[2], -v[0]) + 1.5707964f;
    else
        ang = atan2f(v[2], v[0]) + 1.5707964f;
    sc = D_001EA978 * 0.5f;
    h = func_0AFD68(D_001EA928);
    func_0AA540(46, a, b, D_001EA990, D_001EA990, h, h, h, h, sc, sc, ang);
    func_0A6358();
}
