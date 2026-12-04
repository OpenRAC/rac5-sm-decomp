/* USA boot, measured December 2026 with pinned and pinned.
 * Linked text is 1336 of 1344 bytes. 285 words differ, first byte +0x4.
 * Check the temporary passed to Push against the EE aggregate-copy sequence
 * before retrying the frame.
 */

typedef unsigned int QW __attribute__((mode(TI)));

typedef struct tMEMCARD_STATE_NODE {
    int field0;
    int field4;
    int field8;
    int fieldC;
} tMEMCARD_STATE_NODE;

typedef struct {
    tMEMCARD_STATE_NODE data[8];
    unsigned int count;
} tStack2Z19tMEMCARD_STATE_NODEUi8;

typedef struct tMEMCARD_CMD {
    unsigned int unknown_00;
    unsigned int request;
    unsigned int unknown_08;
    unsigned int state;
    tStack2Z19tMEMCARD_STATE_NODEUi8 stack;
    unsigned int flags;
    unsigned char unknown_98[12];
    unsigned int field_a4;
    unsigned int unknown_a8;
    unsigned int field_ac;
    unsigned int field_b0;
    unsigned int field_b4;
    unsigned int field_b8;
    unsigned int field_bc;
    unsigned int field_c0;
    unsigned int field_c4;
    const char *single_title;
    const char *single_save;
    const char *single_description;
    const char *multi_save;
    const char *multi_description;
    int slot;
    unsigned char unknown_e0[2];
    unsigned char field_e2;
    unsigned char unknown_e3;
    unsigned int language;
    unsigned char field_e8;
} tMEMCARD_CMD;

typedef struct {
    unsigned int field_00;
    unsigned int field_04;
    unsigned int field_08;
    unsigned int field_0c;
    int slot;
    unsigned int busy;
    unsigned char status;
    unsigned char field_19;
    unsigned char field_1a;
    unsigned char field_1b;
    unsigned char field_1c;
    unsigned char field_1d;
    unsigned char field_1e;
    unsigned char multiplayer;
    unsigned char write_header_only;
    unsigned char field_21;
    unsigned char unknown_22[2];
    unsigned int field_24;
    unsigned int field_28;
    unsigned int field_2c;
    unsigned int field_30;
    unsigned char unknown_34[8];
    unsigned int save_header[2];
} MemcardRegion;

typedef struct {
    unsigned int words[16];
} IconBackground;

typedef struct {
    unsigned int words[12];
} IconLightVectors;

typedef union {
    QW packets[3];
    IconLightVectors vectors;
} AlignedIconLightVectors;

typedef struct {
    float x, y, z, w;
} IconAmbient;

typedef struct {
    unsigned int signature;
    unsigned short unknown_04;
    unsigned short title_offset;
    unsigned int unknown_08;
    unsigned int transparency;
    IconBackground background;
    IconLightVectors directions;
    IconLightVectors colors;
    IconAmbient ambient;
    char title[0x44];
    char normal[0x40];
    char copy[0x40];
    char remove[0x40];
    unsigned char unknown_1c4[0x200];
} IconSystemData;

typedef struct {
    tMEMCARD_CMD *command;
} MemcardClientRef;

extern MemcardRegion memcard_region;
extern MemcardClientRef memcard_unk1EDC7B8;
extern unsigned char memcard_opFlowStarted;
extern unsigned int D_01EDC7BC;
extern unsigned int D_01F4AB3C;
extern unsigned int *MEMCARD_sg_SaveData;
extern unsigned int MEMCARD_sg_SaveDataSize;
extern unsigned char *MEMCARD_sg_SaveIconData;
extern unsigned int MEMCARD_sg_SaveIconDataSize;
extern IconSystemData *MEMCARD_sg_SaveSysData;
extern unsigned int MEMCARD_sg_SaveSysDataSize;
extern unsigned char D_01F3C268[];
extern IconSystemData D_01F4A270;
extern const char D_01EDC208[], D_01EDC308[], D_01EDC408[];
extern const char D_01EDC530[], D_01EDC630[], D_01EDC7A0[];
extern unsigned char D_01EDC508[];
extern unsigned short D_01F28110[];
extern const char D_01F1BF08[], D_01F1BF20[];
extern const QW D_01F1BF30[3], D_01F1BF60[3];
extern const unsigned int D_01F1BF90;

extern void *boot_memset(void *dst, int byte, unsigned int size) __asm__("memset");
extern char *strncpy(char *dst, const char *src, unsigned int size);
extern void MEMCARD_InitStateNode__FP19tMEMCARD_STATE_NODE(tMEMCARD_STATE_NODE *);
extern int Push__t5Stack2Z19tMEMCARD_STATE_NODEUi8G19tMEMCARD_STATE_NODE(
    tStack2Z19tMEMCARD_STATE_NODEUi8 *, tMEMCARD_STATE_NODE);
extern void func_01E62780(int slot);
extern unsigned int PLATSYS_HIGSYS_TranslateLanguageCommonParam__FUi(unsigned int);
extern int HIT_fopen_internal__FPCcT0(const char *name, const char *mode);
extern int HIT_fread__FPvUiUiPi(void *dst, unsigned int size, unsigned int count,
                               int handle);
extern void HIT_fclose__FPi(int handle);
extern void AsciiString2Sjis__FPUcPUs(unsigned char *src, unsigned short *dst);
extern int sceMcInit(void);
extern int memcard_unk1E62F28(int operation);

