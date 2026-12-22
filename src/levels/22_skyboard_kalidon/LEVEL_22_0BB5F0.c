/* RAC5 role
 * Symbol: func_0BB5F0
 * Name: OpenItemSetScreen
 * Kind: inferred
 * Subsystem: Interface / Item set
 * Confidence: medium
 * Behavior: Prepares a screen that shows a set of seven items. It marks one
 *   stored setting, builds the set, colours its entries, and selects the entry
 *   whose item code equals the value read at setting 0x9B. It then fills one
 *   4x4 matrix from a template with a fixed 0.115 offset, sets another to
 *   identity, clears the cached node and restarts the fade from full level.
 * Evidence: func_0BB908 registers seven entries and func_0BBA40 colours
 *   them; func_0A7E50 stores the selected index in the set D_00281CD8;
 *   func_0BC3A0 is the fade state machine that uses D_00161FC8 and D_00161FCC.
 *   The original screen name and the meaning of D_00161FD4 are unknown.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0BB5F0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0BB5F0 */
typedef struct { char pad0[0xC]; unsigned char code; char pad0D[3]; } Item;
typedef struct { char pad0[0xD0]; int index; } Entry;
typedef struct Node Node;

extern Item D_00171690[];
extern char D_00281CD8[];
extern float D_00175240[];
extern float D_00281E40[];
extern float D_00281E00[];
extern Node *D_00281E84[1];
extern int D_00161FC8;
extern float D_00161FCC[1];
extern Entry *D_00161FD0;
extern int D_00161FD4;
extern float D_00162008[];
extern float D_00281CD0;

extern void *memset(void *p, int c, unsigned int n);
extern void func_021E60(int index, unsigned char value, unsigned char bit);
extern void func_0BB908(void);
extern void func_0BBA40(void);
extern Entry *func_0A88E0(char *set, unsigned int index);
extern int func_021D98(int offset, unsigned char mask);
extern int func_0A7E50(char *set, unsigned int index);
extern void func_0BBB60(void);
extern void func_0BC3A0(void);

void func_0BB5F0(void)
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

    func_021E60(0x9A, 1, 0);
    func_0BB908();
    func_0BBA40();
    for (id = 0xFB2; id < 0xFB9; id++) {
        i = id - 0xFB2;
        entry = func_0A88E0(D_00281CD8, i);
        item = &D_00171690[entry->index];
        code = func_021D98(0x9B, 0xFF);
        if (item->code == code) {
            func_0A7E50(D_00281CD8, i);
            D_00161FD0 = entry;
            break;
        }
    }
    node = D_00281E84;
    D_00161FD4 = 0;
    m = D_00281E40;
    src = D_00175240;
    m2 = D_00281E00;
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
    colour = D_00162008;
    D_00281CD0 = colour[3];
    m2[0] = 1.0f;
    m2[5] = 1.0f;
    m2[10] = 1.0f;
    D_00161FCC[0] = 1.0f;
    D_00161FC8 = 0;
    func_0BBB60();
    func_0BC3A0();
}
