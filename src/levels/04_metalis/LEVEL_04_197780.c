/* RAC5 role
 * Symbol: func_197780
 * Name: ActivateRecordObject
 * Kind: descriptive
 * Subsystem: Gameplay / Object activation
 * Confidence: medium
 * Behavior: Clears the object's 0x64-byte record, links the record's body
 *   back to the object and points the record at the table D_0023D1E0. It calls
 *   func_013FF0 on the object's position with 0.2, stores func_197F80 as the
 *   callback of the object's sub-structure and sets flag 0x20. It copies one
 *   shared value into bits 16 and up of D_00221E14, sets the four-bit field at
 *   bit 16 of the object to 2 and returns 1.
 * Evidence: The record is cleared before any field is set and func_197F80 is
 *   stored, not called. Another activation routine of this level performs the
 *   same setup steps for a different record type. The meaning of the flag bits
 *   is not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x197780; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x197780 */
typedef struct {
    int w_00;
    char pad04[0xA];
    char b_0E;
    char pad0F;
    void *o_10;
    int w_14;
    char pad18[0x4C];
} Body;

typedef struct {
    char *vt;
    Body b;
} Rec;

typedef struct {
    char pad00[0xDC];
    int w_DC;
} Sub;

typedef struct {
    char pad00[0x30];
    float pos[3];
    char pad3C[0xC];
    Sub *sub_48;
    char pad4C[0xC];
    Rec *rec_58;
    char pad5C[8];
    unsigned int flags_64;
    char pad68[4];
    unsigned int w_6C;
    char pad70[8];
    unsigned int bits_78;
} Obj;

extern unsigned int D_00221E14[1];
extern unsigned int D_002B25DC[1];
extern char D_0023D1E0[];
extern void func_197F80(Obj *o);
extern void *memset(void *p, int c, unsigned n);
extern void func_013FF0(float *p, float *out, int b, float);

static __inline__ void InitBody(Body *b, void *owner)
{
    b->o_10 = owner;
    b->b_0E = 2;
    b->w_14 = 0;
}

int func_197780(Obj *o)
{
    Rec *r;

    r = o->rec_58;
    memset(r, 0, 0x64);
    InitBody(&r->b, o);
    r->b.w_00 = 0;
    ((int (*)(float *p, float *out, int b, float x))func_013FF0)(o->pos, 0, 0, 0.20000000298023224f);
    o->flags_64 |= 0x20;
    r->vt = D_0023D1E0;
    o->sub_48->w_DC = (int)func_197F80;
    o->w_6C = 0x88888888;
    *(unsigned char *)((char *)o + 0x46) = 0;
    D_00221E14[0] = (D_00221E14[0] & 0xF800FFFF) | (D_002B25DC[0] << 16);
    o->bits_78 = (o->bits_78 & 0xFFF0FFFF) | 0x20000;
    return 1;
}
