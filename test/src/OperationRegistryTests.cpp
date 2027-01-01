#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "MockDigitalService.h"
#include "Operations/EmbeddedIOOperationRegistry.h"

using namespace EmbeddedIOServices;
using namespace EmbeddedIOOperations;
using namespace OperationArchitecture;

namespace
{
    struct Analog final : IAnalogService
    {
        float value = 0;
        unsigned initialized = 0;
        void InitPin(analogpin_t pin) override { initialized = pin; }
        float Read(analogpin_t) override { return value; }
    };

    Analog first;
    Analog second;
    constexpr IAnalogService *firstService = &first;
    constexpr IAnalogService *secondService = &second;
    Interpreter a;
    Interpreter b;
    using First = EmbeddedIOOperationServices<&a, NoService<ITimerService>, NoService<IDigitalService>, firstService>;
    using Second = EmbeddedIOOperationServices<&b, NoService<ITimerService>, NoService<IDigitalService>, secondService>;
    constexpr auto firstEntries = IO::Operations<First>();
    constexpr auto secondEntries = IO::Operations<Second>();
    constexpr auto noServices = IO::Operations<EmbeddedIOOperationServices<&a>>();

    struct Input
    {
        Instruction instruction;
        Operation_AnalogPinReadConfig config;
    };
    constexpr uint32_t analogId = 20001;
    constexpr Input input{{0, 8}, {7, 0, 0}};

    TEST(OperationRegistryTests, ServiceBindingsAreIndependent)
    {
        first.value = 1.5f;
        second.value = 2.5f;
        Root root{{1, 0}};
        ASSERT_TRUE(a.Load(&input, sizeof(input), {&analogId, 1}, firstEntries.data(), firstEntries.size(), &root, 1));
        ASSERT_TRUE(b.Load(&input, sizeof(input), {&analogId, 1}, secondEntries.data(), secondEntries.size(), &root, 1));
        Operation<&a> readA{&input.instruction};
        Operation<&b> readB{&input.instruction};
        EXPECT_EQ(first.initialized, 7u);
        EXPECT_EQ(second.initialized, 7u);
        EXPECT_EQ(1.5f, readA.Execute<float>());
        EXPECT_EQ(2.5f, readB.Execute<float>());
        EXPECT_EQ(0u, a.InstanceCount());
        EXPECT_EQ(0u, b.InstanceCount());
        a.Clear();
        b.Clear();
    }

    TEST(OperationRegistryTests, NoHardwareExcludesAnalogInputs)
    {
        Root root{{1, 0}};
        EXPECT_FALSE(a.Load(&input, sizeof(input), {&analogId, 1}, noServices.data(), noServices.size(), &root, 1));
    }

    TEST(OperationRegistryTests, DuplicateIdsFailBeforeSetup)
    {
        constexpr auto duplicate = CombineOperations(firstEntries, secondEntries);
        first.initialized = 0;
        Root root{{1, 0}};
        EXPECT_FALSE(a.Load(&input, sizeof(input), {&analogId, 1}, duplicate.data(), duplicate.size(), &root, 1));
        EXPECT_EQ(0u, first.initialized);
    }

    constexpr uint32_t checksumId = 20019;
    struct Checksum
    {
        Instruction instruction{0, 8};
        Operation_CANCRCJ1850Config config{0, 8, 56};
        uint8_t padding = 0;
    };

    TEST(OperationRegistryTests, ChecksumWritesBackToTheInputFrame)
    {
        const Checksum image;
        Root root{{0, 1}};
        ASSERT_TRUE(a.Load(&image, sizeof(image), {&checksumId, 1}, noServices.data(), noServices.size(), &root, 1));
        Variable frame = CANData_t{{0xff, 1, 2, 3, 4, 5, 6, 7}};
        Variable *args[] = {&frame};
        Operation<&a>{root.Address}.Execute(args);
        const CANData_t output = frame;
        EXPECT_EQ(0xff, output.Data[0]);
        for (int i = 1; i < 7; ++i) EXPECT_EQ(i, output.Data[i]);
        EXPECT_EQ(0, output.Data[7]);
        EXPECT_EQ(0u, a.InstanceCount());
        a.Clear();
    }

    TEST(OperationRegistryTests, ChecksumRejectsOutOfBoundsAccess)
    {
        Checksum image;
        Root root{{0, 1}};
        image.config = {57, 8, 0};
        EXPECT_FALSE(a.Load(&image, sizeof(image), {&checksumId, 1}, noServices.data(), noServices.size(), &root, 1));
        image.config = {0, 8, 57};
        EXPECT_FALSE(a.Load(&image, sizeof(image), {&checksumId, 1}, noServices.data(), noServices.size(), &root, 1));
    }
}

namespace
{
    struct Timer final : ITimerService
    {
        tick_t now = 10;
        tick_t GetTick() override { return now; }
        tick_t GetTicksPerSecond() override { return 1000; }
        void ScheduleCallBack(tick_t) override { ADD_FAILURE(); }
    };

