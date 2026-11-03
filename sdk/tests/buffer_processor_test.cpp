// Build with -DWITH_TESTS=on, run ./buffer_processor_test from the build dir.
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>

#include <gtest/gtest.h>

#include "tofi/tofi_compute.h"
#include "tofi/tofi_config.h"
#include "tofi/tofi_util.h"
#include "v4l_buffer_access_interface.h"

#define private public
#include "buffer_processor.h"
#undef private

using namespace std::chrono;
using Clock = steady_clock;

namespace {

BufferProcessor::Tofi_v4l2_buffer makeFrame(uint16_t value) {
    BufferProcessor::Tofi_v4l2_buffer frame;
    frame.data = std::shared_ptr<uint8_t>(new uint8_t[1],
                                          std::default_delete<uint8_t[]>());
    frame.tofiBuffer = std::shared_ptr<uint16_t>(
        new uint16_t[1]{value}, std::default_delete<uint16_t[]>());
    frame.size = sizeof(uint16_t);
    return frame;
}

} // namespace

// The queue's 200 ms default pop equals the 5 fps frame period. The old poll
// timed out there, slept 10 ms and returned ~8 ms after a push at 202 ms.
TEST(BufferProcessorProcessBuffer,
     ReturnsFramePushedAfterOnePopTimeoutOnArrival) {
    BufferProcessor processor;
    const auto start = Clock::now();
    Clock::time_point pushed;
    std::thread producer([&] {
        std::this_thread::sleep_until(start + milliseconds(202));
        pushed = Clock::now();
        processor.m_process_done_Q.push(makeFrame(42));
    });

    uint16_t out = 0;
    const aditof::Status status = processor.processBuffer(&out);
    const auto returned = Clock::now();
    producer.join();

    EXPECT_EQ(status, aditof::Status::OK);
    EXPECT_EQ(out, 42);
    EXPECT_LT(duration_cast<microseconds>(returned - pushed).count(), 5000);
}

TEST(BufferProcessorProcessBuffer, WaitsTheOldRetryBudgetBeforeFailing) {
    BufferProcessor processor;
    const auto start = Clock::now();
    uint16_t out = 0;

    EXPECT_EQ(processor.processBuffer(&out), aditof::Status::GENERIC_ERROR);
    EXPECT_GE(duration_cast<milliseconds>(Clock::now() - start).count(), 600);
}
