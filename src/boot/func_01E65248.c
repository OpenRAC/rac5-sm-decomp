/* RAC5 role
 * Symbol: func_01E65248
 * Name: InitMcpClientStatics
 * Kind: descriptive
 * Subsystem: Memory card screen / Startup
 * Confidence: high
 * Behavior: Constructs or destroys the static objects of the MCP client unit
 *   at the default priority. Construction sets a vector to 0, 0, 0, 1 and
 *   builds the mutexes, the memory card state stack and the HUD prompt queue
 *   inside the shared globals; destruction takes the same members apart in
 *   reverse order.
 * Evidence: The global constructor and destructor stubs of
 *   CORE/mcpclient.cpp call this address with 1 and 0. __8HIGMutex, the Stack
 *   and the Queue constructors and their destructors name the member types.
 *   What each mutex guards is not established.
 * Scope: SCUS_976.15, BOOT 0x01E65248, one placement
 */

/* USA boot 0x01E65248, 376 bytes. */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} InitVector;

typedef struct {
    int semaphore;
} HIGMutex;

typedef struct {
    unsigned char base[0x80];
    int field80;
} MemcardStateStack;

typedef struct {
    unsigned char base[0x60];
    int field60;
    int field64;
    int field68;
} HudPromptQueue;

typedef struct {
    HIGMutex mutex;
    int pad04[3];
    MemcardStateStack states;
} MemcardClient;

typedef struct {
    unsigned char pad00000[0x2C];
    HIGMutex mutex2C;
    HIGMutex mutex30;
    unsigned char pad00034[0x16C];
    HIGMutex mutex1A0;
    unsigned char pad001A4[0x1C];
    HIGMutex mutex1C0;
    unsigned char pad001C4[0x108];
    HIGMutex mutex2CC;
    unsigned char pad002D0[0x14CF0];
    MemcardClient memcard;
    unsigned char pad15054[0x80];
    HudPromptQueue prompts;
    HIGMutex mutex15140;
    HIGMutex mutex15144;
} McpGlobals;

extern InitVector D_01F4A730;
extern McpGlobals g_McpGlobals;

extern void *__8HIGMutex(HIGMutex *self);
extern void _$_8HIGMutex(HIGMutex *self, int flags);
extern MemcardStateStack *__t5Stack2Z19tMEMCARD_STATE_NODEUi8(MemcardStateStack *self);
extern void _$_t5Stack2Z19tMEMCARD_STATE_NODEUi8(MemcardStateStack *self, unsigned int flags);
extern HudPromptQueue *__t5Queue2Z14tHUDPROMQ_NODEUi8(HudPromptQueue *self);
extern void _$_t5Queue2Z14tHUDPROMQ_NODEUi8(void *self, int flags);

static inline void ConstructMemcardClient(MemcardClient *self)
{
    __8HIGMutex(&self->mutex);
    __t5Stack2Z19tMEMCARD_STATE_NODEUi8(&self->states);
}

static inline void DestroyMemcardClient(MemcardClient *self)
{
    _$_t5Stack2Z19tMEMCARD_STATE_NODEUi8(&self->states, 2);
    _$_8HIGMutex(&self->mutex, 2);
}

static inline void ConstructMcpGlobals(McpGlobals *self)
{
    __8HIGMutex(&self->mutex2C);
    __8HIGMutex(&self->mutex30);
    __8HIGMutex(&self->mutex1A0);
    __8HIGMutex(&self->mutex1C0);
    __8HIGMutex(&self->mutex2CC);
    ConstructMemcardClient(&self->memcard);
    __t5Queue2Z14tHUDPROMQ_NODEUi8(&self->prompts);
    __8HIGMutex(&self->mutex15140);
    __8HIGMutex(&self->mutex15144);
}

static inline void DestroyMcpGlobals(McpGlobals *self)
{
    _$_8HIGMutex(&self->mutex15144, 2);
    _$_8HIGMutex(&self->mutex15140, 2);
    _$_t5Queue2Z14tHUDPROMQ_NODEUi8(&self->prompts, 2);
    DestroyMemcardClient(&self->memcard);
    _$_8HIGMutex(&self->mutex2CC, 2);
    _$_8HIGMutex(&self->mutex1C0, 2);
    _$_8HIGMutex(&self->mutex1A0, 2);
    _$_8HIGMutex(&self->mutex30, 2);
    _$_8HIGMutex(&self->mutex2C, 2);
}

void func_01E65248(int initialize, unsigned int priority)
{
    if (priority != 0xFFFF)
        return;
    if (initialize) {
        D_01F4A730.x = 0.0f;
        D_01F4A730.y = 0.0f;
        D_01F4A730.z = 0.0f;
        D_01F4A730.w = 1.0f;
        ConstructMcpGlobals(&g_McpGlobals);
    } else {
        DestroyMcpGlobals(&g_McpGlobals);
    }
}
