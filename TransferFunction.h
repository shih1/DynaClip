#pragma once
#include <math.h>
#include <iostream>
#include "ChainSettings.h"

struct TransferCoordinate
{
    float x;
    float y;

    // Default constructor
    TransferCoordinate() : x(0), y(0) {}

    // Constructor with coordinates
    TransferCoordinate(float x, float y) : x(x), y(y) {}
};

struct Vector
{

    Vector(TransferCoordinate origin, TransferCoordinate dest)
    {
        x = dest.x - origin.x;
        y = dest.y - origin.y;
    }

    float x;
    float y;

    void scale(float amount)
    {
        x *= amount;
        y *= amount;
    }
    float magnitude()
    {
        return sqrt(x * x + y * y);
    }
    void normalize()
    {
        float mag = sqrt(x * x + y * y);
        x = x / mag;
        y = y / mag;
    }
    void rotate(float degRadians)
    {
        float x_tmp = x;
        float y_tmp = y;
        x = x_tmp * cos(degRadians) - y_tmp * sin(degRadians);
        y = x_tmp * sin(degRadians) + y_tmp * cos(degRadians);
    }
};

inline std::ostream &operator<<(std::ostream &os, const Vector &vector)
{
    return os << "Vector X: " << vector.x << std::endl
              << "Vector Y: " << vector.y << std::endl;
    ;
}
struct TransferFunction
{
    TransferCoordinate a{0, 0};
    TransferCoordinate b{0.5f, 0.5f};
    TransferCoordinate c{1.f, 0.5f};

    float radius;
    void update(const ChainSettings &chainSettings, const float &smoothedSignal);

    float addSmoothing(const ChainSettings &chainSettings, const float &channelData);
    float transferSimple(const ChainSettings &chainSettings, const float &channelData);

    float transfer(const float &channelData);
};