/* RAC5 role
 * Symbol: MATERIAL_Activate__FPC12Material_PS2UiUib
 * Name: MATERIAL_Activate
 * Kind: recovered
 * Subsystem: Graphics / Meshes
 * Confidence: high
 * Behavior: Makes one layer of a material current and returns 1, or returns
 *   0 when the layer index is out of range. It limits the animation frame to
 *   the last texture of the layer, sets the texture offset, bloom write, alpha
 *   test and blend state, and selects the texture. When asked for, it also
 *   appends the two color constants (offset and scale) of the draw to the
 *   current display list and refreshes the matrices.
 * Evidence: The boot symbol table names this address and the callees
 *   SYSTEM_SetBloomWrite__Fb, SYSTEM_SetAlphaTestMode__FbUcUi,
 *   SYSTEM_UpdateMatricies__Fv and TEXMGR_SetCurrent__FUi.
 *   g_MaterialHasBloomedThisFrame is set for a material with flag 4. What the
 *   6 bytes after the alpha mode of a layer hold is not shown by this code.
 * Scope: SCUS_976.15, BOOT 0x01E8AAD8, one placement
 */

/* USA boot 0x01E8AAD8, 1472 bytes. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { unsigned char b[16]; } Tag16;
typedef long long qword __attribute__((mode(TI)));

typedef struct {
    float r;
    float g;
    float b;
    float a;
} Color;

typedef struct {
    unsigned char pad00[4];
    char *cur;
    char *hdr;
} DList;

typedef struct {
    unsigned char pad00[0x54];
    DList *dl;
} DbDList;

typedef struct {
    u16 count;
    unsigned char pad02[0x12];
    u16 textures[8];
    float offset_u;
    float offset_v;
    unsigned char pad2C[8];
    unsigned char blend_mode;
    unsigned char alpha_mode;
    unsigned char pad36[6];
} Slot;

typedef struct {
    unsigned char pad00[0x68];
    u32 flags;
    u32 n;
    Slot slots[1];
} Material;

extern DbDList db_dlist;
extern Tag16 g_cntTag;
extern unsigned char g_MaterialHasBloomedThisFrame;
extern u32 g_CurrentDynamicColor;
extern u32 g_CurrentAmbientColor;
extern unsigned char g_MATERIAL_bIgnoreMatBloom;

extern void TexOffset__Q34scee3Psp2Guff(float, float);
extern void FlushTexTransform__Q34scee3Psp2Guv(void);
extern void SYSTEM_SetBloomWrite__Fb(int);
extern void SYSTEM_SetAlphaTestMode__FbUcUi(int, int, unsigned int);
extern void SYSTEM_UpdateMatricies__Fv(void);
extern void TEXMGR_SetCurrent__FUi(unsigned int);
extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(void *, unsigned long);
extern void *memset(void *, int, unsigned int);

static inline void Clear(Color *color)
{
    memset(color, 0, sizeof(*color));
}

int MATERIAL_Activate__FPC12Material_PS2UiUib(const Material *c, u32 idx, u32 frame, int uploadColor)
{
    DList *dl;
    const Slot *e;
    Color offset;
    Color scale;

    if (idx < c->n) {
        dl = db_dlist.dl;
        e = &c->slots[idx];
        if (frame >= e->count)
            frame = e->count - 1;
        if (c->flags & 4)
            g_MaterialHasBloomedThisFrame = 1;
        if (!(c->flags & 0x40)) {
            TexOffset__Q34scee3Psp2Guff(e->offset_u, e->offset_v);
            FlushTexTransform__Q34scee3Psp2Guv();
        }
        if (g_MATERIAL_bIgnoreMatBloom == 0) {
            if (c->flags & 4)
                SYSTEM_SetBloomWrite__Fb(1);
            else
                SYSTEM_SetBloomWrite__Fb(0);
        }
        switch (e->alpha_mode) {
        case 0:
            SYSTEM_SetAlphaTestMode__FbUcUi(1, 0, 5);
            break;
        case 1:
            SYSTEM_SetAlphaTestMode__FbUcUi(1, 0x40, 5);
            break;
        default:
            SYSTEM_SetAlphaTestMode__FbUcUi(0, 0, 5);
            break;
        }
        switch (e->blend_mode) {
        case 0:
            dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(dl, 0x44);
            break;
        case 1:
            dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(dl, 0x48);
            break;
        case 2:
            dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(dl, 0x42);
            break;
        default:
            dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(dl, 0x44);
            break;
        }
        if (uploadColor) {
            Clear(&offset);
            offset.a = 1.0f;
            Clear(&scale);
            scale.a = 1.0f;
            if (c->flags & 0x20) {
                offset.r = (float)(g_CurrentDynamicColor & 0xFF);
                offset.g = (float)((g_CurrentDynamicColor >> 8) & 0xFF);
                offset.b = (float)((g_CurrentDynamicColor >> 16) & 0xFF);
                offset.a = (float)((g_CurrentDynamicColor >> 24) & 0xFF);
                if (c->flags & 4)
                    offset.a = 253.0f;
            } else {
                if (c->flags & 8) {
                    scale.r = 1.0f;
                    scale.g = 1.0f;
                    scale.b = 1.0f;
                    scale.a = 1.0f;
                } else {
                    scale.r = (float)(g_CurrentAmbientColor & 0xFF) / 255.0f;
                    scale.g = (float)((g_CurrentAmbientColor >> 8) & 0xFF) / 255.0f;
                    scale.b = (float)((g_CurrentAmbientColor >> 16) & 0xFF) / 255.0f;
                    scale.a = (float)((g_CurrentAmbientColor >> 24) & 0xFF) / 255.0f;
                }
                if (c->flags & 4)
                    scale.a = 0.99f;
            }
            *(Tag16 *)dl->hdr = g_cntTag;
            *(qword *)dl->cur = 0;
            *(u32 *)(dl->cur + 0xC) = 0x6C01001C;
            *(qword *)(dl->cur + 0x10) = *(qword *)&offset;
            *(u16 *)dl->hdr = 2;
            dl->hdr = dl->cur + 0x20;
            dl->cur += 0x30;
            *(Tag16 *)dl->hdr = g_cntTag;
            *(qword *)dl->cur = 0;
            *(u32 *)(dl->cur + 0xC) = 0x6C01001D;
            *(qword *)(dl->cur + 0x10) = *(qword *)&scale;
            *(u16 *)dl->hdr = 2;
            dl->hdr = dl->cur + 0x20;
            dl->cur += 0x30;
            SYSTEM_UpdateMatricies__Fv();
        }
        TEXMGR_SetCurrent__FUi(e->textures[frame]);
        return 1;
    }
    return 0;
}
