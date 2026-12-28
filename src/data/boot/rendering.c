/* Accumulated fade level used to compute overlay opacity. */
s32 g_FadeLevel[1] = {0}; /* D_01EDDAD4 */

/* Amount added to the fade level each frame. */
u32 g_FadeInRate[1] = {
#include "data_inc/D_01EDDAD8.inc"
};

/* Used when printing centered scaled text. */
u32 mcpfont_color[1] = {
#include "data_inc/D_01EDE324.inc"
};

/* Delays exhaust emission while the countdown is positive. */
s32 m_bDrawParticlesCountdown[1] = {
#include "data_inc/D_01EF038C.inc"
};

/* The particle update reads the leading motion vector set by transitions. */
StreckMotion gcspar_streck_drag[1] = {
#include "data_inc/D_01EF0D48.inc"
};

/* Each set bit selects a view for particle drawing. */
u32 g_draw_applyView[1] = {
#include "data_inc/D_01EF0D7C.inc"
};

/* Drawing runs only when this flag is set. */
u8 g_bDoDraw[1] = {
#include "data_inc/D_01EF0D80.inc"
};

/* Enables drawing of flat layers. */
u8 g_DRAW_Do2D[1] = {
#include "data_inc/D_01EF0D81.inc"
};

/* The leading flag enables drawing of spatial layers. */
u8 g_DRAW_Do3D[10] = {
#include "data_inc/D_01EF0D82.inc"
};

/* Particle initialization sets this flag after the first call. */
u8 g_TexturesLoaded[1] = {0}; /* D_01EF0D9C */

u8 D_01EF0D9D[19] = {0}; /* D_01EF0D9D */

/* The loader takes this byte count for the grey texture. */
u32 GreyTexture_Size[1] = {
#include "data_inc/D_01EF0DB0.inc"
};

u32 D_01EF0DB4[3] = {0}; /* D_01EF0DB4 */

/* The loader takes the address of this block as grey texture input. */
u8 GreyTexture_Data[12] = {
#include "data_inc/D_01EF0DC0.inc"
};

u32 D_01EF0DCC[150] = {
#include "data_inc/D_01EF0DCC.inc"
};

/* The texture loader returns this handle on fallback. */
u32 g_TEXMGR_DefaultTexture[1] = {0}; /* D_01EF1024 */

/* Initialization stores the handle of the grey texture. */
u32 g_TEXMGR_GreyTexture[1] = {0}; /* D_01EF1028 */

/* Texture selection uses this video memory base for image data. */
u32 g_TextureMemory[1] = {0}; /* D_01EF102C */

/* Texture selection uses this video memory base for palette data. */
u32 g_PaletteMemory[1] = {0}; /* D_01EF1030 */

/* Static mesh drawing sets this flag during texture selection. */
u8 g_bDoubleTextures[1] = {0}; /* D_01EF1034 */

u8 D_01EF1035[3] = {0}; /* D_01EF1035 */

/* The loader advances this index when adding a texture. */
s32 g_TEXMGR_NextTexture[1] = {0}; /* D_01EF1038 */

/* Texture selection compares the requested handle with the leading cached handle. */
u32 g_TEXMGR_LastTex[2] = {
#include "data_inc/D_01EF103C.inc"
};

/* The loader takes this byte count for the vignette texture. */
u32 VignetteTexture_Size[1] = {
#include "data_inc/D_01EF1044.inc"
};

/* The vignette pass loads this texture on demand and selects it. */
u32 g_VignetteHandle[1] = {
#include "data_inc/D_01EF1048.inc"
};

/* Enables the color multiplication pass. */
u8 g_RENDEREFFECT_COLORMUL_Enable[1] = {0}; /* D_01EF104C */

u8 D_01EF104D[3] = {0}; /* D_01EF104D */

/* The color pass uses this packed tint. */
u32 g_RENDEREFFECT_COLORMUL_Color[1] = {
#include "data_inc/D_01EF1050.inc"
};

/* A nonzero intensity selects the vignette pass. */
u8 g_RENDEREFFECT_VIGNETTE_Intensity[1] = {0}; /* D_01EF1054 */

