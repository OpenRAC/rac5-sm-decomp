/* RAC5 role
 * Symbol: func_1A3A78
 * Name: InitializeObjectTable
 * Kind: descriptive
 * Subsystem: Object initialization
 * Confidence: medium
 * Behavior: Installs a table, clears three subrecord fields and sets the
 *   object timer value to 50 before returning one.
 * Evidence: The stores use the pointer at offset 0x58 and the float at 0x70.
 *   The table contents are unidentified.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x1A4ED8
 */

typedef struct {
    void *table;
    int w4;
    int w8;
    char pad_0C[0x28];
    unsigned char b34;
} Sub;

typedef struct {
    char pad00[0x58];
    Sub *sub;
    char pad5C[0x70 - 0x5C];
    float f70;
} Obj;

extern char D_0023E408[];

int func_1A3A78(Obj *o)
{
    Sub *s;

    s = o->sub;
    s->table = D_0023E408;
    s->w8 = 0;
    s->w4 = 0;
    s->b34 = 0;
    o->f70 = 50.0f;
    return 1;
}
