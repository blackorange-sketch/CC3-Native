#pragma once
// The game fits the shadow map's camera to the visible ground anew every frame: its position slides by fractions of a
// shadow map texel and its size changes by fractions of a percent while the player's camera moves, so the edges of all
// shadows crawl ("pulse"). Here its size is kept while it still fits (at most kSlack larger than needed) and its
// position is moved onto whole texels of the map: a still object then covers the same texels from frame to frame.
#include <algorithm>
#include <cmath>

namespace shadowsnap {
constexpr int kGrid = 512;            // steps across the map: whole texels for maps of 512, 1024, 2048...
constexpr float kSlack = 1.12f;       // how much larger than needed the kept size may be
constexpr float kGrow = 1.06f;        // the size taken when a new one is needed
struct State { float hw = 0, hh = 0; };

inline float keepHalf(float have, float need)
{
	need *= (float)kGrid / (kGrid - 1);   // room for the shift of half a step
	return have >= need && have <= need * kSlack ? have : need * kGrow;
}
// m: camera to world, 3 rows of 4 (columns: x axis, y axis, z axis, position); vp: the view plane min x, min y, max x, max y
inline bool snap(State& s, float* m, float* vp)
{
	for (int i = 0; i < 12; i++) if (!std::isfinite(m[i])) return false;
	for (int i = 0; i < 4; i++) if (!std::isfinite(vp[i])) return false;
	float hw = (vp[2] - vp[0]) * 0.5f, hh = (vp[3] - vp[1]) * 0.5f;
	if (!(hw > 1.f && hh > 1.f && hw < 1e5f && hh < 1e5f)) return false;
	const double c[2] = {(vp[0] + vp[2]) * 0.5, (vp[1] + vp[3]) * 0.5};
	s.hw = keepHalf(s.hw, hw); s.hh = keepHalf(s.hh, hh);
	const double step[2] = {2.0 * s.hw / kGrid, 2.0 * s.hh / kGrid};
	double pos[3] = {m[3], m[7], m[11]};
	for (int a = 0; a < 2; a++)
	{
		const double ax[3] = {m[a], m[4 + a], m[8 + a]};
		double p = m[3] * ax[0] + m[7] * ax[1] + m[11] * ax[2] + c[a];
		double d = std::floor(p / step[a] + 0.5) * step[a] - p + c[a];
		for (int k = 0; k < 3; k++) pos[k] += ax[k] * d;
	}
	for (int k = 0; k < 3; k++) m[3 + 4 * k] = (float)pos[k];
	vp[0] = -s.hw; vp[1] = -s.hh; vp[2] = s.hw; vp[3] = s.hh;
	return true;
}
}
