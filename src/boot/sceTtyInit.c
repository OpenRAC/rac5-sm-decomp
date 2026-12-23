/* RAC5 role
 * Symbol: sceTtyInit
 * Name: sceTtyInit
 * Kind: recovered
 * Subsystem: Kernel library / Debug output
 * Confidence: high
 * Behavior: Opens the debug terminal connection: writes the caches back,
 *   registers the event function for protocol 0x210, prepares the head of the
 *   outgoing packet and allocates the receive ring of 256 bytes. Returns 1, or
 *   0 when the connection cannot be opened.
 * Evidence: The boot symbol table names this address. sceDeci2Open receives
 *   func_01ED1D80 as the event function and the state D_01FE3A90.
 *   func_01ED1CD8 allocates the ring. The busy and length fields are volatile
 *   because the event function changes them at interrupt time.
 * Scope: SCUS_976.15, BOOT 0x01ED2160, one placement
 */

/* USA boot 0x01ED2160, 188 bytes. */
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

struct TtyRing;

struct TtyInitState {
    s32 unk0;
    volatile s32 unk4;
    volatile s32 unk8;
    volatile s32 unkC;
    s32 unk10;
    s32 unk14;
    struct TtyRing *ring;
};
struct TtyMmio {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u8 unk6;
    u8 unk7;
    u32 unk8;
};

extern struct TtyInitState D_01FE3A90;
extern u8 D_01FE3AC0[];   /* 0x01FE3AC0: uncached packet header */
extern u8 D_01FE3C00[];   /* 0x01FE3C00: second uncached block */
extern s32 FlushCache(s32);
extern s32 sceDeci2Open(s32, void *, void *);
extern void func_01ED1D80(int event, int count, struct TtyInitState *state);
extern struct TtyRing *func_01ED1CD8(s32 capacity);

s32 sceTtyInit(void) {
    struct TtyInitState *state = &D_01FE3A90;
    struct TtyMmio *p;
    struct TtyMmio *q;

    FlushCache(0);
    *(volatile s32 *)&state->unk0 = sceDeci2Open(0x210, state, &func_01ED1D80);
    if (state->unk0 < 0) {
        return 0;
    }
    state->unkC = 0;
    state->unk4 = 0;
    state->unk8 = 0;
    q = (struct TtyMmio *)((u32)D_01FE3C00 | 0x20000000);
    p = (struct TtyMmio *)((u32)D_01FE3AC0 | 0x20000000);
    state->unk14 = (s32)q;
    state->unk10 = (s32)p;
    p->unk4 = 0x210;
    p->unk6 = 0x45;
    p->unk7 = 0x48;
    p->unk2 = 0;
    p->unk8 = 0;
    state->ring = func_01ED1CD8(0x100);
    return 1;
}
