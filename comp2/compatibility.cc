#include "scoring.hpp"


static constexpr int YEAR_DIFF_MAX = 2; // max allowed difference in academic year

/// get_match_type(u1, u2):
///     Determine the MatchType between users `u1` and `u2`.

MatchType get_match_type(const User& u1, const User& u2) {
    const bool love = u1.loveprefs.count(u2.gender) &&
                      u2.loveprefs.count(u1.gender);

    const bool friendship = u1.friendprefs.count(u2.gender) &&
                            u2.friendprefs.count(u1.gender);

    return love       ? MatchType::LOVE
         : friendship ? MatchType::FRIENDSHIP
         : MatchType::NEITHER;
}

/// get_crush_type(u1, u2):
///     Determine the Crush status between users `u1` and `u2`.

Crush get_crush_type(const User& u1, const User& u2) {
    return (u1.crush == u2.id && u2.crush == u1.id) ? Crush::MUTUAL
         : (u1.crush == u2.id || u2.crush == u1.id) ? Crush::ONE_WAY
         :                                            Crush::NO_CRUSH;
}

/// ================================
/// TODO
/// ================================

/// check_compatibility(u1, u2):
///     Check if users `u1` and `u2` are compatible matches based on various
///     criteria specified in the README.

bool check_compatibility(const User& u1, const User& u2) {
    // Prevent users from matching with themselves
    if (u1.id == u2.id) {
        return false;
    }

    // Prevent cross-school matching
    if (u1.college != u2.college) {
        return false;
    }

    // Prevent matching if seeking different things (love, friendship)
    if (get_match_type(u1, u2) == MatchType::NEITHER) {
        return false;
    }

    // Match mutual crushes and skip class year, age, and house rules
    if (u1.crush == u2.id && u2.crush == u1.id) {
        return true;
    }

    // Prevent matching across large year gaps
    if (abs(u1.year - u2.year) > YEAR_DIFF_MAX) {
        return false;
    }

    // Prevent matching if users don't fit within the others' age preferences
    if (u1.min_compatible_age.has_value() && u2.age < u1.min_compatible_age) {
        return false;
    }
    if (u1.max_compatible_age.has_value() && u2.age > u1.max_compatible_age) {
        return false;
    }
    if (u2.min_compatible_age.has_value() && u1.age < u2.min_compatible_age) {
        return false;
    }
    if (u2.max_compatible_age.has_value() && u1.age > u2.max_compatible_age) {
        return false;
    }

    // Prevent matching if a user doesn't want to date within their house and the houses match
    if ((u1.no_house_matches || u2.no_house_matches) && u1.house == u2.house) {
        return false;
    }

    // Prevent matching if one user is in the other's blocked houses
    const auto it1 = find(u1.blocked_houses.begin(), u1.blocked_houses.end(), u2.house);
    const auto it2 = find(u2.blocked_houses.begin(), u2.blocked_houses.end(), u1.house);
    if (it1 != u1.blocked_houses.end() || it2 != u2.blocked_houses.end()) {
        return false;
    }

    return true;
}

/// ================================
/// END OF TODO
/// ================================
