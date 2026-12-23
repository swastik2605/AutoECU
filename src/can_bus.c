
#include <stdio.h>
#include <string.h>

#include "can_bus.h"

/* Validate CAN frame */
bool can_validate_frame(const CANFrame *frame)
{
    if (frame == NULL)
        return false;

    if (frame->id > CAN_STANDARD_ID_MAX)
        return false;

    if (frame->dlc > CAN_MAX_DATA_LENGTH)
        return false;

    return true;
}

/* Encode CAN frame into byte buffer */
bool can_encode_frame(const CANFrame *frame,
                      uint8_t *buffer,
                      uint8_t buffer_size)
{
    if (!can_validate_frame(frame) || buffer == NULL)
        return false;

    uint8_t required_size =
        (uint8_t)(CAN_FRAME_OVERHEAD + frame->dlc);

    if (buffer_size < required_size)
        return false;

    /* Encode 11-bit CAN identifier */
    buffer[0] = (uint8_t)((frame->id >> 8) & 0x07U);
    buffer[1] = (uint8_t)(frame->id & 0xFFU);

    /* Encode DLC */
    buffer[2] = frame->dlc;

    /* Copy payload */
    memcpy(&buffer[CAN_HEADER_SIZE],
           frame->data,
           frame->dlc);

    /* Add custom frame terminator */
    buffer[CAN_HEADER_SIZE + frame->dlc] =
        CAN_TERMINATOR;

    return true;
}

/* Decode byte buffer into CAN frame */
bool can_decode_frame(const uint8_t *buffer,
                      uint8_t buffer_size,
                      CANFrame *frame)
{
    if (buffer == NULL || frame == NULL)
        return false;

    if (buffer_size < CAN_FRAME_OVERHEAD)
        return false;

    uint8_t dlc = buffer[2];

    /* Validate DLC */
    if (dlc > CAN_MAX_DATA_LENGTH)
        return false;

    /* Validate complete frame size */
    uint8_t expected_size =
        (uint8_t)(CAN_FRAME_OVERHEAD + dlc);

    if (buffer_size != expected_size)
        return false;

    /* Validate 11-bit identifier */
    if (buffer[0] > 0x07U)
        return false;

    /* Validate frame terminator */
    if (buffer[buffer_size - 1U] != CAN_TERMINATOR)
        return false;

    /* Decode into temporary structure */
    CANFrame decoded = {0};

    decoded.id = (uint16_t)(
        ((uint16_t)buffer[0] << 8) |
        buffer[1]
    );

    decoded.dlc = dlc;

    memcpy(decoded.data,
           &buffer[CAN_HEADER_SIZE],
           dlc);

    /* Update output only after successful validation */
    *frame = decoded;

    return true;
}

/* Display decoded CAN frame */
void can_display_frame(const CANFrame *frame)
{
    if (!can_validate_frame(frame))
    {
        printf("Invalid CAN frame\n");
        return;
    }

    printf("\n--- CAN MESSAGE ---\n");

    printf("CAN ID : 0x%03X\n",
           (unsigned int)frame->id);

    printf("DLC    : %u\n",
           (unsigned int)frame->dlc);

    printf("DATA   : ");

    for (uint8_t i = 0; i < frame->dlc; i++)
    {
        printf("%02X ",
               (unsigned int)frame->data[i]);
    }

    printf("\n");
}
