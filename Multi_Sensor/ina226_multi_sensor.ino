
#include <Wire.h>

#define SENSOR_COUNT 10

#define INA226_CONFIG_REG       0x00
#define INA226_SHUNT_REG        0x01
#define INA226_BUS_REG          0x02
#define INA226_MANUFACTURER_REG 0xFE

#define CONFIG_VALUE 0x4527

struct INA226Sensor
{
    uint8_t address;
    bool available;
    float busVoltage;
    float shuntVoltage;
};

INA226Sensor sensors[SENSOR_COUNT] =
{
    {0x40, false, 0, 0},
    {0x41, false, 0, 0},
    {0x42, false, 0, 0},
    {0x43, false, 0, 0},
    {0x44, false, 0, 0},
    {0x45, false, 0, 0},
    {0x46, false, 0, 0},
    {0x47, false, 0, 0},
    {0x48, false, 0, 0},
    {0x49, false, 0, 0}
};

void setup()
{
    Serial.begin(9600);
    Wire.begin();
    Wire.setClock(100000);

    Serial.println("INA226 TEN SENSOR MONITOR");
    Serial.println("=========================");

    for (int i = 0; i < SENSOR_COUNT; i++)
    {
        initializeSensor(i);
    }
}

void loop()
{
    for (int i = 0; i < SENSOR_COUNT; i++)
    {
        if (sensors[i].available)
        {
            readMeasurements(i);
        }
    }

    displayReadings();
    delay(1000);
}

bool readRegister(uint8_t address, uint8_t reg,
                  uint16_t &value)
{
    Wire.beginTransmission(address);
    Wire.write(reg);

    if (Wire.endTransmission(false) != 0)
        return false;

    if (Wire.requestFrom(address, (uint8_t)2) != 2)
        return false;

    uint8_t msb = Wire.read();
    uint8_t lsb = Wire.read();

    value = ((uint16_t)msb << 8) | lsb;

    return true;
}

bool writeRegister(uint8_t address, uint8_t reg,
                   uint16_t value)
{
    Wire.beginTransmission(address);
    Wire.write(reg);
    Wire.write((uint8_t)(value >> 8));
    Wire.write((uint8_t)(value & 0xFF));

    return Wire.endTransmission() == 0;
}

void initializeSensor(int index)
{
    uint16_t manufacturerID;

    uint8_t address = sensors[index].address;

    if (!readRegister(address, INA226_MANUFACTURER_REG,
                      manufacturerID))
    {
        sensors[index].available = false;
        return;
    }

    if (manufacturerID != 0x5449)
    {
        sensors[index].available = false;
        return;
    }

    if (!writeRegister(address, INA226_CONFIG_REG,
                       CONFIG_VALUE))
    {
        sensors[index].available = false;
        return;
    }

    sensors[index].available = true;
}

void readMeasurements(int index)
{
    uint16_t rawBus;
    uint16_t rawShunt;

    uint8_t address = sensors[index].address;

    if (!readRegister(address, INA226_BUS_REG, rawBus) ||
        !readRegister(address, INA226_SHUNT_REG, rawShunt))
    {
        sensors[index].available = false;
        return;
    }

    sensors[index].busVoltage = rawBus * 0.00125;

    int16_t signedShunt = (int16_t)rawShunt;

    sensors[index].shuntVoltage =
        signedShunt * 0.0000025;
}

void displayReadings()
{
    Serial.println("\n----- SENSOR READINGS -----");

    for (int i = 0; i < SENSOR_COUNT; i++)
    {
        Serial.print("Sensor ");
        Serial.print(i + 1);

        Serial.print(" | Address: 0x");
        Serial.print(sensors[i].address, HEX);

        if (sensors[i].available)
        {
            Serial.print(" | Voltage: ");
            Serial.print(sensors[i].busVoltage, 3);

            Serial.print(" V | Shunt: ");
            Serial.print(sensors[i].shuntVoltage * 1000, 3);

            Serial.println(" mV");
        }
        else
        {
            Serial.println(" | FAULT: NOT AVAILABLE");
        }
    }
}
