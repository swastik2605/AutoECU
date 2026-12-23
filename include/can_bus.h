
#ifndef CAN_BUS_H
#define CAN_BUS_H

#include <stdbool.h>
#include <stdint.h>

#define CAN_MAX_DATA_LENGTH 8
#define CAN_STANDARD_ID_MAX 0x7FF

typedef struct
{
    uint16_t id;
    uint8_t dlc;
    uint8_t data[CAN_MAX_DATA_LENGTH];
} CANFrame;

bool can_validate_frame(const CANFrame *frame);

bool can_encode_frame(const CANFrame *frame,
                      uint8_t *buffer,
                      uint8_t buffer_size);

bool can_decode_frame(const uint8_t *buffer,
                      uint8_t buffer_size,
                      CANFrame *frame);

void can_display_frame(const CANFrame *frame);

#endif
