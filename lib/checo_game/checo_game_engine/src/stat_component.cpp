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

#include "checo/game/stat_component.h"

namespace checo::game
{

StatComponent::StatComponent() = default;

StatComponent::~StatComponent() = default;

void StatComponent::addStat(EntityId statId, float baseValue)
{
    auto statIter = m_Stats.find(statId);
    if (statIter == m_Stats.end()) {
        m_Stats[statId] = Stat{
            .m_BaseValue = baseValue,
            .m_CurrentValue = baseValue,
        };
    } else { // Stat already exists
        statIter->second.m_BaseValue = baseValue;
        calculateStat(statIter->second);
    }
}

void StatComponent::removeStat(EntityId statId)
{
    m_Stats.erase(statId);
}

float StatComponent::getCurrentStatValue(EntityId statId) const
{
    auto statIter = m_Stats.find(statId);
    if (statIter == m_Stats.end()) {
        return 0.0f;
    }
    return statIter->second.m_CurrentValue;
}

float StatComponent::getMaxStatValue(EntityId statId) const
{
    auto statIter = m_Stats.find(statId);
    if (statIter == m_Stats.end()) {
        return 0.0f;
    }
    return statIter->second.m_ComputedMax;
}

float StatComponent::getBaseStatValue(EntityId statId) const
{
    const auto statIter = m_Stats.find(statId);
    if (statIter == m_Stats.end()) {
        return 0.0f;
    }

    return statIter->second.m_BaseValue;
}

void StatComponent::setBaseStatValue(EntityId statId, float newBase)
{
    auto statIter = m_Stats.find(statId);
    if (statIter == m_Stats.end() || statIter->second.m_BaseValue == newBase) {
        return;
    }

    statIter->second.m_BaseValue = newBase;
    calculateStat(statIter->second);
}

void StatComponent::applyInstantChange(EntityId statId, float delta, StatModifier::Operation operation)
{
    auto statIter = m_Stats.find(statId);
    if (statIter == m_Stats.end()) {
        return;
    }

    switch (operation) {
    case StatModifier::kFlatAdd:
        statIter->second.m_CurrentValue += delta;
        break;
    case StatModifier::kPercentAdd:
        statIter->second.m_CurrentValue += statIter->second.m_CurrentValue * delta;
        break;
    case StatModifier::kPercentMult:
        statIter->second.m_CurrentValue *= delta;
        break;
    default:
        // Unknown operation, ignore
        break;
    }

    statIter->second.m_CurrentValue = std::clamp(statIter->second.m_CurrentValue, 0.0f, statIter->second.m_ComputedMax);
}

std::span<const StatModifier> StatComponent::getModifiers(EntityId statId) const
{
    const auto statIter = m_Stats.find(statId);
    if (statIter == m_Stats.end()) {
        return {};
    }

    return statIter->second.m_Modifiers;
}

void StatComponent::addModifier(EntityId statId, const StatModifier &modifier)
{
    auto statIter = m_Stats.find(statId);
    if (statIter == m_Stats.end()) {
        return;
    }

    statIter->second.m_Modifiers.push_back(modifier);
    calculateStat(statIter->second);
}

void StatComponent::addModifier(EntityId statId, const StatModifier &modifier, EntityId sourceId, EntityType sourceType)
{
    auto statIter = m_Stats.find(statId);
    if (statIter == m_Stats.end()) {
        return;
    }

    auto &newModifier = statIter->second.m_Modifiers.emplace_back(modifier);
    newModifier.m_SourceId = sourceId;
    newModifier.m_SourceType = sourceType;
    calculateStat(statIter->second);
}

void StatComponent::removeModifiersBySourceId(EntityId sourceId, EntityType sourceType)
{
    for (auto [statId, stat] : m_Stats) {
        const auto delCount = std::erase_if(stat.m_Modifiers,
            [&](const StatModifier &mod) { return mod.m_SourceType == sourceType && mod.m_SourceId == sourceId; });
        if (delCount > 0) {
            calculateStat(stat);
        }
    }
}

void StatComponent::calculateStat(Stat &stat)
{
    float flatAdd = 0.0f;
    float percentAdd = 0.0f;
    float percentMult = 1.0f;

    for (const auto &mod : stat.m_Modifiers) {
        switch (mod.m_Operation) {
        case StatModifier::kFlatAdd:
            flatAdd += mod.m_Value;
            break;
        case StatModifier::kPercentAdd:
            percentAdd += mod.m_Value;
            break;
        case StatModifier::kPercentMult:
            percentMult *= mod.m_Value;
            break;
        default:
            // Unknown operation, ignore
            break;
        }
    }

    stat.m_ComputedMax = (stat.m_BaseValue + flatAdd) * (1.0f + percentAdd) * percentMult;
    stat.m_CurrentValue = std::clamp(stat.m_CurrentValue, 0.0f, stat.m_ComputedMax);
}

} // namespace checo::game