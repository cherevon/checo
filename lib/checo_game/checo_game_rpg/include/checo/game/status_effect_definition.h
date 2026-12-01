/*
 * MIT License
 *
 * Copyright (c) 2026 Sergei Cherevichko
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#pragma once

#include "checo/game/entity.h"
#include "checo/game/stat_component.h"

#include <cstdint>
#include <flat_map>
#include <string>
#include <vector>

namespace checo::game
{

constexpr uint8_t STATUS_EFFECT_TYPE_BUFF = 0;
constexpr uint8_t STATUS_EFFECT_TYPE_DEBUFF = 1;

struct StatusEffectDefinition
{
    // Identity
    EntityId m_Id{};
    uint8_t m_Type{STATUS_EFFECT_TYPE_BUFF};
    std::string m_Name{};

    // UI
    std::string m_DisplayName{};
    std::string m_Description{};
    std::string m_Icon{};

    // Mechanics
    std::flat_map<EntityId, StatModifier> m_StatModifiers{};
    std::vector<std::string> m_Tags{};
};

} // namespace checo::game
