
#ifndef DIAGNOSTICS_H
#define DIAGNOSTICS_H

#include "sensor.h"

typedef enum
{
    DTC_NONE,
    DTC_SENSOR_INVALID,
    DTC_ENGINE_OVERHEAT,
    DTC_OVERSPEED,
    DTC_LOW_BATTERY,
    DTC_LOW_FUEL
} DiagnosticCode;

DiagnosticCode diagnostics_check(const SensorData *sensor);
void diagnostics_display(DiagnosticCode code);

#endif
