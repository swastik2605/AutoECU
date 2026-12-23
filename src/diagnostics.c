
#include <stdio.h>
#include "diagnostics.h"

DiagnosticCode diagnostics_check(const SensorData *sensor)
{
    if (sensor == NULL || !sensor_validate(sensor))
    {
        return DTC_SENSOR_INVALID;
    }

    switch (sensor->type)
    {
        case SENSOR_ENGINE_TEMPERATURE:
            return sensor->value > 110.0f ?
                   DTC_ENGINE_OVERHEAT : DTC_NONE;

        case SENSOR_VEHICLE_SPEED:
            return sensor->value > 120.0f ?
                   DTC_OVERSPEED : DTC_NONE;

        case SENSOR_BATTERY_VOLTAGE:
            return sensor->value < 11.5f ?
                   DTC_LOW_BATTERY : DTC_NONE;

        case SENSOR_FUEL_LEVEL:
            return sensor->value < 15.0f ?
                   DTC_LOW_FUEL : DTC_NONE;

        default:
            return DTC_SENSOR_INVALID;
    }
}

void diagnostics_display(DiagnosticCode code)
{
    switch (code)
    {
        case DTC_NONE:
            printf("[OK] No fault detected\n");
            break;

        case DTC_SENSOR_INVALID:
            printf("[FAULT] Invalid sensor reading\n");
            break;

        case DTC_ENGINE_OVERHEAT:
            printf("[FAULT] Engine temperature too high\n");
            break;

        case DTC_OVERSPEED:
            printf("[FAULT] Vehicle overspeed detected\n");
            break;

        case DTC_LOW_BATTERY:
            printf("[FAULT] Low battery voltage\n");
            break;

        case DTC_LOW_FUEL:
            printf("[WARNING] Low fuel level\n");
            break;
    }
}
