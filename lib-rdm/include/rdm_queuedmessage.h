/**
 * @file rdm_queuedmessage.h
 *
 */
/* Copyright (C) 2018-2025 by Arjan van Vught mailto:info@gd32-dmx.org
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

#ifndef LIB_RDM_INCLUDE_RDM_QUEUEDMESSAGE_H_
#define LIB_RDM_INCLUDE_RDM_QUEUEDMESSAGE_H_

#include <cstdint>

#include "e120.h"

namespace rdm {
struct QueuedMessageData {
    uint8_t command_class;     ///< 21
    uint8_t param_id[2];       ///< 22, 23
    uint8_t param_data_length; ///< 24	PDL	Range 0 to 231
    uint8_t param_data[231];   ///< 25,,,,	PD	6.2.3 Message Length
};

class QueuedMessage {
   public:
    QueuedMessage();
    ~QueuedMessage();

    [[nodiscard]] uint8_t GetMessageCount() const;

    void Handler(uint8_t* rdm_data);

    bool Add(const struct rdm::QueuedMessageData* msg);

   private:
    void Copy(struct e120::Message* rdm_message, uint32_t index);

    uint8_t message_count_{0};
    bool is_never_queued_{true};

    struct rdm::QueuedMessageData* queued_message_;
};
} // namespace rdm
#endif // LIB_RDM_INCLUDE_RDM_QUEUEDMESSAGE_H_
