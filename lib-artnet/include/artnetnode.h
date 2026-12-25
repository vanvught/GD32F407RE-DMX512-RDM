/**
 * @file artnetnode.h
 *
 */
/* Copyright (C) 2016-2026 by Arjan van Vught mailto:info@gd32-dmx.org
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

#ifndef LIB_ARTNET_INCLUDE_ARTNETNODE_H_
#define LIB_ARTNET_INCLUDE_ARTNETNODE_H_

#include <cstdint>

#ifndef ARTNET_VERSION
#error ARTNET_VERSION is not defined
#endif // ARTNET_VERSION

#if (ARTNET_VERSION >= 4) && defined(ARTNET_HAVE_DMXIN)
#ifndef E131_HAVE_DMXIN
#define E131_HAVE_DMXIN
#endif // E131_HAVE_DMXIN
#endif // (ARTNET_VERSION >= 4) && defined(ARTNET_HAVE_DMXIN)

#if defined(NODE_SHOWFILE) && defined(CONFIG_SHOWFILE_PROTOCOL_NODE_ARTNET)
#define ARTNET_SHOWFILE
#endif // defined(NODE_SHOWFILE) && defined(CONFIG_SHOWFILE_PROTOCOL_NODE_ARTNET)

#include "artnet.h"
#include "artnettimecode.h"
#include "artnettrigger.h"
#include "artnet_debug.h"
#ifdef RDM_CONTROLLER
#include "artnetrdmcontroller.h"
#endif // RDM_CONTROLLER
#ifdef RDM_RESPONDER
#include "artnetrdmresponder.h"
#endif // RDM_RESPONDER
#ifdef ARTNET_HAVE_TIMECODE
#include "network_udp.h"
#endif // ARTNET_HAVE_TIMECODE
#if (ARTNET_VERSION >= 4)
#include "e131node.h"
#endif // (ARTNET_VERSION >= 4)
#ifdef ARTNET_SHOWFILE
#include "network_config.h"
#endif // ARTNET_SHOWFILE
#include "timing.h"
#include "dmxnode.h"
#include "dmxnode_outputtype.h"
#include "board_statusled.h"
#include "ip4/address.h"

#ifndef ALIGNED
#define ALIGNED __attribute__((aligned(4)))
#endif // ALIGNED

namespace artnetnode {
inline constexpr auto kVersion4 =
#if (ARTNET_VERSION >= 4)
    true;
#else
    false;
#endif // (ARTNET_VERSION >= 4)

inline constexpr auto kController =
#ifdef RDM_CONTROLLER
    true;
#else
    false;
#endif // RDM_CONTROLLER

inline constexpr auto kResponder =
#ifdef RDM_RESPONDER
    true;
#else
    false;
#endif // RDM_RESPONDER

static_assert(!(kController && kResponder), "kController and kResponder cannot both be true");

inline constexpr auto kHaveDmxIn =
#ifdef ARTNET_HAVE_DMXIN
    true;
#else
    false;
#endif // ARTNET_HAVE_DMXIN

inline constexpr auto kHaveTimecode =
#ifdef ARTNET_HAVE_TIMECODE
    true;
#else
    false;
#endif // ARTNET_HAVE_TIMECODE

inline constexpr auto kHaveShowfile =
#ifdef ARTNET_SHOWFILE
    true;
#else
    false;
#endif // ARTNET_SHOWFILE

inline constexpr uint32_t kPollReplyQueueSize = 4;
inline constexpr uint32_t kTodRequestListSize = 4;

enum class PollReplyState : uint8_t { kWaitingTimeout, kRunning };

struct State {
    struct {
        uint32_t diag_ip;
        uint32_t poll_ip;
        uint32_t poll_reply_count;
        uint32_t poll_reply_delay_millis;
        uint32_t dmx_ip;
        uint32_t sync_millis; ///< Latest ArtSync received time
#ifdef RDM_CONTROLLER
        uint32_t tod_request_ip_list[kTodRequestListSize];
#endif // RDM_CONTROLLER
        artnet::ArtPollQueue poll_reply_queue[kPollReplyQueueSize];
        uint8_t poll_reply_queue_index;
        uint8_t poll_reply_port_index;
        PollReplyState poll_reply_state;
    } art;
    artnet::ReportCode report_code;
    artnet::Status status;
    bool send_art_poll_reply_on_change;    ///< ArtPoll : Flags Bit 1 : 1 = Send ArtPollReply whenever Node conditions change.
    bool send_art_diag_data;               ///< ArtPoll : Flags Bit 2 : 1 = Send me diagnostics messages.
    bool is_multiple_controllers_req_diag; ///< ArtPoll : Multiple controllers requesting diagnostics
    bool is_synchronous_mode;              ///< ArtSync received
    bool is_merge_mode;
    bool is_changed;
    bool disable_merge_timeout;
    bool do_record;
    bool is_rdm_enabled;
    uint8_t receiving_dmx;
    uint8_t enabled_output_ports;
    uint8_t enabled_input_ports;
    uint8_t diag_priority; ///< ArtPoll : Field 6 : The lowest priority of diagnostics message that should be sent.
};

struct Node {
    struct {
        uint16_t port_address; ///< The Port-Address is a 15 bit number composed of Net+Sub-Net+Universe.
        uint8_t sw;            ///< Bits 3-0 of the 15 bit Port-Address for a given port are encoded into the bottom 4 bits of this field.
        uint8_t sub_switch;    ///< Bits 7-4 of the 15 bit Port-Address are encoded into the bottom 4 bits of this field.
        uint8_t net_switch;    ///< Bits 14-8 of the 15 bit Port-Address are encoded into the bottom 7 bits of this field.
        dmxnode::Direction direction;
        artnet::PortProtocol protocol; ///< Art-Net 4
        bool local_merge;
    } port[dmxnode::kMaxPorts] ALIGNED;

    uint32_t ip_timecode;
    bool map_universe0; ///< Art-Net 4
};

struct Source {
    uint32_t millis;   ///< The latest time of the data received from port
    uint32_t ip;       ///< The IP address for port
    uint16_t physical; ///< The physical input port from which DMX512 data was input.
};

struct OutputPort {
    Source source_a ALIGNED;
    Source source_b ALIGNED;
    uint32_t rdm_destination_ip;
    uint8_t good_output;
    uint8_t good_output_b;
    bool is_transmitting;
    bool is_data_pending;
};

struct InputPort {
    uint32_t destination_ip;
    uint32_t millis;
    uint8_t sequence_number;
    uint8_t good_input;
};

inline artnet::FailSafe ConvertFailsafe(dmxnode::FailSafe failsafe) {
    if (failsafe > dmxnode::FailSafe::kPlayback) {
        return artnet::FailSafe::kLast;
    }

    return static_cast<artnet::FailSafe>(static_cast<uint32_t>(failsafe) + static_cast<uint32_t>(artnet::FailSafe::kLast));
}

inline dmxnode::FailSafe ConvertFailsafe(artnet::FailSafe failsafe) {
    if (failsafe > artnet::FailSafe::kRecord) {
        return dmxnode::FailSafe::kHold;
    }

    return static_cast<dmxnode::FailSafe>(static_cast<uint32_t>(failsafe) - static_cast<uint32_t>(artnet::FailSafe::kLast));
}
} // namespace artnetnode

#if (ARTNET_VERSION >= 4)
class ArtNetNode : E131Node {
#else
class ArtNetNode {
#endif // (ARTNET_VERSION >= 4)
   public:
    ArtNetNode();

    void SetOutput(DmxNodeOutputType* dmx_node_output_type);
    [[nodiscard]] DmxNodeOutputType* GetOutput() const;

    void SetLongName(const char*);
    [[nodiscard]] const char* GetLongName() const;
    void GetLongNameDefault(char*);

    void SetShortName(uint32_t port_index, const char*);
    [[nodiscard]] const char* GetShortName(uint32_t port_index) const;

    void SetDisableMergeTimeout(bool disable);
    [[nodiscard]] bool GetDisableMergeTimeout() const;

    void SetFailSafe(dmxnode::FailSafe fail_safe);
    [[nodiscard]] dmxnode::FailSafe GetFailSafe() const;

    void SetUniverse(uint32_t port_index, uint16_t universe);
    [[nodiscard]] uint16_t GetUniverse(uint32_t port_index) const;

    void SetDirection(uint32_t port_index, dmxnode::Direction port_direction);
    [[nodiscard]] dmxnode::Direction GetDirection(uint32_t port_index) const;

    void SetUniverse(uint32_t port_index, dmxnode::Direction port_direction, uint16_t universe);
    bool GetUniverse(uint32_t port_index, uint16_t& universe, dmxnode::Direction port_direction);

    void SetMergeMode(uint32_t port_index, dmxnode::MergeMode merge_mode);
    [[nodiscard]] dmxnode::MergeMode GetMergeMode(uint32_t port_index) const;

#ifdef OUTPUT_HAVE_STYLESWITCH
    void SetOutputStyle(uint32_t port_index, dmxnode::OutputStyle output_style);
    [[nodiscard]] dmxnode::OutputStyle GetOutputStyle(uint32_t port_index) const;
#endif // OUTPUT_HAVE_STYLESWITCH

    void GoodOutputBSet(uint32_t port_index, uint8_t set);
    void GoodOutputBClear(uint32_t port_index, uint8_t set);

    void SetRdm(bool do_enable);
    [[nodiscard]] bool GetRdm() const { return state_.is_rdm_enabled; }

    void SetRdm(uint32_t port_index, bool enable);
    [[nodiscard]] bool Rdm(uint32_t port_index) const;

    void SendArtTodData(uint32_t port_index);

    void Print();

    void Start();
    void Stop();
    void Run();

#ifdef ARTNET_SHOWFILE
    void HandleShowFile(const artnet::ArtDmx* artdmx) {
        current_millis_ = timing::Millis();
        ip_address_from_ = network::GetPrimaryIp();
        receive_buffer_ = reinterpret_cast<uint8_t*>(const_cast<artnet::ArtDmx*>(artdmx));
        HandleDmx();
    }
#endif // ARTNET_SHOWFILE

    void SetRecordShowfile(bool do_record) { state_.do_record = do_record; }
    [[nodiscard]] bool GetRecordShowfile() const { return state_.do_record; }

    [[nodiscard]] uint8_t GetVersion() const { return artnet::kVersion; }

    [[nodiscard]] uint32_t GetActiveInputPorts() const { return state_.enabled_input_ports; }
    [[nodiscard]] uint32_t GetActiveOutputPorts() const { return state_.enabled_output_ports; }

    [[nodiscard]] dmxnode::Direction PortDirection(uint32_t port_index) const;

    bool GetPortAddress(uint32_t port_index, uint16_t& address) const;
    bool GetPortAddress(uint32_t port_index, uint16_t& address, dmxnode::Direction port_direction) const;

    bool GetOutputPort(uint16_t universe, uint32_t& port_index);

    void StopOutputPort(uint32_t port_index);

#ifdef RDM_RESPONDER
    void SetRdmResponder(ArtNetRdmResponder* responder, bool enable = true);
#endif // RDM_RESPONDER

#ifdef ARTNET_HAVE_TIMECODE
    void SendTimeCode(const struct artnet::TimeCode* timecode) {
        assert(timecode != nullptr);
        memcpy(&art_time_code_.frames, timecode, sizeof(struct artnet::TimeCode));
        network::udp::Send(handle_, reinterpret_cast<const uint8_t*>(&art_time_code_), sizeof(struct artnet::ArtTimeCode), node_.ip_timecode, artnet::kUdpPort);
    }

    void SetArtTimeCodeCallbackFunction(ArtTimeCodeCallbackFunctionPtr art_time_code_callback_function_ptr) { art_time_code_callback_function_ptr_ = art_time_code_callback_function_ptr; }

    void SetTimeCodeIp(uint32_t destination_ip) { node_.ip_timecode = destination_ip; }
#endif // ARTNET_HAVE_TIMECODE

#ifdef ARTNET_HAVE_TRIGGER
    void SetArtTriggerCallbackFunctionPtr(ArtTriggerCallbackFunctionPtr art_trigger_callback_function_ptr) { art_trigger_callback_function_ptr_ = art_trigger_callback_function_ptr; }
#endif // ARTNET_HAVE_TRIGGER

    void SetDestinationIp(uint32_t port_index, uint32_t destination_ip) {
        if (port_index < dmxnode::kMaxPorts) {
            input_port_[port_index].destination_ip = destination_ip;
            ARTNET_DEBUG_PRINTF("destination_ip=" IPSTR, IP2STR(input_port_[port_index].destination_ip));
        }
    }

    [[nodiscard]] uint32_t GetDestinationIp(uint32_t port_index) const {
        if (port_index < dmxnode::kMaxPorts) {
            return input_port_[port_index].destination_ip;
        }

        return 0;
    }

    void static StaticCallbackFunction(const uint8_t* buffer, uint32_t size, uint32_t from_ip, uint16_t from_port) { s_this->InputUdp(buffer, size, from_ip, from_port); }

    static ArtNetNode* Get() { return s_this; }

#if (ARTNET_VERSION >= 4)
   private:
    void SetUniverse4(uint32_t port_index);
    void SetDirection4(uint32_t port_index);
    void SetLedBlinkMode4(board::statusled::Mode mode);
    void HandleAddress4(uint8_t command, uint32_t port_index);
    uint8_t GetGoodOutput4(uint32_t port_index);

   public:
    void SetPortProtocol4(uint32_t port_index, artnet::PortProtocol port_protocol);
    [[nodiscard]] artnet::PortProtocol GetPortProtocol4(uint32_t port_index) const;

    void SetMapUniverse0(bool map_universe0 = false) { node_.map_universe0 = map_universe0; }
    [[nodiscard]] bool IsMapUniverse0() const { return node_.map_universe0; }

    void SetPriority4(uint32_t priority);
    void SetPriority4(uint32_t port_index, uint8_t priority);
    [[nodiscard]] uint8_t GetPriority4(uint32_t port_index) const;

    [[nodiscard]] uint32_t GetActiveOutputPorts4() const { return E131Node::GetActiveOutputPorts(); }
    [[nodiscard]] uint32_t GetActiveInputPorts4() const { return E131Node::GetActiveInputPorts(); }
#endif // (ARTNET_VERSION >= 4)

   private:
    void SetFailSafe(artnet::FailSafe fail_safe);
    void SetSwitch(uint32_t port_index, uint8_t swi);

    void SendDiag(artnet::PriorityCodes priority_code, const char* format, ...);

    void HandlePoll();
    void HandleDmx();
    void HandleSync();
    void HandleAddress();
    void HandleTimeCode();
    void HandleTimeSync();
    void HandleTodControl();
    void HandleTodData();
    void HandleTodRequest();
    void HandleRdm(uint32_t length);
    void HandleRdmSub();
    void HandleIpProg();
    void HandleDmxIn();
    void HandleInput();
    void SetLocalMerging();
    void HandleRdmIn();
    void HandleTrigger();

    void SetPortAddress(uint32_t port_index);

    void UpdateMergeStatus(uint32_t port_index);
    void CheckMergeTimeouts(uint32_t port_index);

    void ProcessPollReply(uint32_t port_index);
    void SendPollReply(uint32_t port_index, uint32_t destination_ip, artnet::ArtPollQueue* poll_queue = nullptr);
    void PollReplyQueueAdd(uint16_t target_port_address_bottom, uint16_t target_port_address_top);

    void SendTodRequest(uint32_t port_index);

    void SetNetworkDataLossCondition();

    void FailSafeRecord();
    void FailSafePlayback();

    void InputUdp(const uint8_t* buffer, uint32_t size, uint32_t from_ip, uint16_t from_port);

    int32_t handle_{-1};
    uint32_t ip_address_from_;
    uint32_t current_millis_{0};
    uint32_t packet_millis_{0};
    uint8_t* receive_buffer_{nullptr};

    DmxNodeOutputType* dmxnode_output_type_{nullptr};

    ArtTimeCodeCallbackFunctionPtr art_time_code_callback_function_ptr_{nullptr};
    ArtTriggerCallbackFunctionPtr art_trigger_callback_function_ptr_{nullptr};

    artnetnode::Node node_;
    artnetnode::State state_;
    artnetnode::OutputPort output_port_[dmxnode::kMaxPorts];
    artnetnode::InputPort input_port_[dmxnode::kMaxPorts];

    artnet::ArtPollReply art_poll_reply_;
#ifdef ARTNET_HAVE_DMXIN
    artnet::ArtDmx art_dmx_;
#endif // ARTNET_HAVE_DMXIN
#if defined(RDM_CONTROLLER) || defined(RDM_RESPONDER)
    union UArtTodPacket {
        artnet::ArtTodData art_tod_data;
        artnet::ArtTodRequest art_tod_request;
        artnet::ArtRdm art_rdm;
    };
    UArtTodPacket art_tod_packet_;
#ifdef RDM_CONTROLLER
    ArtNetRdmController rdm_controller_;
#endif // RDM_CONTROLLER
#ifdef RDM_RESPONDER
    ArtNetRdmResponder* rdm_responder_{nullptr};
#endif // RDM_RESPONDER
#endif // defined(RDM_CONTROLLER) || defined(RDM_RESPONDER)
#ifdef ARTNET_HAVE_TIMECODE
    artnet::ArtTimeCode art_time_code_;
#endif // ARTNET_HAVE_TIMECODE
#ifdef ARTNET_ENABLE_SENDDIAG
    artnet::ArtDiagData diag_data_;
#endif // ARTNET_ENABLE_SENDDIAG

    static inline ArtNetNode* s_this;
};

inline void ArtNetNode::SetPortAddress(uint32_t port_index) {
    node_.port[port_index].port_address = artnet::MakePortAddress(node_.port[port_index].net_switch, node_.port[port_index].sub_switch, node_.port[port_index].sw);
}

inline void ArtNetNode::SetOutput(DmxNodeOutputType* dmx_node_output_type) {
    dmxnode_output_type_ = dmx_node_output_type;
#if (ARTNET_VERSION >= 4)
    E131Node::SetOutput(dmx_node_output_type);
#endif // (ARTNET_VERSION >= 4)
}

inline DmxNodeOutputType* ArtNetNode::GetOutput() const {
    return dmxnode_output_type_;
}

inline const char* ArtNetNode::GetLongName() const {
    return reinterpret_cast<const char*>(art_poll_reply_.long_name);
}

inline void ArtNetNode::SetDisableMergeTimeout(bool disable) {
    state_.disable_merge_timeout = disable;
#if (ARTNET_VERSION >= 4)
    E131Node::SetDisableMergeTimeout(disable);
#endif // (ARTNET_VERSION >= 4)
}

inline bool ArtNetNode::GetDisableMergeTimeout() const {
    return state_.disable_merge_timeout;
}

inline uint16_t ArtNetNode::GetUniverse(uint32_t port_index) const {
    assert(port_index < dmxnode::kMaxPorts);
    if (node_.port[port_index].protocol == artnet::PortProtocol::kArtnet) {
        return node_.port[port_index].port_address;
    }
#if (ARTNET_VERSION >= 4)
    if (node_.port[port_index].protocol == artnet::PortProtocol::kSacn) {
        return E131Node::GetUniverse(port_index);
    }
#endif // (ARTNET_VERSION >= 4)

    return 0;
}

inline dmxnode::Direction ArtNetNode::GetDirection(uint32_t port_index) const {
    assert(port_index < dmxnode::kMaxPorts);
    return node_.port[port_index].direction;
}

inline bool ArtNetNode::GetUniverse(uint32_t port_index, uint16_t& universe, dmxnode::Direction port_direction) {
    if (node_.port[port_index].protocol == artnet::PortProtocol::kArtnet) {
        return ArtNetNode::GetPortAddress(port_index, universe, port_direction);
    }
#if (ARTNET_VERSION >= 4)
    if (node_.port[port_index].protocol == artnet::PortProtocol::kSacn) {
        return E131Node::GetUniverse(port_index, universe, port_direction);
    }
#endif // (ARTNET_VERSION >= 4)
    return false;
}

inline dmxnode::MergeMode ArtNetNode::GetMergeMode(uint32_t port_index) const {
    assert(port_index < dmxnode::kMaxPorts);
    if ((output_port_[port_index].good_output & artnet::GoodOutput::kMergeModeLtp) == artnet::GoodOutput::kMergeModeLtp) {
        return dmxnode::MergeMode::kLtp;
    }
    return dmxnode::MergeMode::kHtp;
}

inline bool ArtNetNode::Rdm(uint32_t port_index) const {
    assert(port_index < dmxnode::kMaxPorts);
    return !((output_port_[port_index].good_output_b & artnet::GoodOutputB::kRdmDisabled) == artnet::GoodOutputB::kRdmDisabled);
}

inline void ArtNetNode::GoodOutputBSet(uint32_t port_index, uint8_t set) {
    output_port_[port_index].good_output_b |= set;
}

inline void ArtNetNode::GoodOutputBClear(uint32_t port_index, uint8_t set) {
    output_port_[port_index].good_output_b &= static_cast<uint8_t>(~set);
}

inline dmxnode::Direction ArtNetNode::PortDirection(uint32_t port_index) const {
    assert(port_index < dmxnode::kMaxPorts);
    return node_.port[port_index].direction;
}

inline bool ArtNetNode::GetPortAddress(uint32_t port_index, uint16_t& address) const {
    assert(port_index < dmxnode::kMaxPorts);

    if (node_.port[port_index].direction == dmxnode::Direction::kDisable) {
        return false;
    }

    address = node_.port[port_index].port_address;
    return true;
}

inline bool ArtNetNode::GetPortAddress(uint32_t port_index, uint16_t& address, dmxnode::Direction port_direction) const {
    assert(port_index < dmxnode::kMaxPorts);

    if (port_direction == dmxnode::Direction::kDisable) {
        return false;
    }

    address = node_.port[port_index].port_address;
    return node_.port[port_index].direction == port_direction;
}

inline bool ArtNetNode::GetOutputPort(uint16_t universe, uint32_t& port_index) {
    for (port_index = 0; port_index < dmxnode::kMaxPorts; port_index++) {
        if (node_.port[port_index].direction != dmxnode::Direction::kOutput) {
            continue;
        }
        if ((node_.port[port_index].protocol == artnet::PortProtocol::kArtnet) && (universe == node_.port[port_index].port_address)) {
            return true;
        }
    }
    return false;
}

inline void ArtNetNode::StopOutputPort(uint32_t port_index) {
    if (output_port_[port_index].is_transmitting) {
        output_port_[port_index].is_transmitting = false;
        dmxnode_output_type_->Stop(port_index); // Stop DMX if was running
    }
}

inline void ArtNetNode::Run() {
#ifdef ARTNET_HAVE_DMXIN
    HandleDmxIn();
#endif // ARTNET_HAVE_DMXIN

#if (ARTNET_VERSION >= 4)
    E131Node::Run();
#endif // (ARTNET_VERSION >= 4)

    current_millis_ = timing::Millis();
    const auto kDeltaMillis = current_millis_ - packet_millis_;

    if (kDeltaMillis >= artnet::kNetworkDataLossTimeout * 1000) {
        SetNetworkDataLossCondition();
    }

    if (kDeltaMillis >= (1U * 1000U)) {
        state_.receiving_dmx &= static_cast<uint8_t>(~(1U << static_cast<uint8_t>(dmxnode::Direction::kOutput)));
    }

#if (DMXNODE_PORTS > 0)
    if ((((art_poll_reply_.status1 & artnet::Status1::kIndicatorMask) == artnet::Status1::kIndicatorNormalMode)) && (board::statusled::GetMode() != board::statusled::Mode::kFast)) {
#if (ARTNET_VERSION >= 4)
        if (state_.receiving_dmx != 0) {
            SetLedBlinkMode4(board::statusled::Mode::kData);
        } else {
            SetLedBlinkMode4(board::statusled::Mode::kNormal);
        }
#else
        if (state_.receiving_dmx != 0) {
            board::statusled::SetMode(board::statusled::Mode::kData);
        } else {
            board::statusled::SetMode(board::statusled::Mode::kNormal);
        }
#endif // (ARTNET_VERSION >= 4)
    }
#endif // (DMXNODE_PORTS > 0)

    auto& entry = state_.art.poll_reply_queue[state_.art.poll_reply_queue_index];

    if (__builtin_expect((entry.art_poll_millis != 0), 0)) {
        if (state_.art.poll_reply_state == artnetnode::PollReplyState::kWaitingTimeout) {
            if ((current_millis_ - entry.art_poll_millis) > state_.art.poll_reply_delay_millis) {
                state_.art.poll_reply_state = artnetnode::PollReplyState::kRunning;
                state_.art.poll_reply_port_index = 0;
            }
        } else {
            SendPollReply(state_.art.poll_reply_port_index, entry.art_poll_reply_ip_address, &entry);

            state_.art.poll_reply_port_index++;

            if (state_.art.poll_reply_port_index >= dmxnode::kMaxPorts) {
                entry.art_poll_millis = 0;
                state_.art.poll_reply_state = artnetnode::PollReplyState::kWaitingTimeout;
            }
        }
    } else {
        state_.art.poll_reply_queue_index++;
        if (state_.art.poll_reply_queue_index == artnetnode::kPollReplyQueueSize) {
            state_.art.poll_reply_queue_index = 0;
        }
    }

#ifdef RDM_CONTROLLER
    if (__builtin_expect((state_.is_rdm_enabled), 0)) {
#ifdef ARTNET_HAVE_DMXIN
        HandleRdmIn();
#endif // ARTNET_HAVE_DMXIN
        rdm_controller_.Run();
    }
#endif // RDM_CONTROLLER
}

#if (ARTNET_VERSION >= 4)
inline artnet::PortProtocol ArtNetNode::GetPortProtocol4(uint32_t port_index) const {
    assert(port_index < dmxnode::kMaxPorts);
    return node_.port[port_index].protocol;
}

inline void ArtNetNode::SetPriority4(uint32_t port_index, uint8_t priority) {
    E131Node::SetPriority(port_index, priority);
}

inline void ArtNetNode::SetPriority4(uint32_t priority) {
    art_poll_reply_.acn_priority = static_cast<uint8_t>(priority);

    for (uint32_t port_index = 0; port_index < dmxnode::kMaxPorts; port_index++) {
        E131Node::SetPriority(port_index, static_cast<uint8_t>(priority));
    }
}

inline uint8_t ArtNetNode::GetPriority4(uint32_t port_index) const {
    return E131Node::GetPriority(port_index);
}

inline uint8_t ArtNetNode::GetGoodOutput4(uint32_t port_index) {
    assert(port_index < dmxnode::kMaxPorts);

    uint16_t universe;
    const auto kIsActive = E131Node::GetUniverse(port_index, universe, dmxnode::Direction::kOutput);

    ARTNET_DEBUG_PRINTF("Port %u, Active %c, Universe %d, %s", static_cast<unsigned>(port_index), kIsActive ? 'Y' : 'N', static_cast<unsigned>(universe), dmxnode::GetMergeMode(E131Node::GetMergeMode(port_index), true));

    if (kIsActive) {
        uint8_t status = artnet::GoodOutput::kOutputIsSacn;
        status = status | (E131Node::IsTransmitting(port_index) ? artnet::GoodOutput::kDataIsBeingTransmitted : artnet::GoodOutput::kOutputNone);
        status = status | (E131Node::IsMerging(port_index) ? artnet::GoodOutput::kOutputIsMerging : artnet::GoodOutput::kOutputNone);
        return status;
    }

    return 0;
}

inline void ArtNetNode::SetLedBlinkMode4(board::statusled::Mode mode) {
    static board::statusled::Mode s_mode;

    if (s_mode != mode) {
        s_mode = mode;
        ARTNET_DEBUG_PRINTF("mode=%u", static_cast<unsigned>(mode));
    }

    E131Node::SetEnableDataIndicator(mode == board::statusled::Mode::kNormal);

    for (uint32_t port_index = 0; port_index < dmxnode::kMaxPorts; port_index++) {
        if (E131Node::IsTransmitting(port_index)) {
            return;
        }
    }

    board::statusled::SetMode(mode);
}
#endif // (ARTNET_VERSION >= 4)

#endif // LIB_ARTNET_INCLUDE_ARTNETNODE_H_