/* A nonzero intensity selects the bloom pass. */
u8 g_RENDEREFFECT_BLOOM_Intensity[1] = {
#include "data_inc/D_01EF1055.inc"
};

/* Passed to the bloom pass with the intensity. */
u8 g_RENDEREFFECT_BLOOM_bFullScreen[1] = {0}; /* D_01EF1056 */

/* Controls whether the player shadow is rendered. */
u8 g_bRenderPlayerShadow[1] = {
#include "data_inc/D_01EF1057.inc"
};

/* Grid points inside this radius receive no edge fade. */
f32 g_RENDEREFFECT_SWIRLY_InnerRadius[1] = {
#include "data_inc/D_01EF105C.inc"
};

/* Scales the distance beyond the inner radius to give edge opacity. */
f32 g_RENDEREFFECT_SWIRLY_InvFalloff[1] = {
#include "data_inc/D_01EF1060.inc"
};

/* Scales the horizontal displacement from the sine table. */
f32 swirly_x_amplitude[1] = {
#include "data_inc/D_01EF1068.inc"
};

/* Scales the vertical displacement from the sine table. */
f32 swirly_y_amplitude[1] = {
#include "data_inc/D_01EF106C.inc"
};

/* Scales the phase of the horizontal wave indexed by column. */
f32 swirly_x_column_phase_rate[1] = {
#include "data_inc/D_01EF1070.inc"
};

/* Advances the horizontal wave phase per column. */
f32 swirly_x_column_step[1] = {
#include "data_inc/D_01EF1074.inc"
};

/* Scales the phase of the horizontal wave indexed by row. */
f32 swirly_x_row_phase_rate[1] = {
#include "data_inc/D_01EF1078.inc"
};

/* Advances the horizontal wave phase per row. */
f32 swirly_x_row_step[1] = {
#include "data_inc/D_01EF107C.inc"
};

/* Scales the phase of the vertical wave indexed by row. */
f32 swirly_y_row_phase_rate[1] = {
#include "data_inc/D_01EF1080.inc"
};

/* Advances the vertical wave phase per row. */
f32 swirly_y_row_step[1] = {
#include "data_inc/D_01EF1084.inc"
};

/* Scales the phase of the vertical wave indexed by column. */
f32 swirly_y_column_phase_rate[1] = {
#include "data_inc/D_01EF1088.inc"
};

/* Advances the vertical wave phase per column. */
f32 swirly_y_column_step[1] = {
#include "data_inc/D_01EF108C.inc"
};

/* Scales grid distance before conversion to a clamped byte. */
f32 swirly_distance_scale[1] = {
#include "data_inc/D_01EF1090.inc"
};

/* Prevents rebuilding the sine and distance tables. */
u8 swirly_tables_ready[1] = {0}; /* D_01EF1094 */

u8 D_01EF1095[3] = {0}; /* D_01EF1095 */

/* The leading float scales both distances in the fog calculation. */
FloatSettingBlock fog_distance_scale[1] = {
#include "data_inc/D_01EF1098.inc"
};

/* Bloom passes this packed color to the blur step. */
u32 bloomColorVal[1] = {
#include "data_inc/D_01EF10A4.inc"
};

/* The final textured rectangle uses this composite color. */
u32 bloomCompositeColor[1] = {
#include "data_inc/D_01EF10A8.inc"
};

/* Upsampling shifts both texture coordinates by this amount. */
f32 halfOffset[1] = {
#include "data_inc/D_01EF10AC.inc"
};

/* Downsampling shifts both texture coordinates by this amount. */
f32 halfOffset2[1] = {0}; /* D_01EF10B0 */

u32 D_01EF10B4[1] = {0}; /* D_01EF10B4 */

/* Gates the entire bloom pass. */
u8 g_bDoBloom[1] = {
#include "data_inc/D_01EF10B8.inc"
};

u8 D_01EF10B9[3] = {0}; /* D_01EF10B9 */

/* Bloom supplies this alpha when combining smaller targets. */
u32 g_UpscaleAlpha[1] = {
#include "data_inc/D_01EF10BC.inc"
};

/* Shifts destination columns horizontally during upsampling. */
u16 upsampleXOff[1] = {0}; /* D_01EF10C0 */

