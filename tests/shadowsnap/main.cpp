// runtime/shadowsnap.h: a still point keeps its place inside its texel while the camera slides, and the map still
// covers what the game asked for.  g++ -std=c++17 main.cpp && ./a.out
#include "../../runtime/shadowsnap.h"
#include <cstdio>
int main()
{
	shadowsnap::State s; int bad = 0; double f0[2] = {-1, -1};
	for (int k = 0; k < 2000; k++)
	{
		const float c = std::cos(0.7f), n = std::sin(0.7f);
		float m[12] = {1, 0, 0, 1000 + 0.37f * k, 0, c, -n, 900 + 0.21f * k, 0, n, c, 1500}, hw = 600 + 5 * std::sin(k * 0.01f), hh = 500;
		float vp[4] = {-hw, -hh, hw, hh}, o[12]; for (int i = 0; i < 12; i++) o[i] = m[i];
		if (!shadowsnap::snap(s, m, vp)) { bad++; continue; }
		for (int a = 0; a < 2; a++)
		{
			double move = 0, at = 0; const double p[3] = {1200, 1100, 60};
			for (int r = 0; r < 3; r++) { move += (m[4 * r + 3] - o[4 * r + 3]) * m[4 * r + a]; at += (p[r] - m[4 * r + 3]) * m[4 * r + a]; }
			if (std::fabs(move) + (a ? hh : hw) > vp[2 + a] + 1e-2) bad++;          // covers less than needed
			double tx = at / (2 * vp[2 + a]) * 1024, f = tx - std::floor(tx);
			double d = std::fabs(f - f0[a]); d = std::min(d, 1 - d);
			if (k && d > 0.01) bad++;
			f0[a] = f;
		}
	}
	printf("%d bad\n", bad); return bad != 0;
}
