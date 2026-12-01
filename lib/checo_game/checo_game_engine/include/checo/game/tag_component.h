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

#include "checo/game/actor_component.h"
#include "checo/hash.h"

#include <cstdint>
#include <string_view>
#include <unordered_map>

namespace checo::game
{

class TagComponent : public ActorComponent
{
  public:
    static constexpr checo::HashType getUniqueTypeId() { return checo::hash("TagComponent"); }

  public:
    TagComponent() = default;
    ~TagComponent() override = default;

  public:
    checo::HashType addTag(std::string_view tag);
    bool hasTag(std::string_view tag) const;

    void removeTag(std::string_view tag);
    void removeTag(checo::HashType tagHash);

    void clearTags();

  private:
    std::unordered_map<checo::HashType, int> m_TagHashes{};
};

} // namespace checo::game