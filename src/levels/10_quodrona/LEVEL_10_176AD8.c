/* RAC5 role
 * Symbol: func_176AD8
 * Name: LoadMotionProfile
 * Kind: descriptive
 * Subsystem: Object animation / Motion profile
 * Confidence: medium
 * Behavior: Selects the profile row of the global cursor, starts its pose,
 *   derives start and end times and the two coefficients of the motion between
 *   them, then copies the shared 28-byte block into the target and restarts
 *   it.
 * Evidence: func_173168 gives a pose duration that scales the row's two
 *   fractions. The coefficients use one over the time span and the factor one
 *   thirtieth. The motion that reads them is not described here.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x176AD8; one complete USA placement
 */

/* LEVEL_10.REL:0x176AD8 */
typedef struct {
    int idx;
    float f4;
} Cursor;

typedef struct {
    int id;
    char pad_04[8];
    float f0C;
    float f10;
} Row;

typedef struct {
    int w[7];
} Block;

typedef struct {
    char pad_00[4];
    Cursor *cursor;
    int mode;
    int w0C;
    unsigned char b10;
    char pad_11[3];
    float f14;
    float f18;
    float f1C;
    float f20;
} Motion;

typedef struct {
    char pad_00[0xA4];
    Block block;
} Target;

typedef struct Obj Obj;

extern Cursor D_0022A4B0;
extern Row D_0022A470[];
extern Block D_0039F260;

extern void func_1730A0(Target *t, int id, float a, float b);
extern float func_173168(Target *t, unsigned int id);
extern void func_173898(int *object);
extern void func_173850(Obj *obj);

void func_176AD8(Motion *m, Target *t)
{
    Row *row;
    float r;
    float a;
    float b;
    float k;
    float c;

    m->cursor = &D_0022A4B0;
    m->mode = 3;
    m->w0C = 0;
    row = &D_0022A470[D_0022A4B0.idx];
    func_1730A0(t, row->id, 0.2f, 0.15f);
    r = func_173168(t, row->id);
    a = r * row->f0C;
    m->f1C = a;
    b = r * row->f10;
    m->f20 = b;
    k = 1.0f / (b - a);
    c = (m->cursor->f4 + m->cursor->f4) * k;
    m->b10 = 0;
    m->f14 = c * 0.033333335f;
    m->f18 = -c * k * 0.033333335f * 0.033333335f;
    func_173898((int *)t);
    t->block = D_0039F260;
    func_173850((Obj *)t);
}
