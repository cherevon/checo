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

#include "checo/game/actor.h"
#include "checo/game/actor_component.h"
#include "checo/game/entity.h"
#include "checo/game/status_effect_instance.h"
#include "checo/hash.h"

#include <span>
#include <vector>

namespace checo::game
{

struct StatusEffectDefinition;
class StatusEffectRegistry;

class StatusEffectComponent : public ActorComponent
{
  public:
    static constexpr checo::HashType getUniqueTypeId() { return checo::hash("StatusEffectComponent"); }

  public:
    explicit StatusEffectComponent(Actor &actor, StatusEffectRegistry *effectRegistry = nullptr);
    ~StatusEffectComponent() override = default;

  public:
    std::span<const StatusEffectInstance> getEffects() const;

    const StatusEffectInstance *findEffect(EntityId instanceId) const;

    bool hasEffect(EntityId instanceId) const;
    bool hasEffectByDefinitionId(EntityId definitionId) const;
    bool hasEffectBySourceId(EntityId sourceId, EntityType sourceType) const;

    EntityId addEffect(EntityId definitionId, EntityId sourceId, EntityType sourceType);
    EntityId addEffect(const StatusEffectDefinition &definition, EntityId sourceId, EntityType sourceType);

    void removeEffect(EntityId instanceId);
    void removeEffectsByDefinitionId(EntityId definitionId);
    void removeEffectsBySourceId(EntityId sourceId, EntityType sourceType);

    void clearEffects();

  private:
    void removeEffect(const StatusEffectInstance &effect);

  private:
    Actor &m_Actor;
    StatusEffectRegistry *m_EffectRegistry{nullptr};
    EntityId m_NextInstanceId{ENTITY_ID_INVALID};
    std::vector<StatusEffectInstance> m_Effects{};
};

inline StatusEffectComponent::StatusEffectComponent(Actor &actor, StatusEffectRegistry *effectRegistry)
    : m_Actor(actor),
      m_EffectRegistry(effectRegistry)
{
}

inline std::span<const StatusEffectInstance> StatusEffectComponent::getEffects() const
{
    return m_Effects;
}

} // namespace checo::game