#include "output_formatter.h"
#include "test_helpers.h"

TEST(output_formatter) {
    market_data::OutputFormatter formatter;
    
    // Create test normalized tick
    market_data::NormalizedTick tick;
    tick.symbol_id = 100;
    tick.normalized_price = 10000;
    tick.normalized_size = 1000;
    tick.side = market_data::Side::BID;
    tick.normalized_timestamp = 1234567890;
    tick.valid = true;
    
    // Test formatting
    auto formatted = formatter.format(tick);
    ASSERT_EQ(formatted.size(), market_data::OutputFormatter::getFrameSize());
    
    // Test parsing formatted output
    auto parsed = formatter.parseFormatted(formatted);
    ASSERT_TRUE(parsed.valid);
    ASSERT_EQ(parsed.symbol_id, tick.symbol_id);
    ASSERT_EQ(parsed.normalized_price, tick.normalized_price);
}

