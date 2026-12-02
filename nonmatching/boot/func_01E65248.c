typedef struct { int semaphore; } HIGMutex;

typedef struct {
    unsigned char base[0x80];
    int field80;
} MemcardStateStack;

typedef struct {
    unsigned char base[0x60];
    int field60, field64, field68;
} HudPromptQueue;

typedef struct {
    float setup[4];
    unsigned char fields00[0x2c];
    HIGMutex mutex2c, mutex30;
    unsigned char fields34[0x16c];
    HIGMutex mutex1a0;
    unsigned char fields1a4[0x1c];
    HIGMutex mutex1c0;
    unsigned char fields1c4[0x108];
    HIGMutex mutex2cc;
} InitialState;

typedef struct {
    HIGMutex memcard_mutex;
    unsigned char fields04[0x0c];
    MemcardStateStack stack;
    unsigned char fields94[0x80];
    HudPromptQueue queue;
    HIGMutex mutex180, mutex184;
} StaticTail;

extern InitialState D_01F4A730;
extern StaticTail D_01F5F700;
extern void *__8HIGMutex(HIGMutex *);
extern MemcardStateStack *__t5Stack2Z19tMEMCARD_STATE_NODEUi8(MemcardStateStack *);
extern HudPromptQueue *__t5Queue2Z14tHUDPROMQ_NODEUi8(HudPromptQueue *);
extern void _$_8HIGMutex(HIGMutex *, int);
extern void _$_t5Stack2Z19tMEMCARD_STATE_NODEUi8(MemcardStateStack *, int);
extern void _$_t5Queue2Z14tHUDPROMQ_NODEUi8(HudPromptQueue *, int);

/* Static initialization and teardown for the MCP client translation unit. */
void func_01E65248(int initialize, int priority)
{
    if (priority != 65535)
        return;
    if (initialize) {
        D_01F4A730.setup[3] = 1.0f;
        D_01F4A730.setup[0] = 0.0f;
        D_01F4A730.setup[1] = 0.0f;
        D_01F4A730.setup[2] = 0.0f;
        __8HIGMutex(&D_01F4A730.mutex2c);
        __8HIGMutex(&D_01F4A730.mutex30);
        __8HIGMutex(&D_01F4A730.mutex1a0);
        __8HIGMutex(&D_01F4A730.mutex1c0);
        __8HIGMutex(&D_01F4A730.mutex2cc);
        __8HIGMutex(&D_01F5F700.memcard_mutex);
        __t5Stack2Z19tMEMCARD_STATE_NODEUi8(&D_01F5F700.stack);
        __t5Queue2Z14tHUDPROMQ_NODEUi8(&D_01F5F700.queue);
        __8HIGMutex(&D_01F5F700.mutex180);
        __8HIGMutex(&D_01F5F700.mutex184);
    } else {
        _$_8HIGMutex(&D_01F5F700.mutex184, 2);
        _$_8HIGMutex(&D_01F5F700.mutex180, 2);
        _$_t5Queue2Z14tHUDPROMQ_NODEUi8(&D_01F5F700.queue, 2);
        _$_t5Stack2Z19tMEMCARD_STATE_NODEUi8(&D_01F5F700.stack, 2);
        _$_8HIGMutex(&D_01F5F700.memcard_mutex, 2);
        _$_8HIGMutex(&D_01F4A730.mutex2cc, 2);
        _$_8HIGMutex(&D_01F4A730.mutex1c0, 2);
        _$_8HIGMutex(&D_01F4A730.mutex1a0, 2);
        _$_8HIGMutex(&D_01F4A730.mutex30, 2);
        _$_8HIGMutex(&D_01F4A730.mutex2c, 2);
    }
}
