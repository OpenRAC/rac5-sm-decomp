/* RAC5 role
 * Symbol: func_0C3E78
 * Name: DrawMapPlayerArrow
 * Kind: descriptive
 * Subsystem: User interface / Map
 * Confidence: medium
 * Behavior: Draws the direction arrow on the map page at a screen position.
 *   The angle comes from the forward direction in D_003178D8 and is mirrored
 *   when the mirrored mode is on. The arrow is drawn in both colors of the
 *   animated value from func_0B1078 with the size of D_001EFEF8, and the
 *   drawing state is then restored. The size and the two colors in the last
 *   three arguments are not read.
 * Evidence: func_029068 tests a bit of the game settings, atan2f gives the
 *   angle, func_0AB850 draws a turned picture by its number and func_0A7668
 *   resets the clip rectangle. The caller draws the map picture first and
 *   passes the position of the marker on it.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0C3E78; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0C3E78 */
typedef struct Vec4 { float x, y, z, w; } Vec4;
extern Vec4 D_003178D8;
extern float D_001EFEF8;
extern unsigned short D_001EFF10;
extern char D_001EFEA8[];
extern float atan2f(float y, float x);
extern int func_029068(int n);
extern int func_0B1078(void *p);
extern void func_0AB850(int id, int a, int b, unsigned int c, unsigned int d,
                        int e, int f, int g, int h, float p, float q, float r);
extern void func_0A7668(void);

void func_0C3E78(short a, short b, int size, unsigned int back, unsigned int front)
{
    float v[4];
    float *p = v;
    float ang;
    float sc;
    int h;
    v[0] = D_003178D8.x;
    p[1] = D_003178D8.y;
    p[2] = D_003178D8.z;
    p[3] = D_003178D8.w;



    if (func_029068(4) != 0)
        ang = atan2f(v[2], -v[0]) + 1.5707964f;
    else
        ang = atan2f(v[2], v[0]) + 1.5707964f;
    sc = D_001EFEF8 * 0.5f;
    h = func_0B1078(D_001EFEA8);
    func_0AB850(46, a, b, D_001EFF10, D_001EFF10, h, h, h, h, sc, sc, ang);
    func_0A7668();
}
