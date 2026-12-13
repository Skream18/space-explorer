#pragma once
// =============================================================================
//  CameraController - the interface every camera in the game implements.
//
//  (It is not called "Camera" because raylib already uses that name for its
//  own camera struct; two things with the same name would clash.)
//
//  An "interface" in C++ is an abstract class with only pure virtual
//  functions. It promises: "any camera can be updated and gives you a view".
//  ChaseCamera (gameplay) and CinematicCamera (launch, milestone 6) both
//  fulfil that promise in different ways, so the code that draws the scene
//  does not need to know which kind it has.
// =============================================================================

#include "raylib.h"

class CameraController
{
public:
    virtual ~CameraController() = default;

    virtual void Update(float deltaSeconds) = 0;

    // The raylib camera to pass to BeginMode3D().
    virtual const Camera3D& View() const = 0;
};
