/* RAC5 role
 * Symbol: func_0C3EE0
 * Name: OpenItemSetScreen
 * Kind: inferred
 * Subsystem: Interface / Item set
 * Confidence: medium
 * Behavior: Prepares a screen that shows a set of seven items. It marks one
 *   stored setting, builds the set, colours its entries, and selects the entry
 *   whose item code equals the value read at setting 0x9B. It then fills one
 *   4x4 matrix from a template with a fixed 0.115 offset, sets another to
 *   identity, clears the cached node and restarts the fade from full level.
 * Evidence: func_0C41F8 registers seven entries and func_0C4330 colours
 *   them; func_0B0740 stores the selected index in the set D_002FD558;
 *   func_0C4C90 is the fade state machine that uses D_001D6048 and D_001D604C.
 *   The original screen name and the meaning of D_001D6054 are unknown.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0C3EE0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0C3EE0 */
typedef struct { char pad0[0xC]; unsigned char code; char pad0D[3]; } Item;
typedef struct { char pad0[0xD0]; int index; } Entry;
typedef struct Node Node;

extern Item D_001E7390[];
extern char D_002FD558[];
extern float D_001EAF40[];
extern float D_002FD6C0[];
extern float D_002FD680[];
extern Node *D_002FD704[1];
extern int D_001D6048;
extern float D_001D604C[1];
extern Entry *D_001D6050;
extern int D_001D6054;
extern float D_001D6088[];
extern float D_002FD550;

extern void *memset(void *p, int c, unsigned int n);
extern void func_025228(int index, unsigned char value, unsigned char bit);
extern void func_0C41F8(void);
extern void func_0C4330(void);
extern Entry *func_0B11D0(char *set, unsigned int index);
extern int func_025160(int offset, unsigned char mask);
extern int func_0B0740(char *set, unsigned int index);
extern void func_0C4450(void);
extern void func_0C4C90(void);

void func_0C3EE0(void)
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

    func_025228(0x9A, 1, 0);
    func_0C41F8();
    func_0C4330();
    for (id = 0xFB2; id < 0xFB9; id++) {
        i = id - 0xFB2;
        entry = func_0B11D0(D_002FD558, i);
        item = &D_001E7390[entry->index];
        code = func_025160(0x9B, 0xFF);
        if (item->code == code) {
            func_0B0740(D_002FD558, i);
            D_001D6050 = entry;
            break;
        }
    }
    node = D_002FD704;
    D_001D6054 = 0;
    m = D_002FD6C0;
    src = D_001EAF40;
    m2 = D_002FD680;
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
    colour = D_001D6088;
    D_002FD550 = colour[3];
    m2[0] = 1.0f;
    m2[5] = 1.0f;
    m2[10] = 1.0f;
    D_001D604C[0] = 1.0f;
    D_001D6048 = 0;
    func_0C4450();
    func_0C4C90();
}
