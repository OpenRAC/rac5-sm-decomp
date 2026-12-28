/* Selects the row used for preview scale. */
u8 sound_test_variant[1] = {0}; /* D_L01_001F455D */

/* The preview advances the leading angle before building a rotation. */
SoundPreviewSettings sound_test_angle[1] = {
#include "data_inc/D_L01_001F4568.inc"
};

/* Sound selection and variant choose the preview transform. */
SoundPreviewSet sound_preview_sets[14] = {
#include "data_inc/D_L01_0020D350.inc"
};
