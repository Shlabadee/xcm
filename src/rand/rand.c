#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include <math.h>
#include <string.h>

#include "XCM_rand.h"

#define L_PI 3.14159274101257324219f

static inline uint64_t h_rol64(const uint64_t x, const uint64_t k)
{
	return (x << k) | (x >> (64 - k));
}

static inline uint64_t h_ror64(const uint64_t x, const uint64_t k)
{
	return (x >> k) | (x << (64 - k));
}

uint64_t XCM_Rand64(XCM_RState* state)
{
	uint64_t result;
	uint64_t t;

	result = h_rol64(state->state[1] * 5, 7) * 9;
	t = state->state[1] << 17;

	state->state[2] ^= state->state[0];
	state->state[3] ^= state->state[1];
	state->state[1] ^= state->state[2];
	state->state[0] ^= state->state[3];

	state->state[2] ^= t;
	state->state[3] = h_rol64(state->state[3], 45);

	return result;
}

uint32_t XCM_Rand32(XCM_RState* state)
{
	static uint64_t random_sample = 0;
	static uint8_t sample_counter = 0;
	uint32_t output;

	if (sample_counter == 0)
	{
		random_sample = XCM_Rand64(state);
		sample_counter = 2;
	}

	output = (uint32_t)random_sample;
	random_sample >>= 32;
	--sample_counter;

	return output;
}

uint16_t XCM_Rand16(XCM_RState* state)
{
	static uint64_t random_sample = 0;
	static uint8_t sample_counter = 0;
	uint16_t output;

	if (sample_counter == 0)
	{
		random_sample = XCM_Rand64(state);
		sample_counter = 4;
	}

	output = (uint16_t)random_sample;
	random_sample >>= 16;
	--sample_counter;

	return output;
}

uint8_t XCM_Rand8(XCM_RState* state)
{
	static uint64_t random_sample = 0;
	static uint8_t sample_counter = 0;
	uint8_t output;

	if (sample_counter == 0)
	{
		random_sample = XCM_Rand64(state);
		sample_counter = 8;
	}

	output = (uint8_t)random_sample;
	random_sample >>= 8;
	--sample_counter;

	return output;
}

int64_t XCM_Rand64Range(XCM_RState* state, int64_t min, int64_t max)
{
	int64_t signed_range = max - min + 1;
	uint64_t range = (uint64_t)signed_range;
	uint64_t threshold = UINT64_MAX - (UINT64_MAX % range);

	uint64_t rnd;
	do
	{
		rnd = XCM_Rand64(state);
	}
	while (rnd >= threshold);

	return (int64_t)(rnd % range) + min;
}

int8_t XCM_Rand8Range(XCM_RState* state, const int8_t min, const int8_t max)
{
	int range = ((int)max - (int)min) + 1;
	int threshold = INT8_MAX - (INT8_MAX % range);
	int r;

	do
	{
		r = XCM_Rand8(state) & INT8_MAX;
	}
	while (r >= threshold);

	return (int8_t)((r % range) + min);
}

static inline float h_clamp(const float value, const float min, const float max)
{
	if (value < min)
		return min;
	else if (value > max)
		return max;
	return value;
}

float XCM_RandfCurve(XCM_RState* state, const float offset, const float scale)
{
	const float u1 = XCM_Randf(state);
	const float u2 = XCM_Randf(state);
	const float z = sqrtf(-2.f * logf(u1)) * cosf(2.f * L_PI * u2);
	return h_clamp((z * scale) + offset, 0.f, 1.f);
}

float XCM_RandfCurveRange(XCM_RState* state, const float min, const float max,
                          const float scale)
{
	const float mean = 0.5f * (min + max);
	const float stdev = (max - min) / scale;
	const float u1 = XCM_Randf(state), u2 = XCM_Randf(state);
	const float r = sqrtf(-2.f * logf(u1));
	const float theta = 2.f * L_PI * u2;
	const float z = r * cosf(theta);
	return mean + (z * stdev);
}

#ifdef BASICSEED

	#include <time.h>

uint64_t XCM_GetRSeed(void)
{
	const uint64_t base_seed = 0xfdedceb10fd672d1;
	uint64_t timestamp = time(0);
	timestamp ^= h_rol64(timestamp, 33);
	timestamp *= 0xff51afd7ed558ccdULL;
	timestamp ^= h_ror64(timestamp, 33);
	timestamp *= 0xc4ceb9fe1a85ec53ULL;
	timestamp ^= h_rol64(timestamp, 33);
	return timestamp ^ base_seed;
}
#else
	#if defined __linux__ || defined __APPLE__ || defined __FreeBSD__
uint64_t XCM_GetRSeed(void)
{
	uint64_t seed;
	size_t rb;
	FILE* dev_urandom = NULL;

	dev_urandom = fopen("/dev/urandom", "rb");

	if (dev_urandom == NULL)
		return 1;

	rb = fread(&seed, 1, sizeof(seed), dev_urandom);

	if (rb != sizeof(seed))
		seed = 2;

	fclose(dev_urandom);
	return seed;
}

	#else
		#ifdef _WIN32

			#include <windows.h>

uint64_t XCM_GetRSeed(void)
{
	HCRYPTPROV hProvider = 0;
	uint64_t seed = 1;

	if (CryptAcquireContext(&hProvider, NULL, NULL, PROV_RSA_FULL, CRYPT_VERIFYCONTEXT))
	{
		if (CryptGenRandom(hProvider, sizeof(seed), (BYTE*)&seed))
		{
			CryptReleaseContext(hProvider, 0);
			return seed;
		}
		else
			printf("CryptGenRandom failed. Error: %lu\n", GetLastError());

		CryptReleaseContext(hProvider, 0);
	}
	else
	{
		printf("CryptAcquireContext failed. Error: %lu\n", GetLastError());
	}

	return seed;
}

		#endif
	#endif
#endif

static uint64_t h_splitmix64(const uint64_t x)
{
	uint64_t z = (x + 0x9e3779b97f4a7c15ULL);
	z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
	z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
	return z ^ (z >> 31);
}

void XCM_RandInit(XCM_RState* state, const uint64_t seed)
{
	state->state[0] = h_splitmix64(seed);
	state->state[1] = h_splitmix64(state->state[0]);
	state->state[2] = h_splitmix64(state->state[1]);
	state->state[3] = h_splitmix64(state->state[2]);
}
