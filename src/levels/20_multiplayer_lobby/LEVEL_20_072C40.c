/* RAC5 role
 * Symbol: func_072C40
 * Name: ActivateMaterialSlot
 * Kind: descriptive
 * Subsystem: Renderer / Material
 * Confidence: high
 * Behavior: Activates one slot of a material and returns 1, or returns 0
 *   when the slot index is out of range. It limits the animation frame to the
 *   last texture of the slot, sets the texture offset, bloom write, alpha test
 *   and blend mode, and selects the texture. When asked for, it also appends
 *   the two color constants (offset and scale) of the draw to the current
 *   display list.
 * Evidence: func_07BEB0 and func_07B948 are the bodies named
 *   SYSTEM_SetBloomWrite and SYSTEM_SetAlphaTestMode, func_07B588 is
 *   SYSTEM_UpdateMatricies and func_07A538 is TexOffset.
 *   g_MaterialHasBloomedThisFrame is set for a material with flag 4. The boot
 *   module names a MATERIAL_Activate with a material, an index, a frame and a
 *   flag, which fits these parameters; who writes the colors D_00106AE0 and
 *   D_00106AE4 is not established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x072C40; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x072C40 */
typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { unsigned char b[16]; } Tag16;
typedef long long qword __attribute__((mode(TI)));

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
extern u32 D_00106AE0;
extern u32 D_00106AE4;
extern unsigned char D_00106AE9;

extern void func_07A538(float, float);
extern void func_07A480(void);
extern void func_07BEB0(int);
extern void func_07B948(int, int, int);
extern void func_07B588(void);
extern void func_07C878(int);
extern void dlib_displist_set_blend_state(DList *, unsigned long) __asm__("dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl");
extern void *memset(void *, int, int);

int func_072C40(Material *c, u32 idx, u32 frame, int uploadColor)
{
    DList *dl;
    Slot *e;
    float offset[4];
    float scale[4];

    if (idx < c->n) {
        dl = db_dlist.dl;
        e = &c->slots[idx];
        if (frame >= e->count)
            frame = e->count - 1;
        if (c->flags & 4)
            g_MaterialHasBloomedThisFrame = 1;
        if (!(c->flags & 0x40)) {
            func_07A538(e->offset_u, e->offset_v);
            func_07A480();
        }
        if (D_00106AE9 == 0) {
            if (c->flags & 4)
                func_07BEB0(1);
            else
                func_07BEB0(0);
        }
        switch (e->alpha_mode) {
        case 0:
            func_07B948(1, 0, 5);
            break;
        case 1:
            func_07B948(1, 0x40, 5);
            break;
        default:
            func_07B948(0, 0, 5);
            break;
        }
        switch (e->blend_mode) {
        case 0:
            dlib_displist_set_blend_state(dl, 0x44);
            break;
        case 1:
            dlib_displist_set_blend_state(dl, 0x48);
            break;
        case 2:
            dlib_displist_set_blend_state(dl, 0x42);
            break;
        default:
            dlib_displist_set_blend_state(dl, 0x44);
            break;
        }
        if (uploadColor) {
            memset(offset, 0, 16);
            offset[3] = 1.0f;
            memset(scale, 0, 16);
            scale[3] = 1.0f;
            if (c->flags & 0x20) {
                offset[0] = (float)(D_00106AE0 & 0xFF);
                offset[1] = (float)((D_00106AE0 >> 8) & 0xFF);
                offset[2] = (float)((D_00106AE0 >> 16) & 0xFF);
                offset[3] = (float)((D_00106AE0 >> 24) & 0xFF);
                if (c->flags & 4)
                    offset[3] = 253.0f;
            } else {
                if (c->flags & 8) {
                    scale[0] = 1.0f;
                    scale[1] = 1.0f;
                    scale[2] = 1.0f;
                    scale[3] = 1.0f;
                } else {
                    scale[0] = (float)(D_00106AE4 & 0xFF) / 255.0f;
                    scale[1] = (float)((D_00106AE4 >> 8) & 0xFF) / 255.0f;
                    scale[2] = (float)((D_00106AE4 >> 16) & 0xFF) / 255.0f;
                    scale[3] = (float)((D_00106AE4 >> 24) & 0xFF) / 255.0f;
                }
                if (c->flags & 4)
                    scale[3] = 0.99f;
            }
            *(Tag16 *)dl->hdr = g_cntTag;
            *(qword *)dl->cur = 0;
            *(u32 *)(dl->cur + 0xC) = 0x6C01001C;
            *(qword *)(dl->cur + 0x10) = *(qword *)offset;
            *(u16 *)dl->hdr = 2;
            dl->hdr = dl->cur + 0x20;
            dl->cur += 0x30;
            *(Tag16 *)dl->hdr = g_cntTag;
            *(qword *)dl->cur = 0;
            *(u32 *)(dl->cur + 0xC) = 0x6C01001D;
            *(qword *)(dl->cur + 0x10) = *(qword *)scale;
            *(u16 *)dl->hdr = 2;
            dl->hdr = dl->cur + 0x20;
            dl->cur += 0x30;
            func_07B588();
        }
        func_07C878(e->textures[frame]);
        return 1;
    }
    return 0;
}
