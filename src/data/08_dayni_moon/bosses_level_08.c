/* Movie handle passed with boss state callbacks for the third slot. */
s32 luna_movie_three[1] = {0}; /* D_L08_00251BD0 */

/* Movie handle passed with boss state callbacks for the fourth slot. */
s32 luna_movie_four[1] = {0}; /* D_L08_00251BD4 */

/* Movie handle passed with boss state callbacks for the first slot. */
s32 luna_movie_one[1] = {0}; /* D_L08_00251BD8 */

/* Fight start uses this movie handle with completion callbacks. */
s32 luna_intro_movie[1] = {0}; /* D_L08_00251BDC */

/* Boss orbits this center and falling objects use its height. */
Vec3 luna_arena_center[1] = {
#include "data_inc/D_L08_0026F558.inc"
};
