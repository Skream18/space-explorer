#pragma once
// Astronaut - a protected object. Only its size, name and fallback look differ.

#include "objects/ProtectedObject.h"

class Astronaut : public ProtectedObject
{
public:
    explicit Astronaut(const ModelResource* model) : ProtectedObject(1.2f, model) {}
    const char* Label() const override { return "ASTRONAUT"; }

protected:
    void DrawShape() const override;
};
