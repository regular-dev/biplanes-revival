/*
  Biplanes Revival
  Copyright (C) 2019-2025 Regular-dev community
  https://regular-dev.org
  regular.dev.org@gmail.com

  This program is free software: you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation, either version 3 of the License, or
  (at your option) any later version.

  This program is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#pragma once

#include <include/enums.hpp>
#include <include/timer.hpp>
#include <lib/SDL_Vector.h>

#include <vector>
#include <cstddef>

// Forward declarations
class Plane;

// Use the same DIFFICULTY format as in the rest of the project
using DifficultyType = DIFFICULTY::DIFFICULTY;

// New structure for tracking movement patterns
struct AiPatternTracker
{
  static constexpr size_t MAX_POSITIONS = 32;

  std::vector<SDL_Vector> mRecentPositions {};
  std::vector<float> mRecentDirections {};
  Timer mPursuitTimer {0.0f};
  Timer mPatternBreakCooldown {0.0f};
  bool mIsInCircularPattern {false};
  bool mIsStalePursuit {false};
  SDL_Vector mLastOpponentPosition {};
  float mLastOpponentDirection {};

  void update(const Plane& self, const Plane& opponent);
  bool isCircularPattern() const;
  bool isStalePursuit() const;
  bool shouldBreakCircularPattern(const Plane& self, const Plane& opponent) const;
  void reset();
  SDL_Vector getLastOpponentPosition() const { return mLastOpponentPosition; }
  const std::vector<SDL_Vector>& getRecentPositions() const { return mRecentPositions; }
};

// Structure for defining bot "personality"
struct AiPersonality
{
  enum class Type {
    AGGRESSIVE,    // Aggressive - always attacks
    DEFENSIVE,     // Defensive - prefers to avoid conflicts
    BALANCED,      // Balanced - mixed strategy
    PREDICTIVE    // Predictive - uses complex tactics
  };

  Type type {Type::BALANCED};
  float aggressiveness {0.5f};       // 0.0 - very cautious, 1.0 - very aggressive
  float predictionWeight {0.5f};     // Weight of prediction in decision making
  float riskTolerance {0.5f};        // Risk tolerance
  float adaptability {0.5f};         // Ability to adapt to opponent's style

  void updateBasedOnDifficulty(DifficultyType difficulty);
  bool shouldUseAggressiveStrategy(const Plane& self, const Plane& opponent) const;
  bool shouldUseDefensiveStrategy(const Plane& self, const Plane& opponent) const;
  float getModifiedAimCone(float baseAimCone) const;
};
