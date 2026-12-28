/* Ship exhaust uses the engine index to select joint and particle settings. */
ShipExhaustData EngineParts[1] = {
#include "data_inc/D_01EF0870.inc"
};

/* Clank exhaust selects particle settings and a joint matrix by engine index. */
TransitionExhaustData clank_trans_exhaust[1] = {
#include "data_inc/D_01EF0B78.inc"
};

/* Skyboard exhaust selects particle settings and a joint matrix by engine index. */
TransitionExhaustData skyboard_trans_exhaust[1] = {
#include "data_inc/D_01EF0C60.inc"
};
