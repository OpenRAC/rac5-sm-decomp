/* RAC5 role
 * Symbol: func_0CCE90
 * Name: OpenItemSetScreen
 * Kind: inferred
 * Subsystem: Interface / Item set
 * Confidence: medium
 * Behavior: Prepares a screen that shows a set of seven items. It marks one
 *   stored setting, builds the set, colours its entries, and selects the entry
 *   whose item code equals the value read at setting 0x9B. It then fills one
 *   4x4 matrix from a template with a fixed 0.115 offset, sets another to
 *   identity, clears the cached node and restarts the fade from full level.
 * Evidence: func_0CD1A8 registers seven entries and func_0CD2E0 colours
 *   them; func_0B9790 stores the selected index in the set D_00346F98;
 *   func_0CDC40 is the fade state machine that uses D_0021B2C8 and D_0021B2CC.
 *   The original screen name and the meaning of D_0021B2D4 are unknown.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0CCE90; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0CCE90 */
typedef struct { char pad0[0xC]; unsigned char code; char pad0D[3]; } Item;
typedef struct { char pad0[0xD0]; int index; } Entry;
typedef struct Node Node;

extern Item D_0022D110[];
extern char D_00346F98[];
extern float D_00230CC0[];
extern float D_00347100[];
extern float D_003470C0[];
extern Node *D_00347144[1];
extern int D_0021B2C8;
extern float D_0021B2CC[1];
extern Entry *D_0021B2D0;
extern int D_0021B2D4;
extern float D_0021B308[];
extern float D_00346F90;

extern void *memset(void *p, int c, unsigned int n);
extern void func_0273B0(int index, unsigned char value, unsigned char bit);
extern void func_0CD1A8(void);
extern void func_0CD2E0(void);
extern Entry *func_0BA220(char *set, unsigned int index);
extern int func_0272E8(int offset, unsigned char mask);
extern int func_0B9790(char *set, unsigned int index);
extern void func_0CD400(void);
extern void func_0CDC40(void);

void func_0CCE90(void)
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

    func_0273B0(0x9A, 1, 0);
    func_0CD1A8();
    func_0CD2E0();
    for (id = 0xFB2; id < 0xFB9; id++) {
        i = id - 0xFB2;
        entry = func_0BA220(D_00346F98, i);
        item = &D_0022D110[entry->index];
        code = func_0272E8(0x9B, 0xFF);
        if (item->code == code) {
            func_0B9790(D_00346F98, i);
            D_0021B2D0 = entry;
            break;
        }
    }
    node = D_00347144;
    D_0021B2D4 = 0;
    m = D_00347100;
    src = D_00230CC0;
    m2 = D_003470C0;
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
    colour = D_0021B308;
    D_00346F90 = colour[3];
    m2[0] = 1.0f;
    m2[5] = 1.0f;
    m2[10] = 1.0f;
    D_0021B2CC[0] = 1.0f;
    D_0021B2C8 = 0;
    func_0CD400();
    func_0CDC40();
}