int MEMCARD_Init__FP12tMEMCARD_CMD(tMEMCARD_CMD *command)
{
    union {
        tMEMCARD_STATE_NODE initial;
        IconAmbient ambient;
    } local;
    IconBackground background;
    AlignedIconLightVectors directions, colors;
    int handle;
    int ok;

    if (!command)
        return 0;

    memcard_region.slot = -1;
    memcard_region.field_19 = 0;
    memcard_region.field_1b = 0;
    memcard_region.field_00 = 0;
    memcard_region.field_08 = 0;
    memcard_region.field_04 = 0;
    memcard_region.field_1c = 0;
    memcard_region.status = 0;
    memcard_region.field_2c = 0;
    memcard_region.field_28 = 0;
    memcard_region.field_24 = 0;
    memcard_region.field_30 = 0;
    memcard_region.field_1d = 0;
    memcard_region.field_1e = 0;
    memcard_region.write_header_only = 0;
    memcard_region.field_21 = 0;
    memcard_region.busy = 1;

    /* Retail passes the fill value and byte count in this order. */
    boot_memset(command, 0xFC, 0);
    memcard_unk1EDC7B8.command = command;
    command->field_a4 = 0;
    memcard_unk1EDC7B8.command->request = 0;
    memcard_unk1EDC7B8.command->state = 0;
    memcard_unk1EDC7B8.command->state = 0;
    memcard_unk1EDC7B8.command->field_b0 = 0;
    memcard_unk1EDC7B8.command->field_b4 = 0;
    memcard_unk1EDC7B8.command->field_c0 = 0;
    memcard_unk1EDC7B8.command->field_ac = 0;
    memcard_unk1EDC7B8.command->field_bc = 0;
    memcard_unk1EDC7B8.command->field_b8 = 0;
    memcard_unk1EDC7B8.command->field_e8 = 0;
    D_01EDC7BC = 0;
    memcard_unk1EDC7B8.command->flags |= 4;

    MEMCARD_InitStateNode__FP19tMEMCARD_STATE_NODE(&local.initial);
    Push__t5Stack2Z19tMEMCARD_STATE_NODEUi8G19tMEMCARD_STATE_NODE(
        &memcard_unk1EDC7B8.command->stack, local.initial);
    memcard_unk1EDC7B8.command->single_title = D_01EDC208;
    memcard_unk1EDC7B8.command->single_save = D_01EDC308;
    memcard_unk1EDC7B8.command->single_description = D_01EDC408;
    memcard_unk1EDC7B8.command->multi_save = D_01EDC530;
    memcard_unk1EDC7B8.command->multi_description = D_01EDC630;
    memcard_unk1EDC7B8.command->field_c4 = 0;
    memcard_unk1EDC7B8.command->field_e2 = 0;
    func_01E62780(-1);
    memcard_unk1EDC7B8.command->language =
        PLATSYS_HIGSYS_TranslateLanguageCommonParam__FUi(D_01F4AB3C);

    MEMCARD_sg_SaveDataSize = 0x4FEC0;
    memcard_region.save_header[0] = 1;
    memcard_region.save_header[1] = 0x13F60;
    MEMCARD_sg_SaveData = memcard_region.save_header;
    MEMCARD_sg_SaveIconData = D_01F3C268;
    MEMCARD_sg_SaveIconDataSize = 0xE000;
    handle = HIT_fopen_internal__FPCcT0(D_01F1BF08, D_01F1BF20);
    if (handle == 0) {
        MEMCARD_sg_SaveIconDataSize = 0;
    } else {
        MEMCARD_sg_SaveIconDataSize = HIT_fread__FPvUiUiPi(
            MEMCARD_sg_SaveIconData, 1, MEMCARD_sg_SaveIconDataSize, handle);
        HIT_fclose__FPi(handle);
    }

    boot_memset(&background, 0, sizeof background);
    background.words[0] = 0x80;
    background.words[5] = 0x80;
    background.words[10] = 0x80;
    background.words[12] = 0x80;
    background.words[13] = 0x80;
    background.words[14] = 0x80;
    directions.packets[0] = D_01F1BF30[0];
    directions.packets[1] = D_01F1BF30[1];
    directions.packets[2] = D_01F1BF30[2];
    colors.packets[0] = D_01F1BF60[0];
    colors.packets[1] = D_01F1BF60[1];
    colors.packets[2] = D_01F1BF60[2];
    local.ambient.x = 0.5f;
    local.ambient.y = 0.5f;
    local.ambient.z = 0.5f;
    local.ambient.w = 0.0f;

    MEMCARD_sg_SaveSysDataSize = sizeof D_01F4A270;
    MEMCARD_sg_SaveSysData = &D_01F4A270;
    boot_memset(&D_01F4A270, 0, sizeof D_01F4A270);
    MEMCARD_sg_SaveSysData->signature = D_01F1BF90;
    AsciiString2Sjis__FPUcPUs(D_01EDC508, D_01F28110);
    strncpy(MEMCARD_sg_SaveSysData->title, (const char *)D_01F28110, 0x44);
    MEMCARD_sg_SaveSysData->title_offset = 0x20;
    MEMCARD_sg_SaveSysData->transparency = 0x60;
    MEMCARD_sg_SaveSysData->background = background;
    MEMCARD_sg_SaveSysData->directions = directions.vectors;
    MEMCARD_sg_SaveSysData->colors = colors.vectors;
    MEMCARD_sg_SaveSysData->ambient = local.ambient;
    strncpy(MEMCARD_sg_SaveSysData->normal, D_01EDC7A0, 0x40);
    strncpy(MEMCARD_sg_SaveSysData->copy, D_01EDC7A0, 0x40);
    strncpy(MEMCARD_sg_SaveSysData->remove, D_01EDC7A0, 0x40);

    memcard_opFlowStarted = 0;
    ok = sceMcInit() == 0;
    if (ok && memcard_unk1E62F28(1))
        memcard_region.status = 0;
    return ok;
}
