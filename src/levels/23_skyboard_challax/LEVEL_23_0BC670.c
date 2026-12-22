/* RAC5 role
 * Symbol: func_0BC670
 * Name: DrawMapPlayerArrow
 * Kind: descriptive
 * Subsystem: User interface / Map
 * Confidence: medium
 * Behavior: Draws the direction arrow on the map page at a screen position.
 *   The angle comes from the forward direction in D_002FCE58 and is mirrored
 *   when the mirrored mode is on. The arrow is drawn in both colors of the
 *   animated value from func_0A9898 with the size of D_001D3F78, and the
 *   drawing state is then restored. The size and the two colors in the last
 *   three arguments are not read.
 * Evidence: func_027F60 tests a bit of the game settings, atan2f gives the
 *   angle, func_0A4000 draws a turned picture by its number and func_09FE18
 *   resets the clip rectangle. The caller draws the map picture first and
 *   passes the position of the marker on it.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0BC670; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0BC670 */
typedef struct Vec4 { float x, y, z, w; } Vec4;
extern Vec4 D_002FCE58;
extern float D_001D3F78;
extern unsigned short D_001D3F90;
extern char D_001D3F28[];
extern float atan2f(float y, float x);
extern int func_027F60(int n);
extern int func_0A9898(void *p);
extern void func_0A4000(int id, int a, int b, unsigned int c, unsigned int d,
                        int e, int f, int g, int h, float p, float q, float r);
extern void func_09FE18(void);

void func_0BC670(short a, short b, int size, unsigned int back, unsigned int front)
{
    float v[4];
    float *p = v;
    float ang;
    float sc;
    int h;
    v[0] = D_002FCE58.x;
    p[1] = D_002FCE58.y;
    p[2] = D_002FCE58.z;
    p[3] = D_002FCE58.w;



    if (func_027F60(4) != 0)
        ang = atan2f(v[2], -v[0]) + 1.5707964f;
    else
        ang = atan2f(v[2], v[0]) + 1.5707964f;
    sc = D_001D3F78 * 0.5f;
    h = func_0A9898(D_001D3F28);
    func_0A4000(46, a, b, D_001D3F90, D_001D3F90, h, h, h, h, sc, sc, ang);
    func_09FE18();
}
