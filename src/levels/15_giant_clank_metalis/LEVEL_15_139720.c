/* RAC5 role
 * Symbol: func_139720
 * Name: SyncMaxiGridTuning
 * Kind: inferred
 * Subsystem: Enemy / Wave grid tuning
 * Confidence: medium
 * Behavior: Exchanges the settings of a Maxi wave grid with its tuning
 *   table. A table entry with a value is converted into its setting, and an
 *   entry marked as unset is filled from the setting. Units change between
 *   seconds and frames and between degrees and radians. When a game flag is
 *   set both grid dimensions grow by half and one value is divided by 1.5. A
 *   table flag selects which of two parameter groups is filled before the
 *   set-up routine runs.
 * Evidence: func_139680 and func_139650 use -1000 as the mark of an unset
 *   entry and copy in the other direction for it. The accepted caller belongs
 *   to the source file GCS_WaveMaxiGrid. func_10E858 resets several
 *   sub-objects, and the meaning of most fields is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x139720, LEVEL_21.REL + 0x139720; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x139720 */
typedef struct {
    char pad_00[0x54];
    float *table_54;
} Obj;

typedef struct {
    float *rotation_00;
} Part;

typedef struct {
    char pad_00[4];
    float f_04;
    int kind_08;
    float f_0C;
    float f_10;
    float f_14;
    float f_18;
    float f_1C;
    float f_20;
    char pad_24[0x10];
    float f_34;
    float f_38;
    char pad_3C[4];
    float f_40;
    char pad_44[0xC];
    float f_50;
    char pad_54[4];
    int f_58;
    float f_5C;
    float f_60;
    int f_64;
    float f_68;
    float f_6C;
    int f_70;
    float f_74;
    float f_78;
} Output;

typedef struct {
    char pad_00[4];
    int *size_04;
    char pad_08[0xC];
    float f_14;
    char pad_18[0xC];
    float f_24;
    Part *part_28;
    Output *output_2C;
    char pad_30[4];
    float f_34;
    char pad_38[0x1C];
    float f_54;
    char pad_58[8];
    float f_60;
    float f_64;
    char pad_68[8];
    float f_70;
    float f_74;
    float f_78;
    float f_7C;
    char pad_80[0x10];
    float f_90;
} Settings;

extern int func_022148(void);
extern void func_139650(int *dst, int *src);
extern void func_139670(unsigned char *dst, const unsigned char *src);
extern void func_139680(float *dst, float *src, float k);
extern void func_1396C0(float *dst, float *src, float k);
extern void func_10E858(void *part, char *output);

void func_139720(Obj *obj, Settings *settings)
{
    unsigned char ranged;
    float *src;
    Output *out;
    Part *part;
    int *size;
    float *rotation;

    src = obj->table_54;
    part = settings->part_28;
    size = settings->size_04;
    out = settings->output_2C;
    rotation = part->rotation_00;
    func_1396C0(&settings->f_14, src + 6, 1.0f);
    func_139680(&settings->f_24, src + 2, 30.0f);
    func_1396C0(&settings->f_34, src + 9, -1.0f);
    func_1396C0(&settings->f_54, src + 9, 1.0f);
    func_139680(&settings->f_60, src + 5, 30.0f);
    func_139680(&settings->f_64, src + 3, 30.0f);
    func_139680(&settings->f_70, src + 14, 0.017453292f);
    func_139680(&settings->f_74, src + 15, 0.017453292f);
    func_139680(&settings->f_78, src + 16, 0.017453292f);
    func_1396C0(&settings->f_7C, src + 17, 1.0f);
    func_139680(&settings->f_90, src + 4, 30.0f);
    func_139650(size, (int *)(src + 12));
    func_139650(size + 1, (int *)(src + 13));
    if (func_022148() & 0xFF) {
        size[0] = size[0] * 3 / 2;
        size[1] = size[1] * 3 / 2;
        settings->f_90 = settings->f_90 / 1.5f;
    }
    func_139680(rotation + 1, src + 30, 0.017453292f);
    func_139680(rotation + 2, src + 31, 0.017453292f);
    func_139680(rotation + 3, src + 32, 0.017453292f);
    func_1396C0(rotation + 4, src + 27, 1.0f);
    func_139650(&out->f_58, (int *)(src + 20));
    func_139680(&out->f_60, src + 21, 30.0f);
    func_139680(&out->f_5C, src + 22, 30.0f);
    func_139650(&out->f_64, (int *)(src + 23));
    func_139680(&out->f_6C, src + 24, 30.0f);
    func_139680(&out->f_68, src + 25, 30.0f);
    func_139680(&out->f_74, src + 26, 30.0f);
    out->f_70 = out->f_64;
    out->f_78 = out->f_6C;
    func_139680(&out->f_04, src + 1, 1.0f);
    func_139680(&out->f_0C, src + 33, 0.033333335f);
    func_139680(&out->f_10, src + 34, 0.00111111125f);
    func_139670(&ranged, (unsigned char *)(src + 35));
    if (ranged) {
        out->kind_08 = 2;
        func_139680(&out->f_34, src + 36, 0.033333335f);
        func_139680(&out->f_38, src + 37, 0.00111111125f);
        func_1396C0(&out->f_40, src + 40, 1.0f);
    } else {
        out->kind_08 = 1;
        func_139680(&out->f_14, src + 36, 0.033333335f);
        func_139680(&out->f_18, src + 37, 0.00111111125f);
        func_139680(&out->f_1C, src + 38, 0.017453292f);
        func_139680(&out->f_20, src + 39, 0.017453292f);
    }
    func_139680(&out->f_50, src + 43, 30.0f);
    func_10E858(part, (char *)out);
}
