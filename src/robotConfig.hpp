#pragma once
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "pros/motor_group.hpp"
#include "pros/adi.hpp"

extern pros::MotorGroup cascade;
extern pros::MotorGroup hand;
extern pros::MotorGroup hand1;
extern pros::adi::Pneumatics clamp;

void setBrakeModes();

//Manual functions
void cascadeUp();
void cascadeDown();
void cascadeStop();
void ToggleClampOn();
void flipMan();
void flipManStop();
// auto functions
void cascadeWaitUp(int tim);
void cascadeWaitDown(int tim);
void flipAuto();
