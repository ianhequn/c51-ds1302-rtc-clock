#include <reg52.h>

/*
 * DS1302 RTC demo for 8051/C51.
 *
 * Pin mapping:
 * - IO   -> P3.4
 * - CE   -> P3.5
 * - SCLK -> P3.6
 */
sbit DS1302_IO   = P3^4;
sbit DS1302_CE   = P3^5;
sbit DS1302_SCLK = P3^6;

unsigned char DS1302_DecToBcd(unsigned char dec)
{
    return (dec / 10 * 16) + (dec % 10);
}

unsigned char DS1302_BcdToDec(unsigned char bcd)
{
    return (bcd / 16 * 10) + (bcd % 16);
}

void DS1302_Init(void)
{
    DS1302_CE = 0;
    DS1302_SCLK = 0;
}

void DS1302_WriteByte(unsigned char command_data)
{
    unsigned char bit_index;

    for (bit_index = 0; bit_index < 8; bit_index++)
    {
        DS1302_IO = command_data & 0x01;
        command_data >>= 1;

        DS1302_SCLK = 1;
        DS1302_SCLK = 0;
    }
}

unsigned char DS1302_ReadByte(void)
{
    unsigned char bit_index;
    unsigned char received_data = 0;

    DS1302_IO = 1;

    for (bit_index = 0; bit_index < 8; bit_index++)
    {
        if (DS1302_IO)
        {
            received_data |= (0x01 << bit_index);
        }

        DS1302_SCLK = 1;
        DS1302_SCLK = 0;
    }

    return received_data;
}

void DS1302_WriteReg(unsigned char reg_address, unsigned char write_data)
{
    DS1302_CE = 0;
    DS1302_SCLK = 0;
    DS1302_CE = 1;

    DS1302_WriteByte(reg_address);
    DS1302_WriteByte(write_data);

    DS1302_CE = 0;
}

unsigned char DS1302_ReadReg(unsigned char reg_address)
{
    unsigned char read_data = 0;

    DS1302_CE = 0;
    DS1302_SCLK = 0;
    DS1302_CE = 1;

    DS1302_WriteByte(reg_address);
    read_data = DS1302_ReadByte();

    DS1302_CE = 0;

    return read_data;
}

void main(void)
{
    unsigned char current_second;
    unsigned char current_minute;
    unsigned char current_hour;

    DS1302_Init();

    DS1302_WriteReg(0x8E, 0x00);
    DS1302_WriteReg(0x84, DS1302_DecToBcd(12));
    DS1302_WriteReg(0x82, DS1302_DecToBcd(45));
    DS1302_WriteReg(0x80, DS1302_DecToBcd(0));
    DS1302_WriteReg(0x8E, 0x80);

    while (1)
    {
        current_second = DS1302_BcdToDec(DS1302_ReadReg(0x81));
        current_minute = DS1302_BcdToDec(DS1302_ReadReg(0x83));
        current_hour   = DS1302_BcdToDec(DS1302_ReadReg(0x85));
    }
}