    Timer timer;
    Timer otherTimer;
    testing::StrictMock<MockDigitalService> digital;
    constexpr ITimerService *timerService = &timer;
    constexpr IDigitalService *digitalService = &digital;
    using Services = EmbeddedIOOperationServices<&a, timerService, digitalService>;
    static_assert(std::is_empty_v<Operation_GetTick<Services::TimerService>>);
    static_assert(!Binding::Persistent<Operation_DigitalPinWrite<Services::DigitalService>>);

    // Either missing dependency must omit the recorder without leaving a hole.
    constexpr auto selected = MakeOperations(
        Bind<Operation_DigitalPinRead, digitalService>(20002),
        Bind<Operation_DigitalPinInterruptRecord, NoService<IDigitalService>, timerService>(20003),
        Bind<Operation_DigitalPinInterruptRecord, digitalService, NoService<ITimerService>>(20003),
        Bind<Operation_DigitalPinInterruptRecord, digitalService, timerService>(20003),
        Bind<Operation_GetTick, timerService>(20009));
    static_assert(selected.size() == 3);
    static_assert(selected[0].Id == 20002 && selected[1].Id == 20003 && selected[2].Id == 20009);
    static_assert(!selected[0].Persistent);
    static_assert(selected[1].Persistent && selected[1].PayloadSize == sizeof(Operation_DigitalPinInterruptRecordConfig));
    static_assert(MakeOperations(Bind<Operation_GetTick, NoService<ITimerService>>(20009)).empty());

    TEST(OperationRegistryTests, NestedTimerBindingsUseTheirOwnInterpreter)
    {
        static constexpr ITimerService *secondTimer = &otherTimer;
        using Other = EmbeddedIOOperationServices<&b, secondTimer>;
        constexpr auto entries = IO::Operations<Services>();
        constexpr auto otherEntries = IO::Operations<Other>();
        constexpr auto none = IO::Operations<EmbeddedIOOperationServices<&a>>();
        static_assert(none.size() == 5 && none.back().Id == 20036);
        static constexpr uint32_t ids[] = {20009, 20014};
        static constexpr uint32_t digitalId = 20002;
        const Instruction tick{0, 4};
        const Instruction missing{0, 8};
        Root root{{1, 0}};
        otherTimer.now = timer.now + 50;
        ASSERT_TRUE(a.Load(&tick, sizeof(tick), {ids, 1}, entries.data(), entries.size(), &root, 1));
        ASSERT_TRUE(b.Load(&tick, sizeof(tick), {ids, 1}, otherEntries.data(), otherEntries.size(), &root, 1));
        Operation<&a> tickA{&tick};
        Operation<&b> tickB{&tick};
        EXPECT_EQ(timer.now, tickA.Execute<tick_t>());
        EXPECT_EQ(otherTimer.now, tickB.Execute<tick_t>());
        EXPECT_EQ(0u, a.InstanceCount());
        EXPECT_EQ(0u, b.InstanceCount());

        // Both interpreters execute the same child address with different timers.
        const struct
        {
            Instruction interval;
            Operation_IntervalConfig<&a> config;
            Instruction child;
        } nested{{1, 16}, {0}, tick};
        root.Signature = {1, 1, 1};
        ASSERT_TRUE(a.Load(&nested, sizeof(nested), {ids, 2}, entries.data(), entries.size(), &root, 1));
        ASSERT_TRUE(b.Load(&nested, sizeof(nested), {ids, 2}, otherEntries.data(), otherEntries.size(), &root, 1));
        Variable now = tick_t{123};
        Variable result;
        Variable *args[] = {&now, &result};
        Operation<&a>{root.Address}.Execute(args);
        EXPECT_EQ(timer.now, static_cast<tick_t>(result));
        Operation<&b>{root.Address}.Execute(args);
        EXPECT_EQ(otherTimer.now, static_cast<tick_t>(result));
        EXPECT_EQ(123u, static_cast<tick_t>(now));
        root.Signature = {1, 0};

        struct Input
        {
            Instruction instruction;
            Operation_DigitalPinReadConfig config;
        } input{missing, {1, 0, 0}};
        EXPECT_FALSE(b.Load(&input, sizeof(input), {&digitalId, 1}, otherEntries.data(), otherEntries.size(), &root, 1));
        a.Clear();
        b.Clear();
    }

    TEST(OperationRegistryTests, TickDifferenceUsesUnsignedElapsedTicksWithoutATimer)
    {
        constexpr Instruction instruction{0, 4};
        constexpr uint32_t id = 20036;
        Root root{{1, 2}};
        ASSERT_TRUE(a.Load(&instruction, sizeof(instruction), {&id, 1}, noServices.data(), noServices.size(), &root, 1));
        const Operation<&a> elapsed{root.Address};
        EXPECT_EQ(123u, elapsed.Execute<tick_t>(1123u, 1000u));
        EXPECT_EQ(0u, elapsed.Execute<tick_t>(5u, 5u));
        EXPECT_EQ(1u, elapsed.Execute<tick_t>(0u, UINT32_MAX));
        EXPECT_EQ(32u, elapsed.Execute<tick_t>(16u, 0xfffffff0u));
        EXPECT_EQ(UINT32_MAX, elapsed.Execute<tick_t>(0u, 1u));
        EXPECT_EQ(0u, a.InstanceCount());
        a.Clear();
    }
}
