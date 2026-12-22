/* RAC5 role
 * Symbol: func_0F7490
 * Name: UpdateCursorCamera
 * Kind: descriptive
 * Subsystem: Camera / Cursor
 * Confidence: medium
 * Behavior: Maps the look offset to screen units and stores the two results.
 *   It builds a frame that looks from the fixed eye position toward the look
 *   depth, moves it by the offset, hands the frame and the offset to two
 *   setters, and then stores a block made from the active matrix and the
 *   transformed look point.
 * Evidence: func_0EBEC0 and func_0EABF0 are the look-at and point transform
 *   routines, func_1331B0 and func_133180 are accepted setters. The meaning of
 *   the stored block D_00177D78 and of the flag D_00144076 is not confirmed.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0F7490, LEVEL_21.REL + 0x0F7490; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0F7490 */
typedef struct { float x, y, z; } V3;
typedef struct { V3 a, b, c, d; } Cam;
typedef struct { V3 r[3]; V3 t; } Mtx43;
typedef struct { char b[0x30]; V3 pos; float w; } Blk;
typedef struct {
    char pad0[0x44074];
    V3 look;
    char pad4080[4];
    float f84;
    float f88;
} Cfg;
extern const V3 D_0016F220;
extern Cfg D_002A8B58;
extern char D_002F3D98[];
extern Blk D_00177D78;
extern char D_00144076;
extern float sqrtf(float x);
extern void func_0EBEC0(V3 *a, V3 *b, V3 *n);
extern void func_1331B0(void *value);
extern void func_133180(void *value);
extern void func_0E9818(Blk *b, void *s);
extern void func_0EABF0(void *a, void *b, void *c);

static inline void Copy3(V3 *d, V3 *a) { d->x = a->x; d->y = a->y; d->z = a->z; }
static inline void Norm3(V3 *d, V3 *s)
{
    float len = s->x * s->x + s->y * s->y + s->z * s->z;
    float inv = 1.0f / sqrtf(len);
    d->x = inv * s->x;
    d->y = inv * s->y;
    d->z = inv * s->z;
}
static inline void Set3(V3 *d, float x, float y, float z) { d->x = x; d->y = y; d->z = z; }
static inline void Build(Cam *m, V3 *p, V3 *n) { func_0EBEC0(&m->a, &m->b, n); Copy3(&m->c, n); Copy3(&m->d, p); }
void func_0F7490(void)
{
    V3 c;
    Cam cam;
    V3 n;
    V3 nn;
    Blk loc;
    float cx;
    float cy;

    cx = (D_002A8B58.look.x - 0.0f) * 0.5333333015441895f;
    cy = (D_002A8B58.look.y - -2.0f) * 0.5f;
    D_002A8B58.f88 = cy;
    c.y = cy;
    D_002A8B58.f84 = cx;
    c.x = cx;
    c.z = 0.0f;
    Set3(&n, -D_0016F220.x, -D_0016F220.y, D_002A8B58.look.z - D_0016F220.z);
    Norm3(&nn, &n);
    Build(&cam, &c, &nn);

    Copy3(&cam.c, &nn);
    cam.d.x = c.x + D_0016F220.x;
    cam.d.y = c.y + D_0016F220.y;
    cam.d.z = c.z + D_0016F220.z;
    func_1331B0(&cam);
    func_133180(&c);
    func_0E9818(&loc, D_002F3D98);
    func_0EABF0(&loc.pos, D_002F3D98 - 0x30, &D_002A8B58.look);
    D_00144076 = 1;
    D_00177D78 = loc;
}
