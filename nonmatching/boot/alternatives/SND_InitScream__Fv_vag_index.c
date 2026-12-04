/*
 * USA boot SCUS_976.15, 0x01E90B08..0x01E90D30.
 * Reconstructed from retail. Initializes video and audio services and loads
 * the VAG index on demand. The file count is followed by twelve-byte
 * entries, and the byte count requested from HIT_fread is sector-rounded.
 * The read results are ignored. After IOP buffer allocation if needed, it
 * always selects playback mode zero.
 * The pinned boot GNU route (-O2 -G0) reproduces all 552 bytes at the
 * retail address and the object of the retained witness.
 * The accepted HIT_fseek declaration still needs review. The module loader
 * uses its result as a length, and the seek table maps mode two to zero
 * (absolute seek). A separate eight-byte gap follows this body.
 */
typedef struct {
    unsigned int signature;
    unsigned int offset;
    unsigned int size;
} VAG_WAD_ENTRY;

extern char D_01F1FFB0[];
extern char D_01F1FFC8[];
extern char *g_VagWadBuffer;
extern VAG_WAD_ENTRY *g_VagWadEntries;
extern int g_VagWadEntryCount;
extern void *g_IOP_Buffer;

extern int VID_InitBink__Fv(void);
extern void snd_StartSoundSystemEx(int mode);
extern int sceSdRemote(int cmd, ...);
extern void snd_PreAllocReverbWorkArea(int a, int b);
extern int snd_InitVAGStreamingEx(int a, int b, int c, int d);
extern int HIT_fopen_internal__FPCcT0(const char *name, const char *mode);
extern int HIT_fread__FPvUiUiPi(void *buf, unsigned int size, unsigned int count, int handle);
extern int HIT_fseek__FPii9SEEKPARAM(int handle, int offset, int mode);
extern void HIT_fclose__FPi(int handle);
extern void *PS2HEAP_Malloc__FUi(unsigned int size);
extern void *sceSifAllocIopHeap(int size);
extern void snd_SetPlaybackMode(int mode);

void SND_InitScream__Fv(void) {
    int buf[0x200];
    int handle;
    unsigned int size;

    VID_InitBink__Fv();
    snd_StartSoundSystemEx(6);
    sceSdRemote(1, 0x8020, 0x800);
    sceSdRemote(1, 0x8020, 0x801);
    sceSdRemote(1, 0x8010, 0x980, 0x3FFF);
    sceSdRemote(1, 0x8010, 0xA80, 0x3FFF);
    sceSdRemote(1, 0x8010, 0xB80, 0);
    sceSdRemote(1, 0x8010, 0xC80, 0);
    sceSdRemote(1, 0x8010, 0xB81, 0);
    sceSdRemote(1, 0x8010, 0xC81, 0);
    sceSdRemote(1, 0x8010, 0xD81, 0x7FFF);
    sceSdRemote(1, 0x8010, 0xE81, 0x7FFF);
    sceSdRemote(1, 0x8070, 0xA, 0x80);
    sceSdRemote(1, 0x8070, 2, 0);
    sceSdRemote(1, 0x8070, 3, 0);
    snd_PreAllocReverbWorkArea(3, 0);
    snd_InitVAGStreamingEx(4, 0xA000, 0, 0);
    if (!g_VagWadBuffer) {
        handle = HIT_fopen_internal__FPCcT0(D_01F1FFB0, D_01F1FFC8);
        if (handle) {
            HIT_fread__FPvUiUiPi(buf, 1, 0x800, handle);
            HIT_fseek__FPii9SEEKPARAM(handle, 0, 2);
            size = (buf[0] * 12 + 0x803) & -0x800;
            g_VagWadBuffer = PS2HEAP_Malloc__FUi(size);
            if (g_VagWadBuffer) {
                HIT_fread__FPvUiUiPi(g_VagWadBuffer, 1, size, handle);
                g_VagWadEntries = (VAG_WAD_ENTRY *)(g_VagWadBuffer + 4);
                g_VagWadEntryCount = buf[0];
            }
            HIT_fclose__FPi(handle);
        }
    }
    if (!g_IOP_Buffer) {
        g_IOP_Buffer = sceSifAllocIopHeap(0xD4800);
    }
    snd_SetPlaybackMode(0);
}
