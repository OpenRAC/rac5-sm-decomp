/* Shape passed with beam emission phase and rate. */
BeamEmissionRanges laser_tracer_shape[1] = {
#include "data_inc/D_L01_002081F8.inc"
};

/* Target search at the configured range. */
TracerCone tracer_range_cone[1] = {
#include "data_inc/D_L01_002229E0.inc"
};

/* Target search limited by beam length and aim angles. */
TracerCone tracer_beam_cone[1] = {
#include "data_inc/D_L01_002229F0.inc"
};
