/* Tracks whether the screen or through mode matrix is loaded. */
s32 g_CurLoadedScreenMatrix[1] = {0}; /* D_01EF56B4 */

/* Graphics setup offsets this format index before passing it to display setup. */
s32 g_videoFormat[1] = {
#include "data_inc/D_01EF571C.inc"
};

/* Microcode activation sends this tag for selected textured programs. */
GifPacket scissor_giftag_textured[1] = {
#include "data_inc/D_01EF5730.inc"
};

/* The microcode index selects the program address to upload. */
MicrocodeEntry MICROCODE_TABLE[23] = {
#include "data_inc/D_01EF5750.inc"
};

/* The matrix slot selects the upload address. */
s32 MatrixAddresses[14] = {
#include "data_inc/D_01EF57C8.inc"
};

/* Depth writes use the selected target address. */
RenderTargetPointer g_pCurrentRenderTarget[1] = {
#include "data_inc/D_01EF6A14.inc"
};