u16 D_01EF10C2[3] = {0}; /* D_01EF10C2 */

/* Offsets texture coordinates for blur tiles. */
f32 blurHalfOffset[1] = {
#include "data_inc/D_01EF10C8.inc"
};

/* Selects the bloom display branch. */
u8 g_bShowBloom[1] = {
#include "data_inc/D_01EF10CC.inc"
};

/* The leading flag controls texture flushing during bloom. */
u8 g_bBloomDoTexFlush[7] = {
#include "data_inc/D_01EF10CD.inc"
};

/* The high dynamic range pass fills a rectangle with this color. */
u32 g_HDR_SubColor[1] = {
#include "data_inc/D_01EF10D4.inc"
};

/* The high dynamic range pass uses this color for blur. */
u32 g_HDR_AccumColor[1] = {
#include "data_inc/D_01EF10D8.inc"
};

/* The high dynamic range pass supplies this alpha for upsampling. */
u32 g_HDR_UpscaleAlpha[1] = {
#include "data_inc/D_01EF10DC.inc"
};

/* The leading flag selects the buffer display branch. */
u8 g_HDR_showbuf[8] = {
#include "data_inc/D_01EF10E0.inc"
};

/* The edge blur pass checks this switch before the active flag. */
u8 swirly_enabled[1] = {
#include "data_inc/D_01EF10E8.inc"
};

u8 D_01EF10E9[3] = {0}; /* D_01EF10E9 */

/* Horizontal grid displacement carried into the next column calculation. */
f32 swirly_x_offset[1] = {
#include "data_inc/D_01EF10EC.inc"
};

/* Vertical grid displacement carried into the next row phase calculation. */
f32 swirly_y_offset[1] = {
#include "data_inc/D_01EF10F0.inc"
};

/* The vignette pass supplies this image and its size to the texture loader. */
u8 VignetteTexture_Data[17744] = {
#include "data_inc/D_01EF1100.inc"
};

/* Texture scale and offset setters update separate coordinate pairs. */
GuTextureTransform gu_texture_transform[1] = {
#include "data_inc/D_01EF5650.inc"
};

/* Set when either texture scale or offset changes. */
u8 gu_texture_transform_dirty[1] = {
#include "data_inc/D_01EF5660.inc"
};

u8 D_01EF5661[7] = {0}; /* D_01EF5661 */

/* The graphics color setter stores its packed argument here. */
u32 boot_gu_current_color[1] = {0}; /* D_01EF5668 */

u32 D_01EF566C[1] = {0}; /* D_01EF566C */

/* Stack setup copies the leading matrix to the last stack. */
GuScreenMatrix gu_screen_matrix[1] = {
#include "data_inc/D_01EF5670.inc"
};

/* Tracks whether the screen or through mode matrix is loaded. */
s32 g_CurLoadedScreenMatrix[1] = {0}; /* D_01EF56B4 */

u32 D_01EF56B8[2] = {0}; /* D_01EF56B8 */

/* Frame completion loads this projection matrix. */
Matrix system_projection[1] = {
#include "data_inc/D_01EF56C0.inc"
};

u8 D_01EF5700[1] = {0}; /* D_01EF5700 */

/* Flat shaded rectangles use this flag when building their drawing tag. */
u8 g_SYSTEM_BlendEnabled[1] = {
#include "data_inc/D_01EF5701.inc"
};

u16 D_01EF5702[5] = {0}; /* D_01EF5702 */

/* Frame completion fills screen strips with this color. */
u32 g_ENG_ClearColor[1] = {0}; /* D_01EF570C */

/* Horizontal field of view depends on this aspect selection. */
s32 g_AspectRatioID[1] = {0}; /* D_01EF5718 */

/* Microcode activation sends this tag for selected textured programs. */
u32 scissor_giftag_textured[4] = {
#include "data_inc/D_01EF5730.inc"
};

/* The draw loop sends this tag for unfogged textured drawing. */
u32 scissor_giftag_textured_unfogged[4] = {
#include "data_inc/D_01EF5740.inc"
};

