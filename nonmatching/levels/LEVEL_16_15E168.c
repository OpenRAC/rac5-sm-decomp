/* USA LEVEL_16.REL:0x15E168, 292-byte particle and sound initializer.
 * The pinned profile links this body exactly in LEVEL_16. The LEVEL_17,
 * LEVEL_18 and LEVEL_19 links first differ at +0x04, +0x0C and +0x0C.
 * A further LEVEL_03 placement first differs at +0x04 and needs boundary
 * review. Local diagnostic links with the reviewed address sites reproduce
 * all five bodies. Reopen when the level gate can verify both callback
 * entries and the remaining local data roles at every placement.
 */
typedef struct ParticleLink ParticleLink;
typedef struct ParticleRenderContext ParticleRenderContext;

typedef struct SoundBlock {
    char pad00[0x18];
    float distance_18;
    float distance_1C;
} SoundBlock;

extern int D_0024E240[];
extern unsigned int D_001BDDEC;
extern unsigned int D_001BDDF0;
extern struct SoundSlot {
    SoundBlock *value;
} D_001BDDF4;
extern int D_002E5348;
extern int D_002E534C;

/* The particle cache stores the draw and update callbacks in its four-word key. */
extern int func_15E5C8(void *packet, int capacity, ParticleLink *link,
                       const ParticleRenderContext *context);
extern void func_15E290(ParticleLink *link);

extern void func_087530(unsigned int *record, unsigned int first, unsigned int second,
                        int third, int fourth, int fifth, unsigned int sixth);
extern int func_087708(const void *key_data);
extern int func_106E98(unsigned int value);

void func_15E168(void)
{
    unsigned int first_record[4], second_record[4];
    unsigned int first_id, second_id;
    SoundBlock *sound;

    first_id = (D_001BDDEC & 0xF800FFFFu) | ((unsigned int)D_0024E240[4] << 16);
    second_id = (D_001BDDF0 & 0xF800FFFFu) | ((unsigned int)D_0024E240[1] << 16);
    D_001BDDEC = first_id;
    D_001BDDF0 = second_id;

    func_087530(first_record, first_id, (unsigned int)func_15E5C8,
                0x48, 0, -1, (unsigned int)func_15E290);
    func_087530(second_record, D_001BDDF0, (unsigned int)func_15E5C8,
                0x48, 0, -1, (unsigned int)func_15E290);
    D_002E5348 = func_087708(first_record);
    D_002E534C = func_087708(second_record);
    sound = (SoundBlock *)func_106E98(0x6F4AE907u);
    D_001BDDF4.value = sound;
    if (sound != 0) {
        sound->distance_18 = 12.0f;
        D_001BDDF4.value->distance_1C = 50.0f;
    }
}
