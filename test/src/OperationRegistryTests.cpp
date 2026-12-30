#include "gtest/gtest.h"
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
    constexpr Input input{{20001, 12}, {7, 0, 0}};

    TEST(OperationRegistryTests, ServiceBindingsAreIndependent)
    {
        first.value = 1.5f;
        second.value = 2.5f;
        Root root{{1, 0}};
        ASSERT_TRUE(a.Load(&input, sizeof(input), firstEntries.data(), firstEntries.size(), &root, 1));
        ASSERT_TRUE(b.Load(&input, sizeof(input), secondEntries.data(), secondEntries.size(), &root, 1));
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
        EXPECT_FALSE(a.Load(&input, sizeof(input), noServices.data(), noServices.size(), &root, 1));
    }

    TEST(OperationRegistryTests, DuplicateIdsFailBeforeSetup)
    {
        constexpr auto duplicate = CombineOperations(firstEntries, secondEntries);
        first.initialized = 0;
        Root root{{1, 0}};
        EXPECT_FALSE(a.Load(&input, sizeof(input), duplicate.data(), duplicate.size(), &root, 1));
        EXPECT_EQ(0u, first.initialized);
    }

    struct Checksum
    {
        Instruction instruction{20019, 12};
        Operation_CANCRCJ1850Config config{0, 8, 56};
        uint8_t padding = 0;
    };

    TEST(OperationRegistryTests, ChecksumWritesBackToTheInputFrame)
    {
        const Checksum image;
        Root root{{0, 1}};
        ASSERT_TRUE(a.Load(&image, sizeof(image), noServices.data(), noServices.size(), &root, 1));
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
        EXPECT_FALSE(a.Load(&image, sizeof(image), noServices.data(), noServices.size(), &root, 1));
        image.config = {0, 8, 57};
        EXPECT_FALSE(a.Load(&image, sizeof(image), noServices.data(), noServices.size(), &root, 1));
    }
}
