/* RAC5 role
 * Symbol: func_0A5F18
 * Name: DrawMapPlayerArrow
 * Kind: descriptive
 * Subsystem: User interface / Map
 * Confidence: medium
 * Behavior: Draws the direction arrow on the map page at a screen position.
 *   The angle comes from the forward direction in D_00243258 and is mirrored
 *   when the mirrored mode is on. The arrow is drawn in both colors of the
 *   animated value from func_093380 with the size of D_001557F8, and the
 *   drawing state is then restored. The size and the two colors in the last
 *   three arguments are not read.
 * Evidence: func_023BC8 tests a bit of the game settings, atan2f gives the
 *   angle, func_08DB58 draws a turned picture by its number and func_089970
 *   resets the clip rectangle. The caller draws the map picture first and
 *   passes the position of the marker on it.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x0A5F18; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x0A5F18 */
typedef struct Vec4 { float x, y, z, w; } Vec4;
extern Vec4 D_00243258;
extern float D_001557F8;
extern unsigned short D_00155810;
extern char D_001557A8[];
extern float atan2f(float y, float x);
extern int func_023BC8(int n);
extern int func_093380(void *p);
extern void func_08DB58(int id, int a, int b, unsigned int c, unsigned int d,
                        int e, int f, int g, int h, float p, float q, float r);
extern void func_089970(void);

void func_0A5F18(short a, short b, int size, unsigned int back, unsigned int front)
{
    float v[4];
    float *p = v;
    float ang;
    float sc;
    int h;
    v[0] = D_00243258.x;
    p[1] = D_00243258.y;
    p[2] = D_00243258.z;
    p[3] = D_00243258.w;



    if (func_023BC8(4) != 0)
        ang = atan2f(v[2], -v[0]) + 1.5707964f;
    else
        ang = atan2f(v[2], v[0]) + 1.5707964f;
    sc = D_001557F8 * 0.5f;
    h = func_093380(D_001557A8);
    func_08DB58(46, a, b, D_00155810, D_00155810, h, h, h, h, sc, sc, ang);
    func_089970();
}
