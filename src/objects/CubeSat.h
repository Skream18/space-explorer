#pragma once
// CubeSat - a protected object. Only its size, name and fallback look differ.

#include "objects/ProtectedObject.h"

class CubeSat : public ProtectedObject
{
public:
    explicit CubeSat(const ModelResource* model) : ProtectedObject(1.3f, model) {}
    const char* Label() const override { return "CUBESAT"; }

protected:
    void DrawShape() const override;
};
