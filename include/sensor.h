
#ifndef SENSOR_H
#define SENSOR_H

#include <stdbool.h>

typedef enum
{
    SENSOR_ENGINE_TEMPERATURE,
    SENSOR_VEHICLE_SPEED,
    SENSOR_BATTERY_VOLTAGE,
    SENSOR_FUEL_LEVEL
} SensorType;

typedef struct
{
    SensorType type;
    float value;
    bool is_valid;
} SensorData;

bool sensor_validate(const SensorData *sensor);
void sensor_display(const SensorData *sensor);

#endif
