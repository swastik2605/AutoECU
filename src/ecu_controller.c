
#include <stdio.h>
#include "ecu_controller.h"
#include "diagnostics.h"

ECUState ecu_evaluate(const SensorData *sensors, size_t count)
{
    if (sensors == NULL || count == 0)
    {
        return ECU_STATE_FAULT;
    }

    ECUState current_state = ECU_STATE_NORMAL;

    for (size_t i = 0; i < count; i++)
    {
        DiagnosticCode code = diagnostics_check(&sensors[i]);

        if (code == DTC_SENSOR_INVALID ||
            code == DTC_ENGINE_OVERHEAT)
        {
            return ECU_STATE_FAULT;
        }

        if (code != DTC_NONE)
        {
            current_state = ECU_STATE_WARNING;
        }
    }

    return current_state;
}

void ecu_display_state(ECUState state)
{
    printf("\n========== ECU SYSTEM STATUS ==========\n");

    switch (state)
    {
        case ECU_STATE_NORMAL:
            printf("ECU STATUS: NORMAL\n");
            break;

        case ECU_STATE_WARNING:
            printf("ECU STATUS: WARNING\n");
            break;

        case ECU_STATE_FAULT:
            printf("ECU STATUS: FAULT\n");
            break;

        default:
            printf("ECU STATUS: UNKNOWN\n");
            break;
    }

    printf("=======================================\n");
}