/* The microcode index selects the program address to upload. */
DataAddress MICROCODE_TABLE[23] = {
#include "data_inc/D_01EF5750.inc"
};

/* A pending buffer request records its allocation size here. */
u32 G_buffer_cache_size[1] = {0}; /* D_01EF57AC */

/* Cache updates install or clear the allocated buffer pointer. */
DataAddress G_buffer_cache_ptr[1] = {0}; /* D_01EF57B0 */

/* The matrix slot selects the upload address. */
s32 MatrixAddresses[14] = {
#include "data_inc/D_01EF57C8.inc"
};

/* The quad builder copies the leading tag before writing texture coordinates. */
QuadTagData textured_quad_tag[1] = {
#include "data_inc/D_01EF5800.inc"
};

/* The leading flag selects the fast static mesh path. */
u8 g_bTryFastStaticMesh[8] = {
#include "data_inc/D_01EF5834.inc"
};

/* Each queued batch advances the count used by the sort loops. */
u32 g_ALPHASORT_nBatchesToRender[1] = {0}; /* D_01EF583C */

/* Allows nearby lights to share a group based on direction. */
u8 light_grouping_enabled[1] = {0}; /* D_01EF5850 */

u8 D_01EF5851[19] = {0}; /* D_01EF5851 */

/* The lighting pass extracts packed channels from the leading color. */
u32 g_LIGHT_Ambient[2] = {
#include "data_inc/D_01EF5864.inc"
};

/* Lighting initialization stores the loaded shadow texture handle. */
s32 G_ShadowBlobHandle[1] = {
#include "data_inc/D_01EF586C.inc"
};

/* Reset clears the spot light count. */
s32 G_nDynamicSpotLights[1] = {0}; /* D_01EF5878 */

/* The leading pointer optionally transforms grouped light directions. */
LightTransformData g_pLightTransform[1] = {
#include "data_inc/D_01EF587C.inc"
};

/* Frame start records the display list counter as the light packet base. */
s32 g_LIGHTPacketBuffer[1] = {0}; /* D_01EF58AC */

/* Frame start initializes the write position from the display list counter. */
s32 g_LIGHTPacketPtr[1] = {0}; /* D_01EF58B0 */

/* Frame start records the available space for lighting packets. */
s32 g_LIGHTPacketBufferSpaceLeft[1] = {0}; /* D_01EF58B4 */

u32 D_01EF58B8[1] = {0}; /* D_01EF58B8 */

/* Static mesh rendering copies the first world matrix component here. */
f32 g_LIGHT_MeshScaleValue[1] = {
#include "data_inc/D_01EF58BC.inc"
};

/* The leading threshold must be exceeded to combine light directions. */
f32 light_group_dot_threshold[2] = {
#include "data_inc/D_01EF58C0.inc"
};

/* The joint index selects a world matrix from this array. */
BoneMatrixPointer boneWorldMatrix[1] = {
#include "data_inc/D_01EF58E4.inc"
};

/* Buffer swaps retain the largest allocation total. */
u32 g_JointBufferSpaceUsedMax[1] = {0}; /* D_01EF58EC */

/* Joint matrix allocation advances this byte offset with alignment. */
u32 g_JointBufferSpaceUsed[1] = {0}; /* D_01EF58F0 */

/* Swapping toggles the index used for joint matrix allocation. */
s32 g_JointMatrixActiveBuffer[1] = {0}; /* D_01EF58F4 */

/* Allocation checks the requested space against this buffer size. */
u32 g_JointMatrixBufferSize[1] = {
#include "data_inc/D_01EF58F8.inc"
};

/* Material activation unpacks these channels as color offsets. */
u32 g_CurrentDynamicColor[1] = {
#include "data_inc/D_01EF5910.inc"
};

/* Material activation normalizes these channels as color scales. */
u32 g_CurrentAmbientColor[1] = {
#include "data_inc/D_01EF5914.inc"
};

/* Material activation sets this flag and the bloom pass tests it. */
u8 g_MaterialHasBloomedThisFrame[1] = {0}; /* D_01EF5918 */

u8 D_01EF5919[1] = {0}; /* D_01EF5919 */

