/* Position copied before emitting the first sprite. */
Vec3 first_sprite_position[1] = {0}; /* D_L01_00207F80 */

/* Texture setup and emission share this first sprite description. */
SpriteEmissionSettings first_sprite_effect[1] = {
#include "data_inc/D_L01_00207F90.inc"
};

/* Position copied before emitting the second sprite. */
Vec3 second_sprite_position[1] = {0}; /* D_L01_00207FE0 */

/* Texture setup and emission share this second sprite description. */
SpriteEmissionSettings second_sprite_effect[1] = {
#include "data_inc/D_L01_00207FF0.inc"
};

/* Position copied before cloud emission. */
Vec3 secondary_cloud_position[1] = {0}; /* D_L01_00208040 */

/* Effect passed with the cloud position. */
CloudEmissionSettings secondary_cloud_effect[1] = {
#include "data_inc/D_L01_00208050.inc"
};

/* Color settings passed to spark emission. */
SparkColorEnvelope secondary_spark_effect[1] = {
#include "data_inc/D_L01_002080A8.inc"
};

/* Random seed saved as a float for secondary particles. */
f32 secondary_particle_seed[1] = {
#include "data_inc/D_L01_00208590.inc"
};

/* Next emission threshold includes a random delay. */
u32 secondary_particle_deadline[] = {
#include "data_inc/D_L01_00208594.inc"
};
