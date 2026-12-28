/* Wrench update clears this flag before the guarded action. */
u8 D_L01_00208FAC[1] = {0}; /* D_L01_00208FAC */

/* Wrench update resets this flag and a later test sets it. */
u8 D_L01_00208FAD[1] = {0}; /* D_L01_00208FAD */

/* Guards repeated ground strikes and is cleared by the wrench update. */
u8 mp_wrench_ground_hit[1] = {0}; /* D_L16_001BE3F4 */

/* Secondary ground strike flag cleared by the wrench update. */
u8 D_L16_001BE3F5[1] = {0}; /* D_L16_001BE3F5 */
