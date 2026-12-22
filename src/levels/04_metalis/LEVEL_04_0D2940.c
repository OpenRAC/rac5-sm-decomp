/* RAC5 role
 * Symbol: func_0D2940
 * Name: OpenItemSetScreen
 * Kind: inferred
 * Subsystem: Interface / Item set
 * Confidence: medium
 * Behavior: Prepares a screen that shows a set of seven items. It marks one
 *   stored setting, builds the set, colours its entries, and selects the entry
 *   whose item code equals the value read at setting 0x9B. It then fills one
 *   4x4 matrix from a template with a fixed 0.115 offset, sets another to
 *   identity, clears the cached node and restarts the fade from full level.
 * Evidence: func_0D2C58 registers seven entries and func_0D2D90 colours
 *   them; func_0BF188 stores the selected index in the set D_00346918;
 *   func_0D36F0 is the fade state machine that uses D_0021C108 and D_0021C10C.
 *   The original screen name and the meaning of D_0021C114 are unknown.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0D2940; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0D2940 */
typedef struct { char pad0[0xC]; unsigned char code; char pad0D[3]; } Item;
typedef struct { char pad0[0xD0]; int index; } Entry;
typedef struct Node Node;

extern Item D_0022DB90[];
extern char D_00346918[];
extern float D_00231740[];
extern float D_00346A80[];
extern float D_00346A40[];
extern Node *D_00346AC4[1];
extern int D_0021C108;
extern float D_0021C10C[1];
extern Entry *D_0021C110;
extern int D_0021C114;
extern float D_0021C148[];
extern float D_00346910;

extern void *memset(void *p, int c, unsigned int n);
extern void func_027160(int index, unsigned char value, unsigned char bit);
extern void func_0D2C58(void);
extern void func_0D2D90(void);
extern Entry *func_0BFC18(char *set, unsigned int index);
extern int func_027098(int offset, unsigned char mask);
extern int func_0BF188(char *set, unsigned int index);
extern void func_0D2EB0(void);
extern void func_0D36F0(void);

void func_0D2940(void)
{
    unsigned int id;
    unsigned int i;
    int code;
    Entry *entry;
    Item *item;
    float *src;
    float *m;
    float *colour;
    float *m2;
    Node **node;

    func_027160(0x9A, 1, 0);
    func_0D2C58();
    func_0D2D90();
    for (id = 0xFB2; id < 0xFB9; id++) {
        i = id - 0xFB2;
        entry = func_0BFC18(D_00346918, i);
        item = &D_0022DB90[entry->index];
        code = func_027098(0x9B, 0xFF);
        if (item->code == code) {
            func_0BF188(D_00346918, i);
            D_0021C110 = entry;
            break;
        }
    }
    node = D_00346AC4;
    D_0021C114 = 0;
    m = D_00346A80;
    src = D_00231740;
    m2 = D_00346A40;
    m[12] = 0.115f;
    node[0] = 0;
    m[8] = src[8];
    m[9] = src[9];
    m[11] = src[11];
    m[1] = src[1];
    m[2] = src[2];
    m[3] = src[3];
    m[4] = src[4];
    m[6] = src[6];
    m[7] = src[7];
    m[15] = src[15];
    m[0] = 1.0f;
    m[5] = 1.0f;
    m[10] = 1.0f;
    m[13] = 0;
    m[14] = 0;
    memset(m2, 0, 0x40);
    colour = D_0021C148;
    D_00346910 = colour[3];
    m2[0] = 1.0f;
    m2[5] = 1.0f;
    m2[10] = 1.0f;
    D_0021C10C[0] = 1.0f;
    D_0021C108 = 0;
    func_0D2EB0();
    func_0D36F0();
}
