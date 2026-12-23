/* RAC5 role
 * Symbol: MEMCARD_Init__FP12tMEMCARD_CMD
 * Name: MEMCARD_Init
 * Kind: recovered
 * Subsystem: Memory card / State
 * Confidence: high
 * Behavior: Prepares the memory card system for a client command record. It
 *   resets the shared card state, stores the record as the active client,
 *   pushes a first state node, sets the save titles, the slot and the
 *   language, and describes the save file. It then reads the icon file from
 *   disc and fills the 964-byte icon description with title, background color,
 *   lights and the icon name. Finally it starts the card library and returns 1
 *   on success, 0 without a record or when the library fails.
 * Evidence: The boot symbol table names this address, and main calls it
 *   once. Push and MEMCARD_InitStateNode are the state stack functions,
 *   HIT_fopen_internal, HIT_fread and HIT_fclose read the file named at
 *   D_01F1BF08, and sceMcInit is the card library start. The clear call passes
 *   0xFC as fill value and 0 as length, so it clears nothing. What
 *   func_01E62F28 does is not established here.
 * Scope: SCUS_976.15, BOOT 0x01E629E8, one placement
 */

/* USA boot 0x01E629E8, 1344 bytes. */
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
    unsigned int version;
    unsigned int size;
} SaveHeader;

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
    SaveHeader save;
} MemcardRegion;

typedef struct {
    int v[4][4];
} __attribute__((aligned(16))) IconBackground;

typedef struct {
    float v[3][4];
} __attribute__((aligned(16))) IconLights;

typedef struct {
    float v[4];
} __attribute__((aligned(16))) IconAmbient;

typedef struct {
    unsigned int head;
    unsigned short unknown_04;
    unsigned short title_offset;
    unsigned int unknown_08;
    unsigned int transparency;
    int background[4][4];
    float directions[3][4];
    float colors[3][4];
    float ambient[4];
    char title[0x44];
    char normal[0x40];
    char copy[0x40];
    char remove[0x40];
    unsigned char unknown_1c4[0x200];
} IconSystemData;

typedef struct {
    tMEMCARD_CMD *command;
} MemcardClientRef;

typedef struct {
    IconSystemData *data;
} IconSystemRef;

extern MemcardRegion memcard_region;
extern MemcardClientRef memcard_unk1EDC7B8;
extern unsigned char memcard_opFlowStarted;
extern unsigned int D_01EDC7BC;
extern unsigned int D_01F4AB3C;
extern SaveHeader *MEMCARD_sg_SaveData;
extern unsigned int MEMCARD_sg_SaveDataSize;
extern unsigned char *MEMCARD_sg_SaveIconData;
extern unsigned int MEMCARD_sg_SaveIconDataSize;
extern IconSystemRef MEMCARD_sg_SaveSysData;
extern unsigned int MEMCARD_sg_SaveSysDataSize;
extern unsigned char D_01F3C268[];
extern IconSystemData D_01F4A270;
extern const char D_01EDC208[], D_01EDC308[], D_01EDC408[];
extern const char D_01EDC530[], D_01EDC630[], D_01EDC7A0[];
extern unsigned char D_01EDC508[];
extern unsigned short D_01F28110[];
extern const char D_01F1BF08[], D_01F1BF20[];
extern const IconLights D_01F1BF30, D_01F1BF60;
extern const unsigned int D_01F1BF90;

extern void *memset(void *dst, int byte, unsigned int size);
extern void *memcpy(void *dst, const void *src, unsigned int size);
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
extern int func_01E62F28(int operation);

static inline void PushNewNode(void)
{
    tMEMCARD_STATE_NODE node;

    MEMCARD_InitStateNode__FP19tMEMCARD_STATE_NODE(&node);
    Push__t5Stack2Z19tMEMCARD_STATE_NODEUi8G19tMEMCARD_STATE_NODE(&memcard_unk1EDC7B8.command->stack, node);
}

int MEMCARD_Init__FP12tMEMCARD_CMD(tMEMCARD_CMD *command)
{
    int ok = 1; /* FAKEMATCH: the first value is never read; it only changes the branch at the end of the function; without it the code is 4 bytes longer */
    int handle;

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

    memset(command, 0xFC, 0);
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

    PushNewNode();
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
    MEMCARD_sg_SaveData = &memcard_region.save;
    MEMCARD_sg_SaveData->version = 1;
    MEMCARD_sg_SaveData->size = 0x13F60;

    MEMCARD_sg_SaveIconData = D_01F3C268;
    MEMCARD_sg_SaveIconDataSize = 0xE000;
    handle = HIT_fopen_internal__FPCcT0(D_01F1BF08, D_01F1BF20);
    if (handle) {
        MEMCARD_sg_SaveIconDataSize = HIT_fread__FPvUiUiPi(MEMCARD_sg_SaveIconData, 1, MEMCARD_sg_SaveIconDataSize, handle);
        HIT_fclose__FPi(handle);
    } else {
        MEMCARD_sg_SaveIconDataSize = 0;
    }

    {
        IconBackground background = {{
            {0x80, 0, 0, 0},
            {0, 0x80, 0, 0},
            {0, 0, 0x80, 0},
            {0x80, 0x80, 0x80, 0}
        }};
        IconLights directions = D_01F1BF30;
        IconLights colors = D_01F1BF60;
        IconAmbient ambient = {{0.5f, 0.5f, 0.5f, 0.0f}};

        MEMCARD_sg_SaveSysDataSize = sizeof(D_01F4A270);
        MEMCARD_sg_SaveSysData.data = &D_01F4A270;
        memset(&D_01F4A270, 0, sizeof(D_01F4A270));
        MEMCARD_sg_SaveSysData.data->head = D_01F1BF90;
        AsciiString2Sjis__FPUcPUs(D_01EDC508, D_01F28110);
        strncpy(MEMCARD_sg_SaveSysData.data->title, (const char *)D_01F28110, 0x44);
        MEMCARD_sg_SaveSysData.data->title_offset = 0x20;
        MEMCARD_sg_SaveSysData.data->transparency = 0x60;
        memcpy(MEMCARD_sg_SaveSysData.data->background, &background, sizeof(background));
        memcpy(MEMCARD_sg_SaveSysData.data->directions, &directions, sizeof(directions));
        memcpy(MEMCARD_sg_SaveSysData.data->colors, &colors, sizeof(colors));
        memcpy(MEMCARD_sg_SaveSysData.data->ambient, &ambient, sizeof(ambient));
        strncpy(MEMCARD_sg_SaveSysData.data->normal, D_01EDC7A0, 0x40);
        strncpy(MEMCARD_sg_SaveSysData.data->copy, D_01EDC7A0, 0x40);
        strncpy(MEMCARD_sg_SaveSysData.data->remove, D_01EDC7A0, 0x40);
    }

    memcard_opFlowStarted = 0;
    ok = sceMcInit() == 0;
    if (ok) {
        if (func_01E62F28(1))
            memcard_region.status = 0;
    }
    return ok;
}
