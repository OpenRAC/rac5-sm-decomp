/* RAC5 role
 * Symbol: func_1C62A0
 * Name: TitaniumBoltActivate
 * Kind: descriptive
 * Subsystem: Pickups / Titanium Bolt
 * Confidence: high
 * Behavior: Reads the location number from the source record, falling back
 *   to the global D_00223780, and returns -1 when the matching bit is already
 *   set. Otherwise it copies the parent transform into the state record and
 *   adjusts its position record, sets flag 0x4000 and two byte values of 60 on
 *   the parent, and fills two motion records from four constant tables. It
 *   then clears the state fields and returns 1.
 * Evidence: The body is the activate callback of the TitaniumBolt class.
 *   func_027DB0 returns one bit of a saved word chosen from two indices, and
 *   func_0EB400 fills a six float record that includes two random angles. The
 *   meaning of the byte value 60 is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1C62A0; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x1C62A0 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 row[4];
} Mat4;

typedef struct {
    float f[7];
} Swing;

typedef struct {
    Mat4 mat;
    Swing swing[2];
    char pad_78[0xC];
    int w_84;
    int w_88;
    int w_8C;
    int kind;
    int w_94;
    unsigned char b_98;
} Bolt;

typedef struct {
    char pad_00[0x18];
    int kind;
    unsigned char index;
} Source;

typedef struct {
    Mat4 mat;
    char pad_40[0x14];
    Source *source;
    Bolt *bolt;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[0xE];
    unsigned char b_76;
    unsigned char b_77;
} Obj;

extern int D_00223780;
extern float D_002327F8[];
extern float D_00232808[];
extern float D_00232810[];
extern float D_00232818[];
extern unsigned int func_027DB0(unsigned int first, unsigned int second);
extern int func_0142C8(void *a0, float *a1, int a2, float f);
extern void func_0EB400(Swing *p, float a, float b, float c, float d);

int func_1C62A0(Obj *o)
{
    Source *source;
    Bolt *bolt;
    int kind;
    int i;

    source = o->source;
    bolt = o->bolt;
    kind = source->kind;
    if (kind == 0) {
        kind = D_00223780;
    }
    bolt->kind = kind;
    if (func_027DB0(kind, source->index) != 0) {
        return -1;
    }
    bolt->mat = o->mat;
    func_0142C8(&bolt->mat.row[3], 0, 1, 1.0f);
    o->flags |= 0x4000;
    o->b_77 = o->b_76 = 0x3C;
    for (i = 0; i < 2; i++) {
        func_0EB400(&bolt->swing[i], D_002327F8[i], D_00232808[i], D_00232810[i], D_00232818[i]);
    }
    bolt->b_98 = 0;
    bolt->w_84 = 0;
    bolt->w_88 = 0;
    bolt->w_8C = 0;
    bolt->w_94 = 0;
    
    return 1;
}
