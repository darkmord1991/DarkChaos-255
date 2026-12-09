#ifndef HINTERLAND_BG_RATING_H
#define HINTERLAND_BG_RATING_H

// Pure math, so the unit tests can include it without the DC include chain.
#include "Define.h"

#include <cmath>

namespace HinterlandBGRating
{
    // v_hlbg_player_seasonal_stats shows 1200 + SUM(rating_change) of the season.
    constexpr int32 BASE_RATING = 1200;
    constexpr float K_FACTOR = 32.0f;

    // Elo against the other team's average rating. `result` is 1 for a win, 0 for a loss, 0.5 for a draw.
    inline int32 RatingChange(int32 rating, int32 opponentAverage, float result)
    {
        float const expected = 1.0f / (1.0f + std::pow(10.0f, float(opponentAverage - rating) / 400.0f));
        return int32(std::lround(K_FACTOR * (result - expected)));
    }
}

#endif
