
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

void test_can_encode_decode_round_trip(void)
{
    CANFrame original = {
        .id = 0x100,
        .dlc = 4,
        .data = {0x5C, 0x50, 0x0C, 0x41}
    };

    uint8_t buffer[CAN_FRAME_OVERHEAD + CAN_MAX_DATA_LENGTH] = {0};
    CANFrame decoded = {0};

    TEST_ASSERT_TRUE(
        can_encode_frame(&original, buffer, sizeof(buffer))
    );

    TEST_ASSERT_TRUE(
        can_decode_frame(
            buffer,
            CAN_FRAME_OVERHEAD + original.dlc,
            &decoded
        )
    );

    TEST_ASSERT_EQUAL_UINT16(original.id, decoded.id);
    TEST_ASSERT_EQUAL_UINT8(original.dlc, decoded.dlc);

    for (uint8_t i = 0; i < original.dlc; i++)
    {
        TEST_ASSERT_EQUAL_UINT8(
            original.data[i],
            decoded.data[i]
        );
    }
}

void test_can_zero_length_payload(void)
{
    CANFrame frame = {
        .id = 0x100,
        .dlc = 0,
        .data = {0}
    };

    TEST_ASSERT_TRUE(can_validate_frame(&frame));
}

void test_can_invalid_dlc(void)
{
    CANFrame frame = {
        .id = 0x100,
        .dlc = 9,
        .data = {0}
    };

    TEST_ASSERT_FALSE(can_validate_frame(&frame));
}

void test_can_small_buffer_rejected(void)
{
    CANFrame frame = {
        .id = 0x100,
        .dlc = 4,
        .data = {0x5C, 0x50, 0x0C, 0x41}
    };

    uint8_t buffer[4] = {0};

    TEST_ASSERT_FALSE(
        can_encode_frame(&frame, buffer, sizeof(buffer))
    );
}

void test_can_invalid_terminator(void)
{
    uint8_t buffer[] = {
        0x01, 0x00, 0x02,
        0x10, 0x20, 0x00
    };

    CANFrame decoded = {0};

    TEST_ASSERT_FALSE(
        can_decode_frame(buffer, sizeof(buffer), &decoded)
    );
}

void test_can_null_pointer(void)
{
    TEST_ASSERT_FALSE(can_validate_frame(NULL));

    TEST_ASSERT_FALSE(
        can_encode_frame(NULL, NULL, 0)
    );

    TEST_ASSERT_FALSE(
        can_decode_frame(NULL, 0, NULL)
    );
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
    RUN_TEST(test_can_encode_decode_round_trip);
    RUN_TEST(test_can_zero_length_payload);
    RUN_TEST(test_can_invalid_dlc);
    RUN_TEST(test_can_small_buffer_rejected);
    RUN_TEST(test_can_invalid_terminator);
    RUN_TEST(test_can_null_pointer);

    return UNITY_END();
}
