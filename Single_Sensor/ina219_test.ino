
#include <Wire.h>

#define INA219_ADDRESS       0x40
#define CONFIG_REGISTER      0x00
#define EXPECTED_CONFIG      0x399F

void setup()
{
    Serial.begin(9600);
    Wire.begin();

    Serial.println("INA219 COMMUNICATION TEST");
    Serial.println("-------------------------");

    delay(1000);

    uint16_t configValue;

    if (readRegister(CONFIG_REGISTER, configValue))
    {
        Serial.print("Configuration Register: 0x");
        Serial.println(configValue, HEX);

        if (configValue == EXPECTED_CONFIG)
        {
            Serial.println("INA219 DETECTED SUCCESSFULLY!");
        }
        else
        {
            Serial.println("INA219 RESPONDING - CONFIGURATION DIFFERS!");
        }
    }
    else
    {
        Serial.println("ERROR: INA219 NOT RESPONDING!");
    }
}

void loop()
{
}

bool readRegister(uint8_t reg, uint16_t &value)
{
    Wire.beginTransmission(INA219_ADDRESS);
    Wire.write(reg);

    if (Wire.endTransmission(false) != 0)
    {
        return false;
    }

    uint8_t received = Wire.requestFrom(INA219_ADDRESS, (uint8_t)2);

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
