
#include <Wire.h>

#define INA226_ADDRESS  0x40
#define MANUFACTURER_ID_REG  0xFE

void setup()
{
    Serial.begin(9600);
    Wire.begin();

    Serial.println("INA226 COMMUNICATION TEST");
    Serial.println("-------------------------");

    delay(1000);

    uint16_t manufacturerID;

    if (readRegister(MANUFACTURER_ID_REG, manufacturerID))
    {
        Serial.print("Manufacturer ID: 0x");
        Serial.println(manufacturerID, HEX);

        if (manufacturerID == 0x5449)
        {
            Serial.println("INA226 DETECTED SUCCESSFULLY!");
        }
        else
        {
            Serial.println("Unexpected Manufacturer ID!");
        }
    }
    else
    {
        Serial.println("ERROR: INA226 NOT RESPONDING!");
    }
}

void loop()
{
    // No repeated operation for this test
}

bool readRegister(uint8_t reg, uint16_t &value)
{
    Wire.beginTransmission(INA226_ADDRESS);

    Wire.write(reg);

    if (Wire.endTransmission(false) != 0)
    {
        return false;
    }

    uint8_t received =
        Wire.requestFrom(INA226_ADDRESS, (uint8_t)2);

    if (received != 2)
    {
        while (Wire.available())
        {
            Wire.read();
        }

        return false;
    }

    uint8_t msb = Wire.read();
    uint8_t lsb = Wire.read();

    value = ((uint16_t)msb << 8) | lsb;

    return true;
}
