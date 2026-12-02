/* USA LEVEL_05 0x17F458, pinned / gnu-ee-trial, -O2 -G0.
 * 1308/1340 linked bytes, 329 differing words from the entry frame.
 * Recover the table's original row cursor and the resource temporary lifetimes. */

typedef struct {
    float color[4];
    float position[4];
} RowData;

typedef struct {
    RowData data;
    unsigned char gap_20[0x10];
} Row;

extern unsigned int D_00283C80[];
extern unsigned int D_001F76EC;
extern unsigned int D_001F76F0;
extern unsigned int D_001F76F4;
extern unsigned int D_001F76F8;
extern unsigned int D_001F76FC;
extern int D_003829F0;
extern unsigned char D_003829F8[];
extern unsigned char D_00382FA0[];
extern const unsigned int D_002109A8[];
extern const float D_002109C8[];
extern int D_001F76C0;
extern int D_001F76C4;

extern int func_0E9220(unsigned int, unsigned int, unsigned int, unsigned int,
                       unsigned int, unsigned int, unsigned int);
extern void func_09AA18(void *, int, int, unsigned int, unsigned int, float, float);
extern int func_1259E0(unsigned int);

static __inline__ void SetRow(RowData *row, unsigned int color, float horizontal,
                             float vertical)
{
    row->color[0] = (float)(color & 0xFF) * 0.5f;
    row->color[1] = (float)((color & 0xFF00) >> 8) * 0.5f;
    row->color[2] = (float)((color & 0xFF0000) >> 16) * 0.5f;
    row->color[3] = (float)(color >> 24) * 0.5f;
    row->position[0] = 0.0f * vertical + 1.0f * horizontal;
    row->position[1] = 0.0f * vertical + 0.0f * horizontal;
    row->position[2] = 1.0f * vertical + 0.0f * horizontal;
    row->position[3] = 1.0f;
}

void func_17F458(void)
{
    unsigned int resource_mask = 0xF800FFFF;
    Row *row = (Row *)(D_003829F8 + 0x10);
    int handle;
    unsigned int material_a;
    unsigned int material_b;
    unsigned int material_c;
    unsigned int material_d;
    unsigned int material_e;
    int i;

    handle = func_0E9220(16, D_00283C80[26], 0, 0, 0, 0, 1);
    material_a = (D_001F76EC & resource_mask) | D_00283C80[13] << 16;
    material_b = (D_001F76F0 & resource_mask) | D_00283C80[7] << 16;
    material_c = (D_001F76F4 & resource_mask) | D_00283C80[26] << 16;
    material_d = (D_001F76F8 & resource_mask) | D_00283C80[152] << 16;
    material_e = (D_001F76FC & resource_mask) | D_00283C80[7] << 16;
    D_001F76EC = material_a;
    D_003829F0 = handle;
    D_001F76F0 = material_b;
    D_001F76F4 = material_c;
    D_001F76F8 = material_d;
    D_001F76FC = material_e;
    func_09AA18(D_00382FA0, 0x22, 16, 0xFF0000AAu, 0xFF, 0.2f, 1.0f);

    SetRow(&row[0].data, 0xFFFFFFFFu, 0.0f, 0.0f);
    row[1].data = row[0].data;
    for (i = 0; i < 7; i++, row += 4) {
        float horizontal = 1.5f * D_002109C8[i];
        float vertical = 15.0f * D_002109C8[i];
        SetRow(&row[2].data, D_002109A8[i], -horizontal, vertical);
        row[3].data = row[0].data;
        SetRow(&row[4].data, D_002109A8[i], horizontal, vertical);
        row[5].data = row[2].data;
    }
    D_001F76C0 = func_1259E0(0x8C55B7E7u);
    D_001F76C4 = func_1259E0(0xEC58D808u);
}
