/* Record setup caches the budget and uses it to compute the weight per atom. */
s32 level_record_budget[1] = {
#include "data_inc/D_L01_001F44A4.inc"
};

/* Set during initialization of the level record manager. */
s32 D_L01_001F44A8[1] = {0}; /* D_L01_001F44A8 */

/* Atoms point here for shared links and slot counts. */
u32 level_atom_settings[4] = {0}; /* D_L01_001F44B0 */

/* Source name passed to record table allocation. */
char record_manager_source[19] = {
#include "data_inc/D_L01_0020D048.inc"
};

/* Level setting selects the initial allocation budget. */
s32 record_manager_budgets[12] = {
#include "data_inc/D_L01_0020D060.inc"
};

/* Shared data passed after the child count. */
u32 D_L01_0020D090[2] = {
#include "data_inc/D_L01_0020D090.inc"
};

/* Initial link copied during record setup. */
RecordManagerLink record_link_template[1] = {0}; /* D_L01_0020D098 */

/* Record setup stores this address in the opening field. */
u32 D_L04_0023E670[36] = {
#include "data_inc/D_L04_0023E670.inc"
};
