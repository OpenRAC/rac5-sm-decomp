/* RAC5 role
 * Symbol: func_138FA8
 * Name: SyncLancerGridTuning
 * Kind: inferred
 * Subsystem: Enemy / Wave grid tuning
 * Confidence: medium
 * Behavior: Exchanges the settings of a Lancer wave grid with its tuning
 *   table. A table entry with a value is converted into its setting, and an
 *   entry marked as unset is filled from the setting. Units change between
 *   seconds and frames and between degrees and radians. When a game flag is
 *   set both grid dimensions grow by half and one value is divided by 1.5. One
 *   rate gets a lower limit before the set-up routine runs.
 * Evidence: func_138F08 and func_138EE8 use -1000 as the mark of an unset
 *   entry and copy in the other direction for it. The accepted caller belongs
 *   to the source file GCS_WaveLancerGrid. func_022148 reads a flag of the
 *   save data, and the meaning of most fields is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x138FA8, LEVEL_21.REL + 0x138FA8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x138FA8 */
typedef struct Obj Obj;

typedef struct Src {
    char pad_00[0x54];
    float *table_54;
} Src;

typedef struct Blk {
    float *aux;
} Blk;

typedef struct Cfg {
    char pad_00[4];
    int *size;
    char pad_08[0xC];
    float f14;
    char pad_18[0xC];
    float f24;
    Blk *blk;
    float *out;
    char pad_30[4];
    float f34;
    char pad_38[0x1C];
    float f54;
    char pad_58[8];
    float f60;
    float f64;
    char pad_68[8];
    float f70;
    float f74;
    float f78;
    float f7c;
    char pad_80[0x10];
    float f90;
} Cfg;

extern void func_138F08(float *setting, float *entry, float k);
extern void func_138F48(float *setting, float *entry, float k);
extern void func_138EE8(int *setting, int *entry);
extern void func_10ABD8(int a0, Obj *s2);
extern int func_022148(void);

void func_138FA8(Src *src, Cfg *cfg)
{
    Blk *blk;
    float *out;
    float *table;
    int *size;
    float *aux;
    unsigned char enlarged;

    blk = cfg->blk;
    out = cfg->out;
    table = src->table_54;
    size = cfg->size;
    aux = blk->aux;
    out[0] = 0.0f;
    func_138F48(&cfg->f14, table + 7, 1.0f);
    func_138F08(&cfg->f24, table + 3, 30.0f);
    func_138F48(&cfg->f34, table + 10, -1.0f);
    func_138F48(&cfg->f54, table + 10, 1.0f);
    func_138F08(&cfg->f60, table + 6, 30.0f);
    func_138F08(&cfg->f64, table + 4, 30.0f);
    func_138F08(&cfg->f70, table + 15, 0.017453292f);
    func_138F08(&cfg->f74, table + 16, 0.017453292f);
    func_138F08(&cfg->f78, table + 17, 0.017453292f);
    func_138F48(&cfg->f7c, table + 18, 1.0f);
    func_138F08(&cfg->f90, table + 5, 30.0f);
    func_138EE8(size, (int *)(table + 13));
    func_138EE8(size + 1, (int *)(table + 14));
    enlarged = func_022148();
    if (enlarged) {
        size[0] = (size[0] * 3) / 2;
        size[1] = (size[1] * 3) / 2;
        cfg->f90 = cfg->f90 / 1.5f;
    }
    func_138F08(aux + 1, table + 24, 0.017453292f);
    func_138F08(aux + 2, table + 25, 0.017453292f);
    func_138F08(aux + 3, table + 26, 0.017453292f);
    func_138F48(aux + 4, table + 21, 1.0f);
    func_138F08(out + 1, table + 1, 1.0f);
    func_138F08(out + 2, table + 2, 1.0f);
    func_138F08(out + 3, table + 27, 0.033333335f);
    func_138F08(out + 4, table + 28, 0.00111111125f);
    if (out[4] < out[3] * 0.033333335f)
        out[4] = out[3] * 0.033333335f;
    func_138F08(out + 5, table + 29, 0.033333335f);
    func_138F08(out + 6, table + 30, 0.00111111125f);
    func_138F08(out + 7, table + 31, 0.017453292f);
    func_138F08(out + 8, table + 32, 0.017453292f);
    func_138F08(out + 13, table + 33, 30.0f);
    func_138F08(out + 14, table + 34, 30.0f);
    func_138F48(out + 15, table + 35, 1.0f);
    func_138F08(out + 18, table + 38, 0.033333335f);
    func_138F08(out + 19, table + 39, 0.00111111125f);
    func_138F08(out + 20, table + 40, 1.0f);
    func_138F08(out + 21, table + 41, 1.0f);
    func_138F08(out + 22, table + 42, 1.0f);
    func_10ABD8((int)blk, (Obj *)out);
}