/* The leading flag controls material bloom handling. */
u8 g_MATERIAL_bIgnoreMatBloom[22] = {
#include "data_inc/D_01EF591A.inc"
};

/* The line renderer tests this flag for fully opaque colors. */
u8 g_bTryAntialias[1] = {
#include "data_inc/D_01EF5CA0.inc"
};

/* Graphics timing subtracts this frame start time from the system clock. */
SystemTimeWords g_GPUTimeStart[1] = {0}; /* D_01EF5CB0 */

/* Circular index into the frame timing arrays. */
u32 STAT_nFrames[1] = {0}; /* D_01EF5CB8 */

/* Frame completion saves the index before advancing it. */
s32 STAT_nLastFrame[1] = {0}; /* D_01EF5CBC */

/* Graphics completion stores the latest display list usage. */
u32 STAT_LastDListUsage[1] = {0}; /* D_01EF5CC0 */

/* Graphics completion retains the largest display list usage seen. */
u32 STAT_MaxDListUsage[1] = {0}; /* D_01EF5CC4 */

/* Sound initialization reads the archive index into this buffer. */
DataAddress g_VagWadBuffer[1] = {0}; /* D_01EF6994 */

/* Transition loading passes this allocated buffer to the archive splitter. */
DataAddress g_IOP_Buffer[1] = {0}; /* D_01EF69B8 */

/* The swap routine uses the front dimensions for screen placement. */
BootRenderTarget gRT_FrontBuffer[1] = {
#include "data_inc/D_01EF69E0.inc"
};

u32 D_01EF69EC[3] = {0}; /* D_01EF69EC */

/* Frame effects sample the leading render target and temporarily change its height. */
BackBufferData gRT_BackBuffer[1] = {
#include "data_inc/D_01EF69F8.inc"
};

/* Depth writes use the selected target address. */
RenderTargetPointer g_pCurrentRenderTarget[1] = {
#include "data_inc/D_01EF6A14.inc"
};

/* Each successful video memory allocation advances this count. */
s32 vram_allocation_count[1] = {0}; /* D_01EF6A18 */

/* Allocation returns this offset then advances it by the reserved space. */
u32 vram_next_offset[1] = {0}; /* D_01EF6A1C */

/* Enables vertical blank waits during buffer swaps. */
u8 vram_wait_vblank[1] = {
#include "data_inc/D_01EF6A20.inc"
};

u8 D_01EF6A21[3] = {0}; /* D_01EF6A21 */

/* The leading count determines whether the swap waits another vertical blank. */
s32 vram_last_vcount[7] = {
#include "data_inc/D_01EF6A24.inc"
};

/* Both display lists share this allocation at successive offsets. */
DataAddress g_dlibBuffer[1] = {0}; /* D_01EF6A40 */

u32 D_01EF6A44[3] = {0}; /* D_01EF6A44 */

/* Direct display list setup passes the leading register tag. */
RegisterTagData registerGifTag[1] = {
#include "data_inc/D_01EF6A50.inc"
};

/* Selects the sound command buffer being filled. */
s32 gCommandFillBuffer[1] = {0}; /* D_01EF6AB8 */

/* The graphics parameter getter returns the address of this storage. */
s32 gs_parameters[8] = {
#include "data_inc/D_01EFAEE0.inc"
};

/* Installed by the controller callback setter and read on transfer. */
u32 pad_dma_callback[1] = {0}; /* D_01EFAF40 */

/* Number of bytes waiting for formatted output. */
s32 vfprintf_buffer_used[1] = {0}; /* D_01EFEAC0 */

/* Number of bytes waiting for integer formatted output. */
s32 vfiprintf_buffer_used[1] = {0}; /* D_01EFEAC8 */

/* Index of the next character in the debug output buffer. */
s32 kernel_debug_buffer_index[1] = {0}; /* D_01EFEF4C */

/* Selects the extra interrupt packet on transfers after command initialization. */
s32 sif_dma_suspend_flag[1] = {0}; /* D_01EFEF50 */

u32 simple_vu_code_microcode[68] = {
#include "data_inc/D_01F00710.inc"
};

u32 microcode_program_8[436] = {
#include "data_inc/D_01F00820.inc"
};

