#include "gtest/gtest.h"
#include "Operations/Operation_FIRFilter.h"

using namespace EmbeddedIOOperations;
using namespace OperationArchitecture;

TEST(Operation_FIRFilterTests, ValidatesAndRebindsTrailingCoefficients)
{
    struct Payload
    {
        Operation_FIRFilterConfig config;
        float coefficient;
    };
    const Payload flash{{0.01f, 1, 0}, 0.5f};
    const Payload ram{{0.01f, 1, 0}, 2.0f};
    using Filter = Operation_FIRFilter<float>;
    static_assert(std::is_same_v<Filter::Config, Operation_FIRFilterConfig>);
    constexpr auto entry = Bind<Filter>(20013);
    static_assert(!entry.Persistent);
    EXPECT_EQ((OperationSignature{1, 1}), entry.Validate({&flash, sizeof(flash)}));
    EXPECT_FALSE(entry.Validate({&flash, sizeof(flash.config)}).Valid());

    RecordBuffer<float> samples(2, 1000);
    samples.Frames[0].Valid = true;
    samples.Frames[0].State = 4.0f;
    Instance<Filter> filter(&flash.config);
    EXPECT_FLOAT_EQ(2.0f, filter.Execute(samples));
    filter.Rebind(&ram.config);
    EXPECT_FLOAT_EQ(8.0f, filter.Execute(samples));
}
