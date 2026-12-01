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
#include "checo/hash.h"

#include <vector>

namespace checo::game
{

class StatusEffectHandler;

struct StatusEffectInstance
{
  public:
    // Identity and source information for the status effect instance
    EntityId m_InstanceId{ENTITY_ID_INVALID};
    EntityId m_DefinitionId{ENTITY_ID_INVALID};
    EntityId m_SourceId{ENTITY_ID_INVALID};
    EntityType m_SourceType{ENTITY_TYPE_NONE};

    // Tracking of applied modifications (to remove them later if needed)
    std::vector<checo::HashType> m_TagHashes{};
};

} // namespace checo::game