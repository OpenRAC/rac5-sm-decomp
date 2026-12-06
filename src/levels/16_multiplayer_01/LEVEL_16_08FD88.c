#include "texture_transform_layout.h" /* sha256: 5773b973a2546e002f941eafb875150e2663724cbf40a94566691920bb1275d3 */

extern u_long128 D_001A46E0;
extern unsigned char D_001A46F0;
extern void func_090E90(void);

#define TEXTURE_TRANSFORM_STATE D_001A46E0
#define TEXTURE_TRANSFORM_DIRTY D_001A46F0
#define UPDATE_DISPLAY_MATRICES func_090E90

void func_08FD88(void)
{
    #include "texture_transform_body.h" /* sha256: c956134225f29aed82c19907e8e3fabc9658b34e6561ae4cbc25c32284b9bcff */
}
