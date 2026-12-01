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
#include "checo/game/status_effect_definition.h"

#include <span>
#include <vector>

namespace checo::game
{

class StatusEffectRegistry
{
  public:
    StatusEffectRegistry() = default;
    ~StatusEffectRegistry() = default;

  public:
    std::span<const StatusEffectDefinition> getEffects() const;

    const StatusEffectDefinition *findEffect(EntityId definitionId) const;

    void addEffect(const StatusEffectDefinition &definition);

    void removeEffect(EntityId definitionId);

    void clearEffects();

  private:
    std::vector<StatusEffectDefinition> m_Effects{};
};

inline std::span<const StatusEffectDefinition> StatusEffectRegistry::getEffects() const
{
    return m_Effects;
}

inline void StatusEffectRegistry::addEffect(const StatusEffectDefinition &definition)
{
    m_Effects.push_back(definition);
}

inline void StatusEffectRegistry::clearEffects()
{
    m_Effects.clear();
}

} // namespace checo::game