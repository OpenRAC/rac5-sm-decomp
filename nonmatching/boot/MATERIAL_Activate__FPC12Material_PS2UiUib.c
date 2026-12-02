/* USA boot, measured December 2026 with gnu-ee-trial-divpad and ps2eeas.
 * Linked text is 1472 of 1472 bytes. 278 words differ, first byte +0x30.
 * The compiled symbol spans 1468 bytes. Retry the unsigned frame clamp and
 * compare the display-list packet order and division padding.
 */

typedef unsigned int QW __attribute__((mode(TI)));

typedef union {
    struct {
        float red, green, blue, alpha;
    } rgba;
    QW packet;
} MaterialColor;

typedef struct {
    unsigned short texture_descriptor[18];
    float offset_u;
    float offset_v;
    float scroll_u;
    float scroll_v;
    unsigned char blend_mode;
    unsigned char alpha_mode;
    unsigned char unknown_36[6];
} MaterialLayer;

typedef struct {
    unsigned char unknown_00[0x68];
    unsigned int flags;
    unsigned int layer_count;
    MaterialLayer layer[2];
} Material_PS2;

typedef struct {
    unsigned int words[4];
} DLIB_GIFTAG;

typedef struct {
    unsigned int unknown_00;
    unsigned int *cur;
    unsigned int *begin;
} DLIB_DISPLIST;

extern DLIB_DISPLIST *g_displist;
extern DLIB_GIFTAG g_cntTag;
extern unsigned int D_01EF5910;
extern unsigned int D_01EF5914;
extern unsigned char D_01EF5918;
extern unsigned char D_01EF591A;

extern void TexOffset__Q34scee3Psp2Guff(float u, float v);
extern void FlushTexTransform__Q34scee3Psp2Guv(void);
extern void SYSTEM_SetBloomWrite__Fb(int enable);
extern void SYSTEM_SetAlphaTestMode__FbUcUi(int enable, int method,
                                           unsigned int reference);
extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(void *list,
                                                               unsigned long mode);
extern void SYSTEM_UpdateMatricies__Fv(void);
extern void TEXMGR_SetCurrent__FUi(unsigned int texture);
extern void *boot_memset(void *dst, int byte, unsigned int size) __asm__("memset");

static __inline__ void append_color_packet(DLIB_DISPLIST *list,
                                          const MaterialColor *color,
                                          unsigned int unpack_command)
{
    *(QW *)list->cur = 0;
    list->cur[3] = unpack_command;
    ((QW *)list->cur)[1] = color->packet;
    *(unsigned short *)list->begin = 2;
    list->cur += 12;
    list->begin = list->cur - 4;
}

int MATERIAL_Activate__FPC12Material_PS2UiUib(const Material_PS2 *material,
                                               unsigned int layer_index,
                                               unsigned int frame,
                                               int update_colors)
{
    DLIB_DISPLIST *list;
    const MaterialLayer *layer;
    unsigned int texture_count;

    if (layer_index < material->layer_count) {
        list = g_displist;
        layer = &material->layer[layer_index];
        texture_count = layer->texture_descriptor[0];
        if (frame >= texture_count)
            frame = texture_count - 1;

        if (material->flags & 4)
            D_01EF5918 = 1;
        if (!(material->flags & 0x40)) {
            TexOffset__Q34scee3Psp2Guff(layer->offset_u, layer->offset_v);
            FlushTexTransform__Q34scee3Psp2Guv();
        }
        if (!D_01EF591A) {
            if (material->flags & 4)
                SYSTEM_SetBloomWrite__Fb(1);
            else
                SYSTEM_SetBloomWrite__Fb(0);
        }

        switch (layer->alpha_mode) {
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
        switch (layer->blend_mode) {
        case 0:
            dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x44);
            break;
        case 1:
            dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x48);
            break;
        case 2:
            dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x42);
            break;
        default:
            dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x44);
            break;
        }

        if (update_colors) {
            MaterialColor unscaled, normalized;

            boot_memset(&unscaled, 0, sizeof unscaled);
            unscaled.rgba.alpha = 1.0f;
            boot_memset(&normalized, 0, sizeof normalized);
            normalized.rgba.alpha = 1.0f;
            if (material->flags & 0x20) {
                unscaled.rgba.red = (float)(D_01EF5910 & 255U);
                unscaled.rgba.green = (float)((D_01EF5910 >> 8) & 255U);
                unscaled.rgba.blue = (float)((D_01EF5910 >> 16) & 255U);
                unscaled.rgba.alpha = (float)((D_01EF5910 >> 24) & 255U);
                if (material->flags & 4)
                    unscaled.rgba.alpha = 253.0f;
            } else {
                if (material->flags & 8) {
                    normalized.rgba.alpha = 1.0f;
                    normalized.rgba.red = 1.0f;
                    normalized.rgba.green = 1.0f;
                    normalized.rgba.blue = 1.0f;
                } else {
                    normalized.rgba.red = (float)(D_01EF5914 & 255U) / 255.0f;
                    normalized.rgba.green = (float)((D_01EF5914 >> 8) & 255U) / 255.0f;
                    normalized.rgba.blue = (float)((D_01EF5914 >> 16) & 255U) / 255.0f;
                    normalized.rgba.alpha = (float)((D_01EF5914 >> 24) & 255U) / 255.0f;
                }
                if (material->flags & 4)
                    normalized.rgba.alpha = 0.99f;
            }
            *(DLIB_GIFTAG *)list->begin = g_cntTag;
            append_color_packet(list, &unscaled, 0x6C01001C);
            *(DLIB_GIFTAG *)list->begin = g_cntTag;
            append_color_packet(list, &normalized, 0x6C01001D);
            SYSTEM_UpdateMatricies__Fv();
        }

        TEXMGR_SetCurrent__FUi(layer->texture_descriptor[10 + frame]);
        return 1;
    }
    return 0;
}
