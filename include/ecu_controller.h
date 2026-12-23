
#ifndef ECU_CONTROLLER_H
#define ECU_CONTROLLER_H

#include <stddef.h>
#include "sensor.h"

typedef enum
{
    ECU_STATE_NORMAL,
    ECU_STATE_WARNING,
    ECU_STATE_FAULT
} ECUState;

ECUState ecu_evaluate(const SensorData *sensors, size_t count);

void ecu_display_state(ECUState state);

#endif
