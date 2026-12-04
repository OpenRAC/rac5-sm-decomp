/* USA boot SND_PlayATRAC__FPCcPifb at 0x01E92570.
 * Based on Linkinito's retained reconstruction. The second parameter carries
 * the packed left and right table indices in its pointer bits. A zero token
 * asks SND_AtracOpen to resolve the name. The mixed EE call supplies the
 * boolean loop flag as 0 or 1 in the third integer argument register.
 * The 12-byte WAD entries hold a byte offset at +8. The original uses the
 * last available slot and leaves the existing pause-request byte intact.
 * GNU trial -O2 -G0 with the pinned assembler and SN linker emits 460 bytes,
 * with 32 differing words from +0xE0. Reopen when the actual table pointer
 * and base-sector loads can be scheduled as in retail with scalar globals.
 */
typedef struct {
    unsigned int field00;
    char name[0x5C];
    float field60;
    int pad64;
    float volume;
    unsigned char loop;
    char _pad6D[3];
    unsigned int playing;
    int field74;
    unsigned char field78;
    unsigned char field79;
    unsigned char field7A;
    unsigned char field7B;
} ATRACInstance;

typedef struct {
    unsigned int signature;
    unsigned int unknown04;
    unsigned int byteOffset;
} VagEntry;

extern VagEntry *g_VagWadEntries;
extern unsigned int g_VAGWADLOC;
extern ATRACInstance g_AtracInstances[];
extern int SND_AtracOpen__FPCc(const char *name);
extern int SND_IsATRACPlaying__FP13ATRACInstance(ATRACInstance *p);
extern void SND_FadeATRACInstance__FP13ATRACInstanceff(ATRACInstance *p, float start, float duration);
extern char *strncpy(char *dst, const char *src, unsigned int n);
extern void func_1E92E48(int result, long data);
extern void snd_PlayVAGStreamByLocEx_CB(int a0, int a1, int a2, int a3, int a4, int a5,
                                        int a6, int a7, int a8, int a9, int a10,
                                        long long a11);

ATRACInstance *SND_PlayATRAC__FPCcPifb(const char *name, int *streamId, float volume, int loop) {
    ATRACInstance *p;
    ATRACInstance *end;
    ATRACInstance *slot;
    unsigned int loLoc;
    unsigned int hiLoc;
    unsigned int base;
    unsigned int id = (unsigned int)streamId;

    if (g_VagWadEntries) {
        slot = 0;
        if (!id) {
            id = SND_AtracOpen__FPCc(name);
            if (!id) {
                return 0;
            }
        }
        p = g_AtracInstances;
        end = p + 2;
        do {
            if (SND_IsATRACPlaying__FP13ATRACInstance(p)) {
                if (p->field00 == id) {
                    SND_FadeATRACInstance__FP13ATRACInstanceff(p, 0.2f, 1.0f);
                    return p;
                }
            } else {
                slot = p;
            }
            p++;
        } while (p < end);
        if (slot) {
            if (name) {
                strncpy(slot->name, name, 0x50);
            } else {
                slot->name[0] = 0;
            }
            slot->volume = volume;
            slot->field60 = 0.0f;
            slot->field00 = id;
            base = g_VAGWADLOC;
            loLoc = g_VagWadEntries[id & 0xFFFF].byteOffset;
            hiLoc = g_VagWadEntries[id >> 16].byteOffset;
            slot->playing = 0xFFFFFFFF;
            snd_PlayVAGStreamByLocEx_CB(
                base + (loLoc >> 11), base + (hiLoc >> 11), loLoc & 0x7FF, hiLoc & 0x7FF,
                0x400, 0, loop ? 2 : 1, 0, 0, loop ? 0 : 4,
                (int)func_1E92E48, (long long)slot);
            slot->loop = loop;
            slot->field78 = 0;
            slot->field7A = 0;
            slot->field7B = 0;
            return slot;
        }
    }
    return 0;
}
