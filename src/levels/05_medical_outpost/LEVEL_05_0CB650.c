/* RAC5 role
 * Symbol: func_0CB650
 * Name: OpenItemSetScreen
 * Kind: inferred
 * Subsystem: Interface / Item set
 * Confidence: medium
 * Behavior: Prepares a screen that shows a set of seven items. It marks one
 *   stored setting, builds the set, colours its entries, and selects the entry
 *   whose item code equals the value read at setting 0x9B. It then fills one
 *   4x4 matrix from a template with a fixed 0.115 offset, sets another to
 *   identity, clears the cached node and restarts the fade from full level.
 * Evidence: func_0CB968 registers seven entries and func_0CBAA0 colours
 *   them; func_0B7F50 stores the selected index in the set D_00317FD8;
 *   func_0CC400 is the fade state machine that uses D_001F1FC8 and D_001F1FCC.
 *   The original screen name and the meaning of D_001F1FD4 are unknown.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0CB650; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0CB650 */
typedef struct { char pad0[0xC]; unsigned char code; char pad0D[3]; } Item;
typedef struct { char pad0[0xD0]; int index; } Entry;
typedef struct Node Node;

extern Item D_00203110[];
extern char D_00317FD8[];
extern float D_00206CC0[];
extern float D_00318140[];
extern float D_00318100[];
extern Node *D_00318184[1];
extern int D_001F1FC8;
extern float D_001F1FCC[1];
extern Entry *D_001F1FD0;
extern int D_001F1FD4;
extern float D_001F2008[];
extern float D_00317FD0;

extern void *memset(void *p, int c, unsigned int n);
extern void func_026210(int index, unsigned char value, unsigned char bit);
extern void func_0CB968(void);
extern void func_0CBAA0(void);
extern Entry *func_0B89E0(char *set, unsigned int index);
extern int func_026148(int offset, unsigned char mask);
extern int func_0B7F50(char *set, unsigned int index);
extern void func_0CBBC0(void);
extern void func_0CC400(void);

void func_0CB650(void)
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

    func_026210(0x9A, 1, 0);
    func_0CB968();
    func_0CBAA0();
    for (id = 0xFB2; id < 0xFB9; id++) {
        i = id - 0xFB2;
        entry = func_0B89E0(D_00317FD8, i);
        item = &D_00203110[entry->index];
        code = func_026148(0x9B, 0xFF);
        if (item->code == code) {
            func_0B7F50(D_00317FD8, i);
            D_001F1FD0 = entry;
            break;
        }
    }
    node = D_00318184;
    D_001F1FD4 = 0;
    m = D_00318140;
    src = D_00206CC0;
    m2 = D_00318100;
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
    colour = D_001F2008;
    D_00317FD0 = colour[3];
    m2[0] = 1.0f;
    m2[5] = 1.0f;
    m2[10] = 1.0f;
    D_001F1FCC[0] = 1.0f;
    D_001F1FC8 = 0;
    func_0CBBC0();
    func_0CC400();
}
