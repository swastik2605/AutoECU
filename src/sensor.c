
#include <stdio.h>
#include "sensor.h"

bool sensor_validate(const SensorData *sensor)
{
    if (sensor == NULL)
    {
        return false;
    }

    switch (sensor->type)
    {
        case SENSOR_ENGINE_TEMPERATURE:
            return sensor->value >= -40.0f &&
                   sensor->value <= 150.0f;

        case SENSOR_VEHICLE_SPEED:
            return sensor->value >= 0.0f &&
                   sensor->value <= 300.0f;

        case SENSOR_BATTERY_VOLTAGE:
            return sensor->value >= 0.0f &&
                   sensor->value <= 20.0f;

        case SENSOR_FUEL_LEVEL:
            return sensor->value >= 0.0f &&
                   sensor->value <= 100.0f;

        default:
            return false;
    }
}

void sensor_display(const SensorData *sensor)
{
    if (sensor == NULL)
    {
        printf("Error: Invalid sensor pointer\n");
        return;
    }

    const char *names[] = {
        "Engine Temperature",
        "Vehicle Speed",
        "Battery Voltage",
        "Fuel Level"
    };

    if (sensor->type < SENSOR_ENGINE_TEMPERATURE ||
        sensor->type > SENSOR_FUEL_LEVEL)
    {
        printf("Error: Unknown sensor type\n");
        return;
    }

    printf("%-22s : %.2f | %s\n",
           names[sensor->type],
           sensor->value,
           sensor_validate(sensor) ? "VALID" : "INVALID");
}
