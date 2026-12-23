/* RAC5 role
 * Symbol: func_14FC48
 * Name: ActivateFlamethrower
 * Kind: descriptive
 * Subsystem: Weapons / Flamethrower
 * Confidence: medium
 * Behavior: Installs func_150FF8 as the callback in the object's handler
 *   table and clears the object's 0x27C-byte state record. It stores a value
 *   of 12 in that record when func_021EB0 accepts mode 10 for the shared
 *   object's field at 0xF8 and 6 otherwise, copies D_0024E5C0 into the upper
 *   half of the packed word D_001BEF9C, registers the object's part at 0x74
 *   and calls func_05C418 for the shared object. It sets flag 0x40000 on the
 *   object and returns 1.
 * Evidence: The function is the activate slot of the Flamethrower class
 *   table. func_05C418 receives two records and the values 0.6, 0.4 and 3.0;
 *   its accepted copy names them as samples. The meaning of mode 10, of the 12
 *   and 6 values and of the packed field is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x14FC48; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x14FC48 */
typedef struct Handlers {
    char pad00[0xDC];
    void (*cb)(void *object);
} Handlers;

typedef struct Shared {
    char pad00[0xF8];
    int wF8;
} Shared;

typedef struct Rec {
    char pad00[0x278];
    float f278;
} Rec;

typedef struct Obj {
    char pad00[0x48];
    Handlers *handlers;
    char pad4C[0xC];
    Rec *rec;
    char pad5C[8];
    unsigned int flags;
    char pad68[0xC];
    char sub[1];
} Obj;

typedef struct Packed {
    unsigned int word;
} Packed;

extern Shared *D_001A3594;
extern Packed D_001BEF9C;
extern unsigned int D_0024E5C0;
extern char D_001D5278[];
extern char D_001D5288[];
extern void func_150FF8(void *object);
extern void *memset(void *, int, unsigned int);
extern int func_021EB0(int a, int b);
extern void func_020830(char *sub, int a, int b, int c);
extern void func_05C418(Shared *s, char *a, char *b, int c, float x, float y, float z);

int func_14FC48(Obj *o)
{
    Rec *r = o->rec;

    o->handlers->cb = func_150FF8;
    memset(o->rec, 0, 0x27C);
    if (func_021EB0(10, D_001A3594->wF8) != 0) {
        r->f278 = 12.0f;
    } else {
        r->f278 = 6.0f;
    }
    D_001BEF9C.word = (D_001BEF9C.word & 0xF800FFFF) | (D_0024E5C0 << 16);
    func_020830(o->sub, 10, D_001A3594->wF8, -1);
    func_05C418(D_001A3594, D_001D5278, D_001D5288, 1, 0.6000000238418579f, 0.4000000059604645f, 3.0f);
    o->flags |= 0x40000;
    return 1;
}
