
#include "unity.h"
#include "sensor.h"
#include "diagnostics.h"
#include "ecu_controller.h"
#include "can_bus.h"

void setUp(void) {}

void tearDown(void) {}

void test_valid_engine_temperature(void)
{
    SensorData sensor = {
        SENSOR_ENGINE_TEMPERATURE, 90.0f, true
    };

    TEST_ASSERT_TRUE(sensor_validate(&sensor));
}

void test_invalid_engine_temperature(void)
{
    SensorData sensor = {
        SENSOR_ENGINE_TEMPERATURE, 200.0f, true
    };

    TEST_ASSERT_FALSE(sensor_validate(&sensor));
}

void test_low_fuel_warning(void)
{
    SensorData sensor = {
        SENSOR_FUEL_LEVEL, 10.0f, true
    };

    TEST_ASSERT_EQUAL(DTC_LOW_FUEL,
                      diagnostics_check(&sensor));
}

void test_engine_overheat_fault(void)
{
    SensorData sensor = {
        SENSOR_ENGINE_TEMPERATURE, 120.0f, true
    };

    TEST_ASSERT_EQUAL(DTC_ENGINE_OVERHEAT,
                      diagnostics_check(&sensor));
}

void test_valid_can_frame(void)
{
    CANFrame frame = {
        .id = 0x100,
        .dlc = 4,
        .data = {0x5C, 0x50, 0x0C, 0x41}
    };

    TEST_ASSERT_TRUE(can_validate_frame(&frame));
}

void test_invalid_can_identifier(void)
{
    CANFrame frame = {
        .id = 0x800,
        .dlc = 2,
        .data = {0x10, 0x20}
    };

    TEST_ASSERT_FALSE(can_validate_frame(&frame));
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_valid_engine_temperature);
    RUN_TEST(test_invalid_engine_temperature);
    RUN_TEST(test_low_fuel_warning);
    RUN_TEST(test_engine_overheat_fault);
    RUN_TEST(test_valid_can_frame);
    RUN_TEST(test_invalid_can_identifier);

    return UNITY_END();
}
