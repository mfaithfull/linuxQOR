// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_PIPELINE_FLOW
#define QOR_PP_H_PIPELINE_FLOW

namespace qor{ namespace pipeline{

    enum class FlowState
    {
        Ok,
        Empty,
        Stalled,
        EndOfStream,
        Error
    };

    //Contract for the composite data-path calls (Read/Write/Pull/Push/Pump):
    //  Ok          - progress made this call, more may follow (live, retryable)
    //  Empty       - no units produced this call, stream still open (live, retryable)
    //  Stalled     - cannot proceed now due to backpressure/buffer pressure (live, retryable)
    //  EndOfStream - terminal: no more data will ever follow, not a failure
    //  Error       - terminal failure
    //A composite call forwards the first non-Ok state from the calls it composes.
    //Only Ok is "success with data"; Empty and Stalled are live states a pump may retry.
    //EndOfStream and Error end the pump; only Error is a failure.

    constexpr bool IsOk(FlowState state) { return state == FlowState::Ok; }
    constexpr bool IsEmpty(FlowState state) { return state == FlowState::Empty; }
    constexpr bool IsStalled(FlowState state) { return state == FlowState::Stalled; }
    constexpr bool IsEndOfStream(FlowState state) { return state == FlowState::EndOfStream; }
    constexpr bool IsError(FlowState state) { return state == FlowState::Error; }

    //Made forward progress on this call (units moved), regardless of whether the stream ended.
    constexpr bool IsProgress(FlowState state) { return state == FlowState::Ok; }

    //The stream is finished: no further pumping can yield data. Not necessarily a failure.
    constexpr bool IsTerminal(FlowState state) { return state == FlowState::EndOfStream || state == FlowState::Error; }

    //The call failed. The only genuinely erroneous state; Empty and Stalled are not failures.
    constexpr bool IsFailure(FlowState state) { return state == FlowState::Error; }

    //The stream is still live: another pump attempt could move data. Excludes the terminal states.
    constexpr bool CanMakeProgress(FlowState state) { return state == FlowState::Ok || state == FlowState::Empty || state == FlowState::Stalled; }

    //Pump/loop should continue while this holds: progress this step and the stream is not terminal.
    constexpr bool ShouldContinue(FlowState state) { return state == FlowState::Ok; }

}}//qor::pipeline

#endif//QOR_PP_H_PIPELINE_FLOW
