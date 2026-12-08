#pragma once

// Soft tape head saturation: y = tanh(drive*x) / tanh(drive).
// The divisor keeps the level constant at any drive.
class Saturation
{
public:
    void setDrive (float d)
    {
        drive = d;
        norm  = 1.0f / std::tanh (d);
    }

    float processSample (float x) const
    {
        return std::tanh (x * drive) * norm;
    }

private:
    float drive = 2.5f;
    float norm  = 1.0f / std::tanh (2.5f);
};
