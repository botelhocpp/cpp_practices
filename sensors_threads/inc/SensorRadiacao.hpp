#pragma once

#include "Sensor.hpp"

class SensorRadiacao final : public Sensor {
public:
    SensorRadiacao(std::string const& id);

    /* Return the sensor current value */
    double ReadValue() const override;
};
