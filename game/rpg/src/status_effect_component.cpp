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

#include "checo/game/status_effect_component.h"
#include "checo/game/stat_component.h"
#include "checo/game/status_effect_definition.h"
#include "checo/game/status_effect_registry.h"
#include "checo/game/tag_component.h"

#include <algorithm>
#include <functional>

namespace checo::game
{

StatusEffectComponent::StatusEffectComponent(Actor &actor, StatusEffectRegistry *effectRegistry)
    : m_Actor(actor),
      m_EffectRegistry(effectRegistry)
{
}

StatusEffectComponent::~StatusEffectComponent() = default;

const StatusEffectInstance *StatusEffectComponent::findEffect(EntityId instanceId) const
{
    auto it = std::ranges::find(m_Effects, instanceId, &StatusEffectInstance::m_InstanceId);
    return it != m_Effects.end() ? &*it : nullptr;
}

bool StatusEffectComponent::hasEffect(EntityId instanceId) const
{
    return std::ranges::any_of(m_Effects, std::bind_front(std::equal_to{}, instanceId),
        &StatusEffectInstance::m_InstanceId);
}

bool StatusEffectComponent::hasEffectByDefinitionId(EntityId definitionId) const
{
    return std::ranges::any_of(m_Effects, std::bind_front(std::equal_to{}, definitionId),
        &StatusEffectInstance::m_DefinitionId);
}

bool StatusEffectComponent::hasEffectBySourceId(EntityId sourceId, EntityType sourceType) const
{
    return std::ranges::any_of(m_Effects, [&](const StatusEffectInstance &effect) {
        return effect.m_SourceType == sourceType && effect.m_SourceId == sourceId;
    });
}

EntityId StatusEffectComponent::addEffect(EntityId definitionId, EntityId sourceId, EntityType sourceType)
{
    // Nothing to do if the status effects registry is not available
    if (!m_EffectRegistry) {
        return ENTITY_ID_INVALID;
    }

    // Get the definition by ID
    const StatusEffectDefinition *definition = m_EffectRegistry->findEffect(definitionId);
    if (!definition) {
        return ENTITY_ID_INVALID;
    }

    // Add the effect using the definition
    return addEffect(*definition, sourceId, sourceType);
}

EntityId StatusEffectComponent::addEffect(const StatusEffectDefinition &definition, EntityId sourceId,
    EntityType sourceType)
{
    // Add the effect instance to the component
    auto &newEffectInstance = m_Effects.emplace_back(StatusEffectInstance{
        .m_InstanceId = ++m_NextInstanceId,
        .m_DefinitionId = definition.m_Id,
        .m_SourceId = sourceId,
        .m_SourceType = sourceType,
    });

    // Apply stat modifications from the effect to the actor
    StatComponent *statComponent = m_Actor.getComponent<StatComponent>();
    if (statComponent) {
        for (const auto &[statId, statModifier] : definition.m_StatModifiers) {
            statComponent->addModifier(statId, statModifier, newEffectInstance.m_InstanceId, ENTITY_TYPE_STATUS_EFFECT);
        }
    }

    // Add tags from the effect definition to the actor
    TagComponent *tagComponent = m_Actor.getComponent<TagComponent>();
    if (tagComponent) {
        for (const auto &tag : definition.m_Tags) {
            newEffectInstance.m_TagHashes.push_back(tagComponent->addTag(tag));
        }
    }

    // Return the instance ID of the newly added effect
    return newEffectInstance.m_InstanceId;
}

void StatusEffectComponent::removeEffect(EntityId instanceId)
{
    // Take ownership of the effect to be removed before erasing it (recursion safety)
    StatusEffectInstance effectToRemove;
    std::erase_if(m_Effects, [&](auto &effect) {
        if (effect.m_InstanceId == instanceId) {
            effectToRemove = std::move(effect);
            return true;
        }
        return false;
    });

    // Revoke the impact of the removed effect on the actor
    if (effectToRemove.m_InstanceId != ENTITY_ID_INVALID) {
        removeEffect(effectToRemove);
    }
}

void StatusEffectComponent::removeEffectsByDefinitionId(EntityId definitionId)
{
    // Take ownership of effects to be removed before erasing them (recursion safety)
    std::vector<StatusEffectInstance> effectsToRemove;
    std::erase_if(m_Effects, [&](auto &effect) {
        if (effect.m_DefinitionId == definitionId) {
            effectsToRemove.push_back(std::move(effect));
            return true;
        }
        return false;
    });

    // Revoke the impact of the removed effects on the actor
    for (auto &effectInst : effectsToRemove) {
        removeEffect(effectInst);
    }
}

void StatusEffectComponent::removeEffectsBySourceId(EntityId sourceId, EntityType sourceType)
{
    // Take ownership of effects to be removed before erasing them (recursion safety)
    std::vector<StatusEffectInstance> effectsToRemove;
    std::erase_if(m_Effects, [&](auto &effect) {
        if (effect.m_SourceType == sourceType && effect.m_SourceId == sourceId) {
            effectsToRemove.push_back(std::move(effect));
            return true;
        }
        return false;
    });

    // Revoke the impact of the removed effects on the actor
    for (auto &effectInst : effectsToRemove) {
        removeEffect(effectInst);
    }
}

void StatusEffectComponent::clearEffects()
{
    // Take ownership of all effects before clearing them (recursion safety)
    std::vector<StatusEffectInstance> effectsToRemove;
    effectsToRemove.swap(m_Effects);

    // Revoke the impact of all effects on the actor before clearing them
    for (auto &effectInst : effectsToRemove) {
        removeEffect(effectInst);
    }
}

void StatusEffectComponent::removeEffect(const StatusEffectInstance &effect)
{
    // Remove the effect's impact on the actor's stats
    StatComponent *statComponent = m_Actor.getComponent<StatComponent>();
    if (statComponent) {
        statComponent->removeModifiersBySourceId(effect.m_InstanceId, ENTITY_TYPE_STATUS_EFFECT);
    }

    // Remove the effect's impact on the actor's tags
    TagComponent *tagComponent = m_Actor.getComponent<TagComponent>();
    if (tagComponent) {
        for (const auto &tagHash : effect.m_TagHashes) {
            tagComponent->removeTag(tagHash);
        }
    }
}

} // namespace checo::game