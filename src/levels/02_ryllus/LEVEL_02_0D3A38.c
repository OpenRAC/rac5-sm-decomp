/* RAC5 role
 * Symbol: func_0D3A38
 * Name: OpenItemSetScreen
 * Kind: inferred
 * Subsystem: Interface / Item set
 * Confidence: medium
 * Behavior: Prepares a screen that shows a set of seven items. It marks one
 *   stored setting, builds the set, colours its entries, and selects the entry
 *   whose item code equals the value read at setting 0x9B. It then fills one
 *   4x4 matrix from a template with a fixed 0.115 offset, sets another to
 *   identity, clears the cached node and restarts the fade from full level.
 * Evidence: func_0D3D50 registers seven entries and func_0D3E88 colours
 *   them; func_0C02B8 stores the selected index in the set D_00343618;
 *   func_0D47E8 is the fade state machine that uses D_00217C08 and D_00217C0C.
 *   The original screen name and the meaning of D_00217C14 are unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0D3A38; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0D3A38 */
typedef struct { char pad0[0xC]; unsigned char code; char pad0D[3]; } Item;
typedef struct { char pad0[0xD0]; int index; } Entry;
typedef struct Node Node;

extern Item D_00229190[];
extern char D_00343618[];
extern float D_0022CD40[];
extern float D_00343780[];
extern float D_00343740[];
extern Node *D_003437C4[1];
extern int D_00217C08;
extern float D_00217C0C[1];
extern Entry *D_00217C10;
extern int D_00217C14;
extern float D_00217C48[];
extern float D_00343610;

extern void *memset(void *p, int c, unsigned int n);
extern void func_027CB8(int index, unsigned char value, unsigned char bit);
extern void func_0D3D50(void);
extern void func_0D3E88(void);
extern Entry *func_0C0D48(char *set, unsigned int index);
extern int func_027BF0(int offset, unsigned char mask);
extern int func_0C02B8(char *set, unsigned int index);
extern void func_0D3FA8(void);
extern void func_0D47E8(void);

void func_0D3A38(void)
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

    func_027CB8(0x9A, 1, 0);
    func_0D3D50();
    func_0D3E88();
    for (id = 0xFB2; id < 0xFB9; id++) {
        i = id - 0xFB2;
        entry = func_0C0D48(D_00343618, i);
        item = &D_00229190[entry->index];
        code = func_027BF0(0x9B, 0xFF);
        if (item->code == code) {
            func_0C02B8(D_00343618, i);
            D_00217C10 = entry;
            break;
        }
    }
    node = D_003437C4;
    D_00217C14 = 0;
    m = D_00343780;
    src = D_0022CD40;
    m2 = D_00343740;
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
    colour = D_00217C48;
    D_00343610 = colour[3];
    m2[0] = 1.0f;
    m2[5] = 1.0f;
    m2[10] = 1.0f;
    D_00217C0C[0] = 1.0f;
    D_00217C08 = 0;
    func_0D3FA8();
    func_0D47E8();
}
