/* Trigger activation starts the idle voice. */
SoundPointer sentry_trigger_idle_sound[1] = {0}; /* D_L06_001F7BD4 */

/* Trigger activation uses the first pointer for the alert voice. */
u32 sentry_trigger_alert_sound[5] = {
#include "data_inc/D_L06_001F7BD8.inc"
};
