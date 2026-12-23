
#include <stdio.h>
#include "sensor.h"
#include "diagnostics.h"
#include "ecu_controller.h"
#include "can_bus.h"

int main(void)
{
    printf("\n====================================\n");
    printf("          AutoECU SYSTEM            \n");
    printf("====================================\n");

    SensorData sensors[] = {
        {SENSOR_ENGINE_TEMPERATURE, 92.5f, true},
        {SENSOR_VEHICLE_SPEED, 80.0f, true},
        {SENSOR_BATTERY_VOLTAGE, 12.6f, true},
        {SENSOR_FUEL_LEVEL, 65.0f, true}
    };

    size_t sensor_count = sizeof(sensors) / sizeof(sensors[0]);

    printf("\n--- VEHICLE SENSOR MONITORING ---\n");

    FILE *log_file = fopen("ecu_log.csv", "w");

    if (log_file == NULL)
    {
    printf("Error: Unable to create ECU log file\n");
    return 1;
    }

fprintf(log_file,
        "sensor_type,value,valid,diagnostic_code\n");

    for (size_t i = 0; i < sensor_count; i++)
    {
        sensors[i].is_valid = sensor_validate(&sensors[i]);
        sensor_display(&sensors[i]);
        DiagnosticCode fault = diagnostics_check(&sensors[i]);
        fprintf(log_file, "%d,%.2f,%d,%d\n",
        sensors[i].type,
        sensors[i].value,
        sensors[i].is_valid,
        fault);
        diagnostics_display(fault);
    }
    fclose(log_file);

    printf("\nECU logs saved to ecu_log.csv\n");
    printf("\nSensor monitoring completed.\n");
    ECUState state = ecu_evaluate(sensors, sensor_count);

    ecu_display_state(state);

    printf("\n========== CAN COMMUNICATION ==========\n");

    CANFrame tx_frame = {
        .id = 0x100,
        .dlc = 4,
        .data = {0x5C, 0x50, 0x0C, 0x41}
    };

    uint8_t tx_buffer[11] = {0};
    CANFrame rx_frame = {0};

    if (can_encode_frame(&tx_frame, tx_buffer, sizeof(tx_buffer)))
    {
        printf("CAN message encoded successfully.\n");

        if (can_decode_frame(tx_buffer,
                     (uint8_t)(4U + tx_frame.dlc),
                     &rx_frame))
        {
            printf("CAN message decoded successfully.\n");
            can_display_frame(&rx_frame);
        }
        else
        {
            printf("CAN decoding failed.\n");
        }
    }
    else
    {
        printf("CAN encoding failed.\n");
    }


    return 0;
}
