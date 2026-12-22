/* RAC5 role
 * Symbol: func_0CB0E8
 * Name: DrawMapPlayerArrow
 * Kind: descriptive
 * Subsystem: User interface / Map
 * Confidence: medium
 * Behavior: Draws the direction arrow on the map page at a screen position.
 *   The angle comes from the forward direction in D_00346218 and is mirrored
 *   when the mirrored mode is on. The arrow is drawn in both colors of the
 *   animated value from func_0B8068 with the size of D_0021A038, and the
 *   drawing state is then restored. The size and the two colors in the last
 *   three arguments are not read.
 * Evidence: func_029E98 tests a bit of the game settings, atan2f gives the
 *   angle, func_0B24E0 draws a turned picture by its number and func_0AE2F8
 *   resets the clip rectangle. The caller draws the map picture first and
 *   passes the position of the marker on it.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0CB0E8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0CB0E8 */
typedef struct Vec4 { float x, y, z, w; } Vec4;
extern Vec4 D_00346218;
extern float D_0021A038;
extern unsigned short D_0021A050;
extern char D_00219FE8[];
extern float atan2f(float y, float x);
extern int func_029E98(int n);
extern int func_0B8068(void *p);
extern void func_0B24E0(int id, int a, int b, unsigned int c, unsigned int d,
                        int e, int f, int g, int h, float p, float q, float r);
extern void func_0AE2F8(void);

void func_0CB0E8(short a, short b, int size, unsigned int back, unsigned int front)
{
    float v[4];
    float *p = v;
    float ang;
    float sc;
    int h;
    v[0] = D_00346218.x;
    p[1] = D_00346218.y;
    p[2] = D_00346218.z;
    p[3] = D_00346218.w;



    if (func_029E98(4) != 0)
        ang = atan2f(v[2], -v[0]) + 1.5707964f;
    else
        ang = atan2f(v[2], v[0]) + 1.5707964f;
    sc = D_0021A038 * 0.5f;
    h = func_0B8068(D_00219FE8);
    func_0B24E0(46, a, b, D_0021A050, D_0021A050, h, h, h, h, sc, sc, ang);
    func_0AE2F8();
}
