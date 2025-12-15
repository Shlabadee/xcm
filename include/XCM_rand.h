#ifndef LIBXCM_RAND_H
#define LIBXCM_RAND_H

#ifdef __cplusplus
extern "C" {
#endif

#define XCM_RANDXFCURVE_DEFAULT_SCALE 0.166666671633720397949f
#define XCM_RANDXFCURVERANGE_DEFAULT_SCALE 6.f

#include <stdbool.h>
#include <stdint.h>

#include <string.h>

typedef struct XCM_RState
{
	uint64_t state[4];
} XCM_RState;

uint64_t XCM_Rand64(XCM_RState* state);
uint32_t XCM_Rand32(XCM_RState* state);
uint16_t XCM_Rand16(XCM_RState* state);
uint8_t XCM_Rand8(XCM_RState* state);

static inline float XCM_Randf(XCM_RState* state)
{
	const uint32_t MASK_SIGNIFICAND_F = ((1UL << 23) - 1UL);
	const uint32_t MASK_EXPONENT_F = (127UL << 23);
	float f;
	const uint32_t i = (XCM_Rand32(state) & MASK_SIGNIFICAND_F) | MASK_EXPONENT_F;
	memcpy(&f, &i, sizeof(f)); // f = *((float*)&i);
	return --f;
}

static inline double XCM_Randd(XCM_RState* state)
{
	const uint64_t MASK_SIGNIFICAND_D = ((1ULL << 52) - 1ULL);
	const uint64_t MASK_EXPONENT_D = (1023ULL << 52);
	double d;
	const uint64_t i = (XCM_Rand64(state) & MASK_SIGNIFICAND_D) | MASK_EXPONENT_D;
	memcpy(&d, &i, sizeof(d));
	return --d;
}

static inline float XCM_RandfRange(XCM_RState* state, const float min, const float max)
{
	return (XCM_Randf(state) * (max - min)) + min;
}

static inline double XCM_RanddRange(XCM_RState* state, const double min, const double max)
{
	return (XCM_Randd(state) * (max - min)) + min;
}

int64_t XCM_Rand64Range(XCM_RState* state, const int64_t min, const int64_t max);
int8_t XCM_Rand8Range(XCM_RState* state, const int8_t min, const int8_t max);
/*
bell curve random number, between [0, 1]
if `offset` == `0.5f`, set the scale to `XCM_RANDXFCURVE_DEFAULT_SCALE` to keep the RNG as
centered as possible (97.5%)
*/
float XCM_RandfCurve(XCM_RState* state, const float offset, const float scale);
/*
bell curve RNG between `min` and `max`
a smaller `scale` results in a wider curve and value range
a larger `scale` results in the opposite
use `XCM_RANDXFCURVERANGE_DEFAULT_SCALE` for default value
*/
float XCM_RandfCurveRange(XCM_RState* state, const float min, const float max,
                          const float scale);
/*
biased boolean RNG
if `bias` == `0.5f`, no bias
if `bias` > `0.5f`, bias towards `true`
if `bias` < `0.5f`, bias towards `false`
*/
static inline bool XCM_RandBoolean(XCM_RState* state, const float bias)
{
	return XCM_Randf(state) < bias;
}
uint64_t XCM_GetRSeed(void);
void XCM_RandInit(XCM_RState* state, const uint64_t seed);

#ifdef __cplusplus
}
#endif
#endif
