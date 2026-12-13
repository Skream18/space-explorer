#pragma once
// =============================================================================
//  ModelFit - works out the matrix that turns a long NASA model (lying along
//  the X axis, nose at +X) to point its nose along -Z, centred on (0,0,0) and
//  resized to a chosen length. Used by the shuttle's tank and boosters.
// =============================================================================

#include "core/ModelResource.h"
#include "raymath.h"

namespace ModelFit
{
inline Matrix NoseForward(const ModelResource& model, float length)
{
    const BoundingBox box = model.Bounds();
    const Vector3 centre = Vector3Scale(Vector3Add(box.min, box.max), 0.5f);
    const float rawLength = box.max.x - box.min.x;
    const float scale = rawLength > 0.0f ? length / rawLength : 1.0f;

    Matrix fit = MatrixTranslate(-centre.x, -centre.y, -centre.z);
    fit = MatrixMultiply(fit, MatrixRotateY(90.0f * DEG2RAD));  // +X (nose) -> -Z
    return MatrixMultiply(fit, MatrixScale(scale, scale, scale));
}
}  // namespace ModelFit
