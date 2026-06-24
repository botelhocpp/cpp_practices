#pragma once

#include "Sensor.hpp"

class SensorTemperatura : public Sensor {
public:
    SensorTemperatura(std::string const& id);

    /* Return the sensor current value */
    double ReadValue() const override;

    /* Calibrate the sensor */
    virtual void Calibrate() final;
};
