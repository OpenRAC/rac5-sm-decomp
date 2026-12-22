/* RAC5 role
 * Symbol: func_16B378
 * Name: SetupDropshipCResources
 * Kind: descriptive
 * Subsystem: Moby / DropshipC
 * Confidence: medium
 * Behavior: Runs a setup call with index 3, prepares two global records from
 *   packed table keys and stores a handle for each. Then looks up three
 *   resources by hash and sets their two size fields to 34 and 39 when
 *   present.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   names this function as the level_setup callback of DropshipC. func_12D068
 *   looks a resource up by hash. The stored handles come from func_1F6D80,
 *   whose accepted source declares void, and func_1F6CC8 receives a second
 *   argument that its accepted source does not name. The key format is not
 *   decoded.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x16B378; one complete USA placement
 */

/* LEVEL_07.REL:0x16B378 */
typedef struct {
    char pad0[0x18];
    float f18;
    float f1C;
} Res16B378;

extern unsigned int D_002AD6C0[];
extern char D_0021B940[];
extern char D_0021B988[];
extern int D_0021B980;
extern int D_0021B9C8;
extern Res16B378 *D_0021B9D0[1];
extern Res16B378 *D_0021B9D4[1];
extern Res16B378 *D_0021B9CC[1];

extern void func_0F0548(int index);
extern void func_1F6CC8(char *dst);
extern void func_1F6D80(unsigned int key);
extern Res16B378 *func_12D068(unsigned int hash);

void func_16B378(void)
{
    unsigned int key;

    func_0F0548(3);
    key = (D_002AD6C0[0] << 16) | 0xA0007045;
    ((void (*)(char *dst, unsigned int key))func_1F6CC8)(D_0021B940, key);
    D_0021B980 = ((int (*)(unsigned int key))func_1F6D80)(key);
    key = (D_002AD6C0[6] << 16) | 0xA0007045;
    ((void (*)(char *dst, unsigned int key))func_1F6CC8)(D_0021B988, key);
    D_0021B9C8 = ((int (*)(unsigned int key))func_1F6D80)(key);
    D_0021B9D0[0] = func_12D068(0x9337BA59);
    if (D_0021B9D0[0]) {
        D_0021B9D0[0]->f18 = 34.0f;
        D_0021B9D0[0]->f1C = 39.0f;
    }
    D_0021B9D4[0] = func_12D068(0x0E4E7602);
    if (D_0021B9D4[0]) {
        D_0021B9D4[0]->f18 = 34.0f;
        D_0021B9D4[0]->f1C = 39.0f;
    }
    D_0021B9CC[0] = func_12D068(0xFF1208D1);
    if (D_0021B9CC[0]) {
        D_0021B9CC[0]->f18 = 34.0f;
        D_0021B9CC[0]->f1C = 39.0f;
    }
}
