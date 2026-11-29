#include "../scoring.hpp"
#include "factors.hpp"

/// ================================
/// TODO
/// ================================

// Your profile factor. See the README.
//
// Put the answer-point values your factor uses here, as named constants,
// with a comment saying what each one means and why you chose it.
static const double SAME_SERIOUSNESS_POINTS  = 3.00; // If they have the same level of seriousness, give more points but not a lot as other factors are more important
static const double ONE_APART_SERIOUSNESS_POINTS = 1.00; // If their seriousness levels are similar, give a small amount of points
static const double OVER_TWO_APART_SERIOUSNESS_POINTS = -10.00; // If their seriousness is not similar, reduce their points by a lot as they likely have different goals

/// my_factor(pair):
///     Return how many answer points `pair.u1` and `pair.u2` get from your
///     factor.

double my_factor(const PairContext& pair) {
    const int seriousness_difference = std::abs(pair.u1.seriousness - pair.u2.seriousness);

    if (seriousness_difference == 0) {
        return SAME_SERIOUSNESS_POINTS;
    } else if (seriousness_difference == 1) {
        return ONE_APART_SERIOUSNESS_POINTS;
    }
    return OVER_TWO_APART_SERIOUSNESS_POINTS;
}

/// ================================
/// END OF TODO
/// ================================
