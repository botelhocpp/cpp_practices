#pragma once

#include "Sensor.hpp"

class SensorPressao : public Sensor {
public:
    SensorPressao(std::string const& id);

    /* Return the sensor current value */
    double ReadValue() const override;
};
