
#include <stdio.h>
#include <string.h>

#include "can_bus.h"
#define CAN_HEADER_SIZE 3
#define CAN_FRAME_OVERHEAD 4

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

bool can_encode_frame(const CANFrame *frame,
                      uint8_t *buffer,
                      uint8_t buffer_size)
{
    if (!can_validate_frame(frame) || buffer == NULL)
        return false;

    uint8_t required_size = CAN_FRAME_OVERHEAD + frame->dlc;

    if (buffer_size < required_size)
        return false;

    buffer[0] = (uint8_t)((frame->id >> 8) & 0x07);
    buffer[1] = (uint8_t)(frame->id & 0xFF);
    buffer[2] = frame->dlc;

    memcpy(&buffer[CAN_HEADER_SIZE],
           frame->data,
           frame->dlc);

    buffer[CAN_HEADER_SIZE + frame->dlc] = 0xAA;

    return true;
}


bool can_decode_frame(const uint8_t *buffer,
                      uint8_t buffer_size,
                      CANFrame *frame)
{
    printf("\n--- CAN DECODER DEBUG ---\n");

    if (buffer == NULL || frame == NULL)
    {
        printf("FAILED: NULL pointer\n");
        return false;
    }

    printf("Buffer size: %u\n", buffer_size);

    if (buffer_size < 4)
    {
        printf("FAILED: Buffer too small\n");
        return false;
    }

    uint8_t dlc = buffer[2];

    printf("DLC: %u\n", dlc);
    printf("Expected size: %u\n", 4U + dlc);
    printf("Received size: %u\n", buffer_size);

    if (dlc > CAN_MAX_DATA_LENGTH)
    {
        printf("FAILED: Invalid DLC\n");
        return false;
    }

    if (buffer_size != 4U + dlc)
    {
        printf("FAILED: Buffer size mismatch\n");
        return false;
    }

    printf("CAN ID high byte: %02X\n", buffer[0]);

    if (buffer[0] > 0x07)
    {
        printf("FAILED: Invalid CAN ID\n");
        return false;
    }

    printf("Terminator: %02X\n", buffer[buffer_size - 1]);

    if (buffer[buffer_size - 1] != 0xAA)
    {
        printf("FAILED: Invalid terminator\n");
        return false;
    }

    CANFrame decoded = {0};

    decoded.id = (uint16_t)(((uint16_t)buffer[0] << 8) |
                            buffer[1]);

    decoded.dlc = dlc;

    memcpy(decoded.data, &buffer[3], dlc);

    *frame = decoded;

    printf("SUCCESS: CAN frame decoded!\n");

    return true;
}


void can_display_frame(const CANFrame *frame)
{
    if (!can_validate_frame(frame))
    {
        printf("Invalid CAN frame\n");
        return;
    }

    printf("\n--- CAN MESSAGE ---\n");
    printf("CAN ID : 0x%03X\n", frame->id);
    printf("DLC    : %u\n", frame->dlc);

    printf("DATA   : ");

    for (uint8_t i = 0; i < frame->dlc; i++)
    {
        printf("%02X ", frame->data[i]);
    }

    printf("\n");
}
