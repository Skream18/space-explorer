#pragma once
// Satellite - a protected object. Only its size, name and fallback look differ.

#include "objects/ProtectedObject.h"

class Satellite : public ProtectedObject
{
public:
    explicit Satellite(const ModelResource* model) : ProtectedObject(2.6f, model) {}
    const char* Label() const override { return "SATELLITE"; }

protected:
    void DrawShape() const override;
};
