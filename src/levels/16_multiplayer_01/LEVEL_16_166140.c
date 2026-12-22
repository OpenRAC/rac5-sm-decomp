/* RAC5 role
 * Symbol: func_166140
 * Name: ActivatePowerCell
 * Kind: descriptive
 * Subsystem: Multiplayer / Power cell
 * Confidence: medium
 * Behavior: Clears two words of the work record of the power cell and
 *   returns -1 when a match mode is set. Otherwise it looks up one texture
 *   entry by its hash once and stores the start and end of its data,
 *   multiplies the matrix of the cell by a constant 3x3 matrix, switches its
 *   trail on when the cell state is 1, writes a slot number into a shared
 *   texture word and returns 1.
 * Evidence: The class callback is PowerCell::activate; func_1040F8 is the
 *   matrix product, func_112E00 returns the mode and func_166878 sets the
 *   state byte 0x45 and starts or stops the effect. The hash 0x5943ECB5 and
 *   the byte at 0x77 are not identified.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x166140; one complete USA placement
 */

/* LEVEL_16.REL:0x166140 */
typedef struct {
    char pad0[0xC];
    int first;
    char pad10[0x14];
    unsigned int key;
    char pad28[8];
    int blocks;
    char pad34[0x10];
} Texture;

typedef struct {
    char pad0[0x34];
    Texture *entries;
    unsigned int count;
} TextureTable;

typedef struct {
    float m[9];
} Matrix3;

typedef struct {
    char pad0[0x1C];
    unsigned int w1C;
} Slots;

typedef struct {
    int w0;
    char pad4[0x3C];
    int w40;
} Work;

typedef struct {
    char pad0[0x45];
    unsigned char b45;
    char pad46[0x12];
    Work *work;
    char pad5C[0x1B];
    char b77;
} Cell;

extern int D_001BE004[1];
extern int D_001BE008;
extern unsigned int D_001BE00C;
extern TextureTable *D_001B48A0;
extern Matrix3 D_001D65D8;
extern Slots D_0024E240;

extern unsigned int func_112E00(void);
extern void func_1040F8(float *out, float *matrix, float *rows);
extern void func_166878(char *cell, int on);

static __inline__ Texture *FindTexture(unsigned int key)
{
    TextureTable *table = D_001B48A0;
    unsigned int i;

    for (i = 0; i < table->count; i++) {
        if (table->entries[i].key == key)
            return &table->entries[i];
    }
    return 0;
}

int func_166140(Cell *cell)
{
    Matrix3 rows;
    Texture *texture;
    Work *work;

    work = cell->work;
    work->w0 = 0;
    work->w40 = 0;
    if (func_112E00())
        return -1;
    if (D_001BE004[0] == 0) {
        texture = FindTexture(0x5943ECB5);
        if (texture != 0) {
            D_001BE004[0] = texture->first;
            D_001BE008 = D_001BE004[0] + (texture->blocks << 7);
        }
    }
    rows = D_001D65D8;
    func_1040F8((float *)cell, (float *)cell, rows.m);
    if (cell->b45 == 1)
        func_166878((char *)cell, 1);
    D_001BE00C = (D_001BE00C & 0xF800FFFF) | (D_0024E240.w1C << 16);
    cell->b77 = 0x40;
    return 1;
}
