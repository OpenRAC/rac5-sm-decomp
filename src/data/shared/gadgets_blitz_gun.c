/* Enables the search whose radius depends on player distance. */
u8 blitz_near_query_enabled[1] = {
#include "data_inc/D_L01_002072E0.inc"
};

/* Enables the search centered behind the shot origin. */
u8 blitz_range_query_enabled[1] = {
#include "data_inc/D_L01_002072E1.inc"
};

/* Scales the forward displacement of the near search center. */
f32 blitz_near_center_scale[1] = {
#include "data_inc/D_L01_002072E4.inc"
};

/* The leading scale converts player distance into a search radius. */
BlitzNearSettings blitz_near_settings[1] = {
#include "data_inc/D_L01_002072E8.inc"
};
