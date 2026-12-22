/* RAC5 role
 * Symbol: func_121A50
 * Name: SetupKeyedVariantObject
 * Kind: descriptive
 * Subsystem: Object setup / Keyed table entry
 * Confidence: high
 * Behavior: Sets up an object for one kind of the table D_001B5DC8. It finds
 *   the table entry with a fixed key, selects the variant whose key matches
 *   the kind or else the first one, resets the state fields and the matrix,
 *   sets the scale and finishes the setup. It returns 1, or 0 when the entry
 *   is missing. One kind is passed to func_1218F0 instead while its flag is
 *   not set.
 * Evidence: The entry key is 0xC7358C6B, and func_024C08 reads the flag for
 *   the kind with the key 0xF0D4EEDD. func_1218F0 is the accepted setup for
 *   another entry with the same field layout, and func_0A2978 is called on the
 *   finished object. What the kinds stand for is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x121A50; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x121A50 */
typedef struct {
    char pad_00[0x20];
    unsigned int key;
    char pad_24[0x10];
} Variant;

typedef struct {
    char pad_00[4];
    Variant *variants;
    char pad_08[0x1C];
    unsigned int key;
    char pad_28[0x14];
    unsigned char count;
    char pad_3D[7];
} Entry;

typedef struct {
    char pad_00[0x34];
    Entry *entries;
    unsigned int count;
} Table;

typedef struct {
    char pad_00[0x5C];
    float matrix[16];
    int w_9C;
    unsigned int color;
    float scale;
    unsigned char b_A8;
    char pad_A9;
    unsigned short h_AA;
    Variant *variant;
} Obj;

extern unsigned int D_001B5DC8[];
extern Table *D_001B5A20;
extern float D_001CDE80[16];
extern float D_001BD1B0[1];
extern float D_001BD1AC[1];

extern unsigned char func_024C08(int index, unsigned char mask);
extern int func_1218F0(Obj *o);
extern int func_0A2978(Obj *o);
extern void func_07DCB8(Obj *o, int n);
extern void func_07AE78(Obj *o);

static __inline__ Entry *FindEntry(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_001B5A20->count; i++) {
        if (D_001B5A20->entries[i].key == key) {
            return &D_001B5A20->entries[i];
        }
    }
    return 0;
}

static __inline__ void Copy16(float *dst, const float *src)
{
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
}

int func_121A50(Obj *o, unsigned int kind)
{
    Entry *entry;
    int i;

    if (D_001B5DC8[kind] == 0xF0D4EEDD && func_024C08(0, 0xFF) == 0) {
        return func_1218F0(o);
    }
    entry = FindEntry(0xC7358C6B);
    if (entry == 0) {
        return 0;
    }
    o->variant = entry->variants;
    for (i = 0; i < entry->count; i++) {
        if (entry->variants[i].key == D_001B5DC8[kind]) {
            o->variant = &entry->variants[i];
            break;
        }
    }
    o->h_AA = 0;
    o->b_A8 = 0;
    o->w_9C = 0;
    Copy16(o->matrix, D_001CDE80);
    o->matrix[0] = 1.0f;
    o->matrix[5] = 1.0f;
    o->matrix[10] = 1.0f;
    o->matrix[14] = -0.1f;
    o->matrix[13] = D_001BD1B0[0];
    o->matrix[12] = 0.0f;
    o->scale = D_001BD1AC[0];
    func_0A2978(o);
    func_07DCB8(o, 1);
    func_07AE78(o);
    return 1;
}
