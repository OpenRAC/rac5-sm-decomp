#include "texture_transform_layout.h" /* sha256: 5773b973a2546e002f941eafb875150e2663724cbf40a94566691920bb1275d3 */

extern u_long128 tex_state;
extern unsigned char tex_offset_dirty;
extern void SYSTEM_UpdateMatricies__Fv(void);

#define TEXTURE_TRANSFORM_STATE tex_state
#define TEXTURE_TRANSFORM_DIRTY tex_offset_dirty
#define UPDATE_DISPLAY_MATRICES SYSTEM_UpdateMatricies__Fv

void FlushTexTransform__Q34scee3Psp2Guv(void)
{
    #include "texture_transform_body.h" /* sha256: c956134225f29aed82c19907e8e3fabc9658b34e6561ae4cbc25c32284b9bcff */
}
