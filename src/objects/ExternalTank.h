#pragma once
// ExternalTank - the big orange fuel tank under the shuttle's belly.

#include "objects/StackPart.h"

class ExternalTank : public StackPart
{
public:
    explicit ExternalTank(const ModelResource* model);

    static constexpr float kLength = 10.0f;
    static constexpr float kRadius = 1.0f;

protected:
    void DrawShape() const override;
};
