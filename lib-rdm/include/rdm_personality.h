/**
 * @file rdm_personality.h
 *
 */
/* Copyright (C) 2018-2026 by Arjan van Vught mailto:info@gd32-dmx.org
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:

 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.

 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */

#ifndef LIB_RDM_INCLUDE_RDM_PERSONALITY_H_
#define LIB_RDM_INCLUDE_RDM_PERSONALITY_H_

#include <cstdint>
#include <cassert>

#include "dmxnode_outputtype.h"
#include "rdm_debug.h"

namespace rdm {
namespace personality {
inline constexpr auto kDescriptionMaxLength = 32U;
} // namespace personality

class Personality {
   public:
    Personality(const char* description, DmxNodeOutputType* output_type) noexcept {
        assert(description != nullptr);

        if (output_type == nullptr) {
            slots_ = 0;
        } else {
            slots_ = output_type->GetDmxFootprint();
            dmxnode_output_type_ = output_type;
        }

        SetDescription(description);
    }

    Personality(const char* description, uint16_t slots) noexcept : slots_(slots) {
        RDM_DEBUG_ENTRY();
        assert(description != nullptr);

        SetDescription(description);

        RDM_DEBUG_EXIT();
    }

    [[nodiscard]] uint16_t GetSlots() const { return slots_; }

    [[nodiscard]] DmxNodeOutputType* GetDmxNodeOutputType() const { return dmxnode_output_type_; }

    void SetDescription(const char* description) noexcept {
        assert(description != nullptr);

        description_length_ = 0;

        const auto* src = description;
        auto* dst = description_;

        for (uint32_t i = 0; (*src != 0) && (i < rdm::personality::kDescriptionMaxLength); i++) {
            *dst = *src;
            src++;
            dst++;
            description_length_++;
        }
    }

    [[nodiscard]] const char* GetDescription() const { return description_; }

    [[nodiscard]] uint8_t GetDescriptionLength() const { return static_cast<uint8_t>(description_length_); }

    void DescriptionCopyTo(char* p, uint8_t& length) noexcept {
        assert(p != nullptr);

        const auto* src = description_;
        auto* dst = p;
        uint8_t i;

        for (i = 0; (i < description_length_) && (i < length); i++) {
            *dst = *src;
            src++;
            dst++;
        }

        length = i;
    }

   private:
    uint16_t slots_;
    DmxNodeOutputType* dmxnode_output_type_{nullptr};
    char description_[rdm::personality::kDescriptionMaxLength];
    uint32_t description_length_{0};
};
} // namespace rdm
#endif // LIB_RDM_INCLUDE_RDM_PERSONALITY_H_
