/* RAC5 role
 * Symbol: func_01E7BC08
 * Name: LoadParticleTextures
 * Kind: descriptive
 * Subsystem: Particles / Textures
 * Confidence: high
 * Behavior: Walks a list of texture assets, looks up the signature of each
 *   one in a sorted table of 203 pairs, and loads the texture when the
 *   signature is known. Stores the handle in the slot of that particle
 *   texture. Unknown signatures and failed loads change nothing.
 * Evidence: func_01E7BD00 calls it with the table that it sorts by
 *   signature. TEXMGR_LoadTexture__FP15WAD_FILE_HEADER gives the handle,
 *   WAD_NextAssetByType__FP15WAD_FILE_HEADER the next asset, and the handles
 *   go to g_ParticleTextureHandlesInternal.
 * Scope: SCUS_976.15, BOOT 0x01E7BC08, one placement
 */

/* USA boot 0x01E7BC08, 248 bytes. */
struct TextureLookup {
    unsigned int signature;
    int slot;
};

typedef struct WAD_FILE_HEADER {
    unsigned int signature;
} WAD_FILE_HEADER;

extern unsigned int g_ParticleTextureHandlesInternal[203];
extern unsigned int TEXMGR_LoadTexture__FP15WAD_FILE_HEADER(WAD_FILE_HEADER *asset);
extern WAD_FILE_HEADER *WAD_NextAssetByType__FP15WAD_FILE_HEADER(WAD_FILE_HEADER *asset);

static __inline__ int FindSlot(const struct TextureLookup *lookup, unsigned int signature)
{
    const struct TextureLookup *low = lookup;
    const struct TextureLookup *high = lookup + 203;

    while (low < high) {
        const struct TextureLookup *middle = low + (unsigned int)(high - low) / 2;

        if (signature < middle->signature)
            high = middle;
        else if (middle->signature < signature)
            low = middle + 1;
        else
            return middle->slot;
    }
    return -1;
}

void func_01E7BC08(WAD_FILE_HEADER *asset, const struct TextureLookup *lookup)
{
    while (asset) {
        int slot = FindSlot(lookup, asset->signature);

        if (slot != -1) {
            unsigned int handle = TEXMGR_LoadTexture__FP15WAD_FILE_HEADER(asset);

            if (handle != 0xFFFFFFFF)
                g_ParticleTextureHandlesInternal[slot] = handle;
        }
        asset = WAD_NextAssetByType__FP15WAD_FILE_HEADER(asset);
    }
}
