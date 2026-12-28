/* Set when the user edits an option */
u8 options_changed[1] = {0}; /* D_L01_001FDB64 */

/* Countdown converted to seconds for the confirmation dialog */
u32 options_dialog_timer[1] = {0}; /* D_L01_001FDB68 */

/* Selects the progressive display confirmation step */
u32 options_dialog_state[1] = {0}; /* D_L01_001FE380 */

/* Counter tested when an option changes */
u16 options_change_ticks[1] = {0}; /* D_L01_001FE384 */
