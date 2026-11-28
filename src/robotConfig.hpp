#pragma once
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "pros/motor_group.hpp"

extern pros::MotorGroup cascade;
extern pros::MotorGroup hand;
extern pros::MotorGroup hand1;
extern pros::adi::Pneumatics clamp;

//Manual functions
void cascadeUp();
void cascadeDown();
void cascadeStop();
void ToggleClampOn();
void flipMan();
void flipManStop();