
#include "TransferFunction.h"

// tangent of a line to a circle
float Circle(float x, float h, float k, float r, bool positive = true)
{

    float intermediary = (r * r) - (x * x) + (2 * x * h) - (h * h);
    if (intermediary < 0)
    {
        intermediary = 0;
    }
    if (positive)
    {
        return k + sqrt(intermediary);
    }
    else
    {
        return k - sqrt(intermediary);
    }
}

float Dot(Vector A, Vector B)
{
    return A.x * B.x + A.y * B.y;
}

float Cross(Vector A, Vector B)
{
    return A.x * B.y - A.y * B.x;
}

float TransferFunction::transfer(const float &channelData)
{

    auto absolute = std::abs(channelData);

    float slope0 = (b.y - a.y) / (b.x - a.x);
    float slope1 = (c.y - b.y) / (c.x - b.x);

    float intercept1 = c.y - slope1 * c.x;

    Vector vector0 = Vector(b, a);
    Vector vector1 = Vector(b, c);

    float crossDot = Cross(vector1, vector0) / Dot(vector1, vector0);
    float angleRad = atan(crossDot);

    // correct for angle between
    if (slope0 > slope1)
    {
        angleRad = M_PI - angleRad;
    }

    if (slope1 > slope0)
    {
        angleRad = M_PI + angleRad;
    }

    float distanceFromCircleCenter = radius / sin(angleRad / 2.f);

    // find circle center
    float h, k;

    Vector centerVector = Vector(b, c);

    // normalize
    centerVector.normalize();

    float rotateAngle = angleRad / 2.f;

    if (slope1 > slope0)
    {
        centerVector.rotate(rotateAngle);
    }
    else
    {
        centerVector.rotate(-rotateAngle);
    }

    centerVector.scale(distanceFromCircleCenter);

    h = centerVector.x + b.x;
    k = centerVector.y + b.y;

    Vector vectorToTransition0 = Vector(a, b);

    float scaleDistance = distanceFromCircleCenter * cos(rotateAngle);

    vectorToTransition0.scale((vectorToTransition0.magnitude() - scaleDistance) / vectorToTransition0.magnitude());

    float transition0 = vectorToTransition0.x;

    // find next transition point

    Vector vectorToTransition1 = Vector(b, c);

    vectorToTransition1.scale(scaleDistance / vectorToTransition1.magnitude());

    float transition1 = b.x + vectorToTransition1.x;
    float angleDeg = angleRad * 180 / M_PI;

    if (absolute <= transition0)
    {
        return slope0 * channelData;
    }

    else if (absolute < transition1 && absolute > transition0)
    {

        if (slope1 > slope0)
        {
            return Circle(channelData, h, k, radius, false);
        }

        return Circle(channelData, h, k, radius);
    }
    else
    {
        float tmp = slope1 * channelData + intercept1;
        if (tmp > 1.0f)
        {
            return 1.0f;
        }
        return tmp;
    }
}

float TransferFunction::transferSimple(const ChainSettings &chainSettings, const float &channelData)
{

    float slope0 = (b.y - a.y) / (b.x - a.x);
    float slope1 = (c.y - b.y) / (c.x - b.x);

    float intercept1 = c.y - slope1 * c.x;

    auto absolute = std::abs(channelData);

    // if you are below
    if (absolute < b.x)
    {
        return slope0 * channelData;
    }

    else
    {

        return slope1 * channelData + intercept1;
    }
}

void TransferFunction::update(const TransferFunctionUpdate &chainSettings, const float &smoothedSignal)
{

    //    c.y = chainSettings.depth;
    //
    c.y = 1.f - (1 - chainSettings.clip) - smoothedSignal * (chainSettings.transient);

    if (c.y <= 0.f)
    {
        c.y = 0.f;
    }

    b.x = chainSettings.x;
    b.y = chainSettings.y;

    // recitifer
    if (c.y <= b.y)
    {
        b.y = c.y;
    }

    radius = chainSettings.knee / 100.f;
}

float TransferFunction::addSmoothing(const ChainSettings &chainSetting, const float &channelData)
{

    float radius = (chainSetting.knee * 2) / 100;

    // line_0 = m0 x + b0
    float slope0 = (b.y - a.y) / (b.x - a.x);
    float intercept0 = -1.f * radius;

    // line 1
    float slope1 = (c.y - b.y) / (c.x - b.x);
    float intercept1 = c.y - slope1 * c.x - radius;

    float circle_center_x = (intercept1 - intercept0) / (slope0 - slope1);
    float circle_center_y = slope0 * circle_center_x + intercept0;

    return pow(pow(radius, 2.0f) - pow(channelData - circle_center_x, 2.0f), 0.5f) + circle_center_y;
}