u32 microcode_program_9[348] = {
#include "data_inc/D_01F00EF0.inc"
};

u32 microcode_program_10[472] = {
#include "data_inc/D_01F01460.inc"
};

u32 microcode_program_1[180] = {
#include "data_inc/D_01F01BC0.inc"
};

u32 microcode_program_2[288] = {
#include "data_inc/D_01F01E90.inc"
};

u32 microcode_program_3[788] = {
#include "data_inc/D_01F02310.inc"
};

u32 microcode_program_4[344] = {
#include "data_inc/D_01F02F60.inc"
};

u32 microcode_program_5[880] = {
#include "data_inc/D_01F034C0.inc"
};

u32 microcode_program_6[828] = {
#include "data_inc/D_01F04280.inc"
};

u32 microcode_program_0[100] = {
#include "data_inc/D_01F04F70.inc"
};

u32 microcode_program_11[72] = {
#include "data_inc/D_01F05100.inc"
};

u32 microcode_program_12[788] = {
#include "data_inc/D_01F05220.inc"
};

u32 microcode_program_13[232] = {
#include "data_inc/D_01F05E70.inc"
};

u32 microcode_program_14[340] = {
#include "data_inc/D_01F06210.inc"
};

u32 microcode_program_15[340] = {
#include "data_inc/D_01F06760.inc"
};

u32 microcode_program_16[284] = {
#include "data_inc/D_01F06CB0.inc"
};

u32 microcode_program_17[376] = {
#include "data_inc/D_01F07120.inc"
};

u32 microcode_program_18[308] = {
#include "data_inc/D_01F07700.inc"
};

u32 microcode_program_19[332] = {
#include "data_inc/D_01F07BD0.inc"
};

u32 microcode_program_20[948] = {
#include "data_inc/D_01F08100.inc"
};

u32 microcode_program_21[988] = {
#include "data_inc/D_01F08FD0.inc"
};

u32 microcode_program_22[868] = {
#include "data_inc/D_01F09F40.inc"
};

/* Starts with the identity matrix used when resetting the camera. */
MatrixBlock g_identityMatrix[1] = {
#include "data_inc/D_01F1E660.inc"
};

/* Starts with the material used to build draw packets. */
MaterialBlock material_packet_defaults[1] = {
#include "data_inc/D_01F1E890.inc"
};

/* Starts with texture signatures copied into the particle lookup by slot. */
ParticleSignatureBlock particle_texture_signatures[1] = {
#include "data_inc/D_01F1EA00.inc"
};

/* Source name for texture upload allocations. */
char texture_upload_source[34] = {
#include "data_inc/D_01F1EDB8.inc"
};

/* Starts with the tint used for static mesh rendering. */
MeshTintBlock mesh_default_tint[1] = {
#include "data_inc/D_01F1F128.inc"
};

/* Source name used when allocating the display list database. */
char display_list_allocation_source[29] = {
#include "data_inc/D_01F20100.inc"
};

/* Printed when waiting to submit the drawing environment times out. */
char gs_draw_timeout_message[47] = {
#include "data_inc/D_01F20C80.inc"
};

/* File read to compare the ROM date during display setup. */
char gs_rom_version_path[12] = {
#include "data_inc/D_01F20CB0.inc"
};

/* Printed for an unrecognized display mode. */
char gs_unknown_mode_message[52] = {
#include "data_inc/D_01F20CC0.inc"
};

/* Printed before pausing a channel on timeout. */
char dma_timeout_message[22] = {
#include "data_inc/D_01F20CF8.inc"
};

/* Channel flags read in reverse order during reset. */
s32 dma_channels_used[10] = {
#include "data_inc/D_01F20D10.inc"
};

/* Encoded source field indexed by the stall source setting. */
u8 dma_sts_bits[16] = {
#include "data_inc/D_01F20D38.inc"
};

/* Encoded destination field indexed by the stall destination setting. */
u8 dma_std_bits[16] = {
#include "data_inc/D_01F20D48.inc"
};

/* Encoded drain field indexed by the memory FIFO setting. */
u8 dma_mfd_bits[24] = {
#include "data_inc/D_01F20D58.inc"
};
