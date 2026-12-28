/* Spring stiffness damping and limit steer the forward axis toward the target. */
HeadingSpringSettings hypodermic_turn_settings[1] = {
#include "data_inc/D_L05_001F6A60.inc"
};

/* Lookup caches the sound used by the flying hypodermic. */
ResolvedSoundSlot hypodermic_sound[1] = {0}; /* D_L05_001F6AA4 */

/* Particle density scales with bone length and size spin and lifetime vary within bounds. */
BoneTrailSettings hypodermic_bone_trail[1] = {
#include "data_inc/D_L05_0020F298.inc"
};